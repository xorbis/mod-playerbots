/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SWPStrategy.h"
#include "EncounterHelpers.h"
#include "Playerbots.h"
#include "SWPMultipliers.h"
#include "SWPShared.h"

using namespace SwpHelpers;
using namespace EncounterHelpers;

namespace
{

void AppendMuruDarkFiendExclusions(AiObjectContext* context, GuidSet& exclusions)
{
    for (auto const& guid : context->GetValue<GuidVector>("attackers")->RefGet())
    {
        if (guid.GetEntry() == Id(SwpNpcs::NPC_DARK_FIEND))
            exclusions.insert(guid);
    }
}

void AppendMuruTankExclusions(
    PlayerbotAI* botAI, AiObjectContext* context, GuidSet& exclusions)
{
    Player* bot = botAI->GetBot();
    if (!PlayerbotAI::IsTank(bot))
        return;

    Unit* muru = GetSwpBoss(bot, SwpBosses::DATA_MURU);
    if (!muru || !IsMuruPhaseActive(muru))
        return;

    bool const isMuruExcluded = IsMuruDarknessActive(muru) || IsMuruHeldForBot(botAI, muru);
    ObjectGuid const muruGuid = muru->GetGUID();

    // Void Spawns have weak melee and mostly spam AoE, so tanks ignore them unless there is nothing
    // else to attack, in which case they go contribute DPS (except for the second assist tank, who
    // always ignores them and instead guards the entrance if only Void Spawns are up).
    GuidVector voidSpawns;
    bool hasOtherTarget = PlayerbotAI::IsAssistTankOfIndex(bot, 1, true);
    for (auto const& guid : context->GetValue<GuidVector>("attackers")->RefGet())
    {
        Unit* attacker = botAI->GetUnit(guid);
        if (!attacker)
            continue;

        // A Void Sentinel held by a tank is ignored by other tanks.
        if (attacker->GetEntry() == Id(SwpNpcs::NPC_VOID_SENTINEL))
        {
            if (IsMuruVoidSentinelTankedByOther(bot, attacker))
                exclusions.insert(guid);
            else
                hasOtherTarget = true;
            continue;
        }

        if (isMuruExcluded && guid == muruGuid)
        {
            exclusions.insert(guid);
            continue;
        }

        if (attacker->GetExactDist2d(MURU_STACK_POSITION) > MURU_MAX_TARGET_DISTANCE_FROM_STACK)
        {
            exclusions.insert(guid);
            continue;
        }

        if (attacker->GetEntry() == Id(SwpNpcs::NPC_VOID_SPAWN))
            voidSpawns.push_back(guid);
        else if (!exclusions.contains(guid))
            hasOtherTarget = true;
    }

    if (hasOtherTarget)
        exclusions.insert(voidSpawns.begin(), voidSpawns.end());
}

// A tank with a Hand to hold leaves the other tanks' Hands alone.
void AppendKiljaedenHandTankExclusions(
    PlayerbotAI* botAI, AiObjectContext* context, GuidSet& exclusions)
{
    if (!PlayerbotAI::IsTank(botAI->GetBot()) || !GetKiljaedenTankedHand(botAI))
        return;

    for (auto const& guid : context->GetValue<GuidVector>("attackers")->RefGet())
    {
        if (guid.GetEntry() == Id(SwpNpcs::NPC_HAND_OF_THE_DECEIVER) &&
            IsKiljaedenHandOfOtherTank(botAI, botAI->GetUnit(guid)))
        {
            exclusions.insert(guid);
        }
    }
}

// Ranged need to stay in formation due to Fire Bloom and Armageddons, so they cannot try to reach
// Shield Orbs that are out of range. Melee cannot reach Shield Orbs at all, so they also skip them.
void AppendKiljaedenShieldOrbExclusions(
    PlayerbotAI* botAI, AiObjectContext* context, GuidSet& exclusions)
{
    Player* bot = botAI->GetBot();
    bool const isMelee = PlayerbotAI::IsMelee(bot);
    float const standardSpellRange = isMelee ? 0.0f : GetStandardSpellRange(botAI);

    for (auto const& guid : context->GetValue<GuidVector>("attackers")->RefGet())
    {
        if (guid.GetEntry() != Id(SwpNpcs::NPC_SHIELD_ORB))
            continue;

        if (isMelee)
        {
            exclusions.insert(guid);
            continue;
        }

        Unit* attacker = botAI->GetUnit(guid);
        if (attacker && !IsWithinStandardSpellRange(bot, attacker, standardSpellRange))
            exclusions.insert(guid);
    }
}

// With one exception, non-tanks do not attack Reflections they cannot hit from where they stand,
// since they need to stay in formation. Demo Locks in Metamorphosis are the sole exception to take
// advantage of their insane AoE damage. However, they (and melee) skip Reflections within 10 yd of
// Kil'jaeden's center, or if reaching them would require crossing his Knockback.
void AppendKiljaedenReflectionExclusions(
    PlayerbotAI* botAI, AiObjectContext* context, GuidSet& exclusions)
{
    Player* bot = botAI->GetBot();
    if (PlayerbotAI::IsTank(bot))
        return;

    bool const isMetamorphosis = bot->getClass() == CLASS_WARLOCK &&
        bot->HasAura(Id(SwpSpells::SPELL_METAMORPHOSIS));
    bool const isMelee = PlayerbotAI::IsMelee(bot);
    float const standardSpellRange =
        isMetamorphosis || isMelee ? 0.0f : GetStandardSpellRange(botAI);

    for (auto const& guid : context->GetValue<GuidVector>("attackers")->RefGet())
    {
        if (guid.GetEntry() != Id(SwpNpcs::NPC_SINISTER_REFLECTION))
            continue;

        Unit* attacker = botAI->GetUnit(guid);
        if (!attacker)
            continue;

        bool isExcluded = false;
        if (isMetamorphosis)
            isExcluded = IsMeleeBlockedByKiljaedenKnockback(*bot, *attacker);
        else if (isMelee)
        {
            isExcluded = IsMeleeBlockedByKiljaedenKnockback(*bot, *attacker) ||
                !bot->IsWithinMeleeRange(attacker);
        }
        else
            isExcluded = !IsWithinStandardSpellRange(bot, attacker, standardSpellRange);

        if (isExcluded)
            exclusions.insert(guid);
    }
}

} // end anonymous namespace

void RaidSunwellStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(new TriggerNode("kalecgos spectral rift open", {
        NextAction("kalecgos enter spectral rift", ACTION_RAID + 2) }));

    triggers.push_back(new TriggerNode("kalecgos in spectral realm", {
        NextAction("kalecgos attack sathrovarr", ACTION_RAID + 1) }));

    triggers.push_back(new TriggerNode("sunwell no encounter in progress",
        { NextAction("sunwell reset encounter states", ACTION_EMERGENCY + 10) }));

    // Felmyst
    triggers.push_back(new TriggerNode("felmyst hunter should misdirect",
        { NextAction("felmyst misdirect to main tank", ACTION_RAID + 1) }));

    triggers.push_back(new TriggerNode("felmyst ground phase should be tanked",
        { NextAction("felmyst tanks position boss on ground", ACTION_RAID) }));

    triggers.push_back(new TriggerNode("felmyst ranged should position to dispel and flee",
        { NextAction("felmyst ranged stack in three groups", ACTION_RAID) }));

    triggers.push_back(new TriggerNode("felmyst melee should stay together",
        { NextAction("felmyst melee stack behind boss", ACTION_RAID) }));

    triggers.push_back(new TriggerNode("felmyst encapsulate on mage or paladin",
        { NextAction("felmyst remove encapsulate", ACTION_EMERGENCY + 7) }));

    triggers.push_back(new TriggerNode("felmyst encapsulate targeting rogue",
        { NextAction("vanish", ACTION_EMERGENCY + 7) }));

    triggers.push_back(new TriggerNode("felmyst near encapsulated player",
        { NextAction("felmyst run away from encapsulated player", ACTION_EMERGENCY + 7) }));

    triggers.push_back(new TriggerNode("felmyst player has gas nova",
        { NextAction("felmyst mass dispel gas nova", ACTION_EMERGENCY + 6),
          NextAction("felmyst move into mass dispel reach", ACTION_EMERGENCY + 5) }));

    triggers.push_back(new TriggerNode("felmyst takeoff is near",
        { NextAction("felmyst move to air group position", ACTION_EMERGENCY + 1) }));

    triggers.push_back(new TriggerNode("felmyst air phase has started",
        { NextAction("felmyst move to air group position", ACTION_EMERGENCY + 1) }));

    triggers.push_back(new TriggerNode("felmyst should avoid demonic vapor trails",
        { NextAction("felmyst avoid demonic vapor", ACTION_EMERGENCY + 2) }));

    triggers.push_back(new TriggerNode("felmyst targeted by demonic vapor",
        { NextAction("felmyst kite demonic vapor", ACTION_EMERGENCY + 10) }));

    triggers.push_back(new TriggerNode("felmyst fog of corruption is active",
        { NextAction("felmyst cc unyielding dead", ACTION_EMERGENCY + 11),
          NextAction("felmyst move to safe fog lane", ACTION_EMERGENCY + 10) }));

    triggers.push_back(new TriggerNode("felmyst melee cannot reach flying boss",
        { NextAction("felmyst melee clear target", ACTION_RAID + 1) }));

    triggers.push_back(new TriggerNode("felmyst player is charmed by fog",
        { NextAction("felmyst kill charmed player", ACTION_EMERGENCY + 9) }));

    triggers.push_back(new TriggerNode("felmyst should hold dps while landing",
        { NextAction("felmyst manage landing dps timer", ACTION_EMERGENCY + 8) }));

    triggers.push_back(new TriggerNode("felmyst landing dps hold is active",
        { NextAction("felmyst stop attacking for landing", ACTION_EMERGENCY + 2),
          NextAction("felmyst select target for hold", ACTION_RAID) }));

    triggers.push_back(new TriggerNode("felmyst should manage pet aggression",
        { NextAction("felmyst set pet stance", ACTION_RAID + 4) }));

    // Felmyst, beyond upstream
    triggers.push_back(new TriggerNode("felmyst immunity to cancel",
        { NextAction("felmyst cancel immunity", ACTION_EMERGENCY) }));

    triggers.push_back(new TriggerNode("felmyst tank is corroded",
        { NextAction("felmyst protect corroded tank", ACTION_EMERGENCY + 8) }));

    triggers.push_back(new TriggerNode("felmyst is about to land",
        { NextAction("felmyst drop threat", ACTION_EMERGENCY + 3) }));

    // Eredar Twins
    triggers.push_back(new TriggerNode("eredar twins should leave balcony",
        { NextAction("eredar twins jump from balcony", ACTION_EMERGENCY + 1) }));

    triggers.push_back(new TriggerNode("eredar twins hunter should misdirect",
        { NextAction("eredar twins misdirect to tanks", ACTION_RAID + 2) }));

    triggers.push_back(new TriggerNode("eredar twins sacrolash should be tanked",
        { NextAction("eredar twins position sacrolash tanks", ACTION_RAID) }));

    triggers.push_back(new TriggerNode("eredar twins alythess should be tanked",
        { NextAction("eredar twins alythess tank move out of blaze", ACTION_RAID) }));

    triggers.push_back(new TriggerNode("eredar twins ranged should stack on balcony",
        { NextAction("eredar twins ranged stack at balcony edge", ACTION_RAID + 1) }));

    triggers.push_back(new TriggerNode("eredar twins only alythess remains",
        { NextAction("eredar twins stack behind alythess", ACTION_RAID + 4) }));

    triggers.push_back(new TriggerNode("eredar twins alythess targets non-tank",
        { NextAction("eredar twins step aside from stack", ACTION_EMERGENCY + 2) }));

    triggers.push_back(new TriggerNode("eredar twins too many flame touched stacks",
        { NextAction("eredar twins remove flame sear", ACTION_RAID + 3) }));

    triggers.push_back(new TriggerNode("eredar twins should hold dps at start",
        { NextAction("eredar twins start dps hold timer", ACTION_EMERGENCY + 8) }));

    triggers.push_back(new TriggerNode("eredar twins should focus attacks",
        { NextAction("eredar twins dps prioritize sacrolash", ACTION_RAID) }));

    triggers.push_back(new TriggerNode("eredar twins should manage pet aggression",
        { NextAction("eredar twins set pet stance", ACTION_RAID + 4) }));

    triggers.push_back(new TriggerNode("eredar twins conflagration targeting rogue",
        { NextAction("vanish", ACTION_EMERGENCY + 11) }));

    triggers.push_back(new TriggerNode("eredar twins active conflagration target",
        { NextAction(
            "eredar twins conflagration target move from group", ACTION_EMERGENCY + 10) }));

    triggers.push_back(new TriggerNode("eredar twins conflagration target is stunned",
        { NextAction("eredar twins dispel conflagration target", ACTION_EMERGENCY + 11) }));

    // Eredar Twins, beyond upstream
    triggers.push_back(new TriggerNode("eredar twins alythess has pyrogenics",
        { NextAction("eredar twins remove pyrogenics", ACTION_EMERGENCY) }));

    triggers.push_back(new TriggerNode("eredar twins too many dark touched stacks",
        { NextAction("eredar twins clear dark touched", ACTION_RAID + 3) }));

    triggers.push_back(new TriggerNode("eredar twins should use pvp trinket",
        { NextAction("eredar twins use pvp trinket", ACTION_EMERGENCY + 12) }));

    // M'uru
    triggers.push_back(new TriggerNode("m'uru hunter should misdirect",
        { NextAction("m'uru misdirect enemy to tank", ACTION_RAID + 2) }));

    triggers.push_back(new TriggerNode("m'uru entropius should be tanked",
        { NextAction("m'uru main tank pick up entropius", ACTION_RAID + 2) }));

    triggers.push_back(new TriggerNode("m'uru tank is attacking held m'uru",
        { NextAction("m'uru tank stop attacking m'uru", ACTION_RAID + 2) }));

    triggers.push_back(new TriggerNode("m'uru tank has nothing to tank while m'uru is held",
        { NextAction("m'uru tank select m'uru", ACTION_RAID + 2) }));

    triggers.push_back(new TriggerNode("m'uru ranged should stack or spread",
        { NextAction("m'uru position ranged by phase", ACTION_RAID + 1) }));

    triggers.push_back(new TriggerNode("m'uru should hold dps on entropius",
        { NextAction("m'uru start entropius dps hold timer", ACTION_EMERGENCY + 8) }));

    triggers.push_back(new TriggerNode("m'uru should assign dps priority",
        { NextAction("m'uru assign dps priority", ACTION_RAID) }));

    triggers.push_back(new TriggerNode("m'uru void sentinel should be tanked",
        { NextAction("m'uru tanks move sentinel to safe position", ACTION_RAID + 1) }));

    triggers.push_back(new TriggerNode("m'uru entrance should be guarded",
        { NextAction("m'uru second assist tank guard ranged", ACTION_RAID) }));

    triggers.push_back(new TriggerNode("m'uru dark fiends spawned",
        { NextAction("m'uru kill dark fiends with dispel", ACTION_EMERGENCY + 10) }));

    triggers.push_back(new TriggerNode("m'uru darkness is active",
        { NextAction("m'uru melee flee the darkness", ACTION_EMERGENCY + 8) }));

    triggers.push_back(new TriggerNode("m'uru berserker has flurry",
        { NextAction("m'uru cast stun on berserker", ACTION_RAID + 3) }));

    triggers.push_back(new TriggerNode("m'uru berserker can be disarmed",
        { NextAction("m'uru disarm berserker", ACTION_RAID + 2) }));

    triggers.push_back(new TriggerNode("m'uru fury mage casting fel fireball",
        { NextAction("m'uru interrupt fel fireball", ACTION_EMERGENCY + 1) }));

    triggers.push_back(new TriggerNode("m'uru fury mage has spell fury",
        { NextAction("m'uru cast spellsteal on spell fury", ACTION_EMERGENCY + 7) }));

    triggers.push_back(new TriggerNode("m'uru void spawn available for enslave",
        { NextAction("m'uru warlock enslave void spawn", ACTION_RAID + 5) }));

    triggers.push_back(new TriggerNode("m'uru warlock has enslaved void spawn",
        { NextAction("m'uru void spawn cast shadow bolt volley", ACTION_RAID + 4) }));

    triggers.push_back(new TriggerNode("m'uru void zone is near",
        { NextAction("m'uru move clear of void zones and fiends", ACTION_EMERGENCY + 9) }));

    triggers.push_back(new TriggerNode("m'uru dark fiend is near",
        { NextAction("m'uru move clear of void zones and fiends", ACTION_EMERGENCY + 9) }));

    triggers.push_back(new TriggerNode("m'uru the singularity is near",
        { NextAction("m'uru escape the singularity", ACTION_EMERGENCY + 7) }));

    triggers.push_back(new TriggerNode("m'uru should manage pet aggression",
        { NextAction("m'uru set pet stance", ACTION_RAID + 4) }));

    triggers.push_back(new TriggerNode("m'uru pet should switch target",
        { NextAction("m'uru command pet target", ACTION_RAID + 3) }));

    // M'uru, beyond upstream
    triggers.push_back(new TriggerNode("m'uru tank has berserker for m'uru",
        { NextAction("m'uru tank bring berserker to m'uru", ACTION_RAID + 1) }));

    triggers.push_back(new TriggerNode("m'uru void sentinel casting void blast",
        { NextAction("m'uru counter void blast", ACTION_EMERGENCY + 7) }));

    // Kil'jaeden
    triggers.push_back(new TriggerNode("kil'jaeden hands of the deceiver are active",
        { NextAction("kil'jaeden control hands of the deceiver", ACTION_EMERGENCY),
          NextAction("kil'jaeden mark hand of the deceiver", ACTION_RAID + 1),
          NextAction("kil'jaeden move holy paladin into stun range", ACTION_RAID) }));

    triggers.push_back(new TriggerNode("kil'jaeden hands should be tanked separately",
        { NextAction("kil'jaeden tank assigned hand", ACTION_RAID) }));

    triggers.push_back(new TriggerNode("kil'jaeden hunter should misdirect",
        { NextAction("kil'jaeden misdirect hand to tank", ACTION_RAID + 2) }));

    triggers.push_back(new TriggerNode("kil'jaeden should hold dps at start",
        { NextAction("kil'jaeden start dps hold timer", ACTION_EMERGENCY + 8) }));

    triggers.push_back(new TriggerNode("kil'jaeden dps hold is active",
        { NextAction("kil'jaeden select target for hold", ACTION_RAID) }));

    triggers.push_back(new TriggerNode("kil'jaeden should be tanked",
        { NextAction("kil'jaeden pick up sinister reflection", ACTION_RAID + 1),
          NextAction("kil'jaeden position and move tanks", ACTION_RAID) }));

    triggers.push_back(new TriggerNode("kil'jaeden melee should split into two groups",
        { NextAction("kil'jaeden position melee and avoid armageddons", ACTION_RAID) }));

    triggers.push_back(new TriggerNode("kil'jaeden ranged should keep formation",
        { NextAction("kil'jaeden position ranged and avoid armageddons", ACTION_RAID) }));

    triggers.push_back(new TriggerNode("kil'jaeden fire bloom on immunity class",
        { NextAction("kil'jaeden remove fire bloom", ACTION_EMERGENCY + 11) }));

    triggers.push_back(new TriggerNode("kil'jaeden casting darkness of a thousand souls",
        { NextAction("kil'jaeden stack for shield of the blue", ACTION_EMERGENCY + 10) }));

    triggers.push_back(new TriggerNode("kil'jaeden dragon orb is active",
        { NextAction("kil'jaeden use dragon orb", ACTION_RAID + 2) }));

    triggers.push_back(new TriggerNode("kil'jaeden bot controls dragon",
        { NextAction("kil'jaeden dragon buff and protect raid", ACTION_RAID + 3) }));

    triggers.push_back(new TriggerNode("kil'jaeden stale root after dragon",
        { NextAction("kil'jaeden release stale root", ACTION_EMERGENCY + 10) }));

    // Kil'jaeden, beyond upstream
    triggers.push_back(new TriggerNode("kil'jaeden should announce dragon orb user",
        { NextAction("kil'jaeden announce dragon orb user", ACTION_EMERGENCY + 8) }));

    triggers.push_back(new TriggerNode("kil'jaeden hands should be separated",
        { NextAction("kil'jaeden separate hand", ACTION_RAID + 1) }));

    triggers.push_back(new TriggerNode("kil'jaeden ranged has priority target",
        { NextAction("kil'jaeden attack priority target", ACTION_RAID + 1) }));

    triggers.push_back(new TriggerNode("kil'jaeden immunity to cancel",
        { NextAction("felmyst cancel immunity", ACTION_EMERGENCY) }));
}

void RaidSunwellStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    multipliers.push_back(new KalecgosHoldDpsMultiplier(botAI));
    multipliers.push_back(new FelmystDelayDpsCooldownsMultiplier(botAI));
    multipliers.push_back(new FelmystControlMovementMultiplier(botAI));
    multipliers.push_back(new FelmystWaitForLandingDpsMultiplier(botAI));
    multipliers.push_back(new FelmystHoldGroundPositionsMultiplier(botAI));
    multipliers.push_back(new FelmystPrioritizeDemonicVaporAvoidanceMultiplier(botAI));
    multipliers.push_back(new FelmystPrioritizeFogAvoidanceMultiplier(botAI));
    multipliers.push_back(new FelmystFocusAttacksOnCharmedPlayerMultiplier(botAI));
    multipliers.push_back(new FelmystDisableDotsOnAddsMultiplier(botAI));
    multipliers.push_back(new EredarTwinsDelayDpsCooldownsMultiplier(botAI));
    multipliers.push_back(new EredarTwinsDisableDefaultTargetingMultiplier(botAI));
    multipliers.push_back(new EredarTwinsHoldDpsAtStartMultiplier(botAI));
    multipliers.push_back(new EredarTwinsControlThreatMultiplier(botAI));
    multipliers.push_back(new EredarTwinsControlMovementMultiplier(botAI));
    multipliers.push_back(new EredarTwinsIsolateConflagrationMultiplier(botAI));
    multipliers.push_back(new MuruDelayDpsCooldownsMultiplier(botAI));
    multipliers.push_back(new MuruDisableDefaultTargetingMultiplier(botAI));
    multipliers.push_back(new MuruControlMovementMultiplier(botAI));
    multipliers.push_back(new MuruHoldDpsOnEntropiusMultiplier(botAI));
    multipliers.push_back(new MuruHoldDpsOnMuruMultiplier(botAI));
    multipliers.push_back(new MuruLetMagesStealSpellFuryMultiplier(botAI));
    multipliers.push_back(new MuruHoldCombatThroughTransitionMultiplier(botAI));
    multipliers.push_back(new KiljaedenManageCooldownsMultiplier(botAI));
    multipliers.push_back(new KiljaedenKeepPriorityTargetMultiplier(botAI));
    multipliers.push_back(new KiljaedenSingleTargetHandsMultiplier(botAI));
    multipliers.push_back(new KiljaedenHandsControlThreatMultiplier(botAI));
    multipliers.push_back(new KiljaedenDisableMainTankAssistMultiplier(botAI));
    multipliers.push_back(new KiljaedenHoldDpsAtStartMultiplier(botAI));
    multipliers.push_back(new KiljaedenControlMovementMultiplier(botAI));
    multipliers.push_back(new KiljaedenPrioritizeDarknessProtectionMultiplier(botAI));
    multipliers.push_back(new KiljaedenControlDragonMultiplier(botAI));
}

void RaidSunwellStrategy::AppendTargetExclusions(GuidSet& exclusions, TargetValueExclusionType /*type*/)
{
    Player* bot = botAI->GetBot();
    if (IsBossInProgress(bot, SWP_MAP_ID, Id(SwpBosses::DATA_MURU)))
    {
        AppendMuruDarkFiendExclusions(botAI->GetAiObjectContext(), exclusions);
        AppendMuruTankExclusions(botAI, botAI->GetAiObjectContext(), exclusions);
        return;
    }

    if (IsBossInProgress(bot, SWP_MAP_ID, Id(SwpBosses::DATA_KILJAEDEN)))
    {
        AppendKiljaedenHandTankExclusions(botAI, botAI->GetAiObjectContext(), exclusions);
        AppendKiljaedenShieldOrbExclusions(botAI, botAI->GetAiObjectContext(), exclusions);
        AppendKiljaedenReflectionExclusions(botAI, botAI->GetAiObjectContext(), exclusions);
        return;
    }

    Unit* felmyst = GetSwpBoss(bot, SwpBosses::DATA_FELMYST);
    if (!felmyst)
        return;

    if (PlayerbotAI::IsMelee(bot) && IsFelmystAirPhaseTargetSuppressed(felmyst))
        exclusions.insert(felmyst->GetGUID());

    if (PlayerbotAI::IsTank(bot))
        return;

    // Casters stay on Felmyst for as long as she hovers in reach, then turn to the skeletons
    bool const staysOnFelmyst = PlayerbotAI::IsRanged(bot) && IsFelmystTakeoffFocusActive(felmyst) &&
        IsWithinStandardSpellRange(botAI, felmyst);

    AiObjectContext* context = botAI->GetAiObjectContext();
    for (ObjectGuid const& guid : context->GetValue<GuidVector>("attackers")->RefGet())
    {
        if (guid.GetEntry() != Id(SwpNpcs::NPC_UNYIELDING_DEAD))
            continue;

        Unit* unyieldingDead = botAI->GetUnit(guid);
        if (staysOnFelmyst || (unyieldingDead && IsUnyieldingDeadLeftToTanks(bot, unyieldingDead)))
            exclusions.insert(guid);
    }
}
