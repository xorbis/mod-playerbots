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
}

void RaidSunwellStrategy::AppendTargetExclusions(GuidSet& exclusions, TargetValueExclusionType /*type*/)
{
    Player* bot = botAI->GetBot();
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
