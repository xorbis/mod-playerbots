/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "EncounterHelpers.h"
#include "InstanceScript.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Playerbots.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SWPShared.h"
#include "SWPTriggers.h"
#include <list>

using namespace SwpHelpers;
using namespace EncounterHelpers;

namespace
{

PlayerbotAI* FindFirstSunwellCombatBotInGroup(Player* referencePlayer)
{
    if (!referencePlayer)
        return nullptr;

    if (PlayerbotAI* botAI = GET_PLAYERBOT_AI(referencePlayer);
        botAI && botAI->HasStrategy("sunwell", BOT_STATE_COMBAT))
    {
        return botAI;
    }

    Group* group = referencePlayer->GetGroup();
    if (!group)
        return nullptr;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || member == referencePlayer || !referencePlayer->IsInMap(member))
            continue;

        if (PlayerbotAI* botAI = GET_PLAYERBOT_AI(member);
            botAI && botAI->HasStrategy("sunwell", BOT_STATE_COMBAT))
        {
            return botAI;
        }
    }

    return nullptr;
}

bool IsCastingOrChanneling(Player* player)
{
    return player && (player->GetCurrentSpell(CURRENT_GENERIC_SPELL) ||
        player->GetCurrentSpell(CURRENT_CHANNELED_SPELL));
}

PlayerbotAI* GetCastingSunwellBotAI(Player* player)
{
    if (!player || !player->IsAlive() || !IsCastingOrChanneling(player))
        return nullptr;

    PlayerbotAI* botAI = GET_PLAYERBOT_AI(player);
    return botAI && botAI->HasStrategy("sunwell", BOT_STATE_COMBAT) ? botAI : nullptr;
}

Player* GetFirstPlayerSpellTarget(Spell* spell, Unit* caster)
{
    if (!spell || !caster)
        return nullptr;

    if (Unit* unitTarget = spell->m_targets.GetUnitTarget())
        return unitTarget->ToPlayer();

    std::list<TargetInfo> const& targets = *spell->GetUniqueTargetInfo();
    for (TargetInfo const& targetInfo : targets)
    {
        if (Player* target = ObjectAccessor::GetPlayer(*caster, targetInfo.targetGUID))
            return target;
    }

    return nullptr;
}

// Mirrors the triggers for fog lanes, the air group position (with the early move), and vapor
// trail avoidance.
bool IsFelmystMoveDueForBot(Player* player, PlayerbotAI* botAI, Creature* felmyst)
{
    if (GetFelmystFogLaneToClear(player, felmyst) != FogLane::None)
        return true;

    if (IsFelmystAirGroupMoveActive(player, felmyst) || HasFelmystEarlyMoveStarted(botAI) ||
        IsFelmystEarlyMoveDue(player, felmyst))
    {
        Position groupPosition;
        if (TryGetFelmystAirGroupPosition(felmyst, groupPosition) &&
            player->GetExactDist2d(groupPosition) > FELMYST_GROUP_ARRIVAL_DISTANCE)
        {
            return true;
        }
    }

    return felmyst->IsFlying() && !GetFelmystOwnDemonicVapor(player) &&
        IsNearFelmystDemonicVaporHazard(player);
}

void RequestInterruptForBotsNeedingFelmystMovement(Creature* felmyst)
{
    if (!felmyst || !FindFelmystState(felmyst->GetInstanceId()))
        return;

    Map::PlayerList const& players = felmyst->GetMap()->GetPlayers();
    for (Map::PlayerList::const_iterator it = players.begin(); it != players.end(); ++it)
    {
        Player* player = it->GetSource();
        PlayerbotAI* botAI = GetCastingSunwellBotAI(player);
        if (botAI && IsFelmystMoveDueForBot(player, botAI, felmyst))
            botAI->RequestSpellInterrupt();
    }
}

void RequestInterruptForBotsWithFelmystEncapsulate(Creature* felmyst)
{
    if (!felmyst || felmyst->IsFlying())
        return;

    Map::PlayerList const& players = felmyst->GetMap()->GetPlayers();
    for (Map::PlayerList::const_iterator it = players.begin(); it != players.end(); ++it)
    {
        Player* player = it->GetSource();
        PlayerbotAI* botAI = GetCastingSunwellBotAI(player);
        if (!botAI)
            continue;

        Player* encapsulateTarget = GetFelmystEncapsulateTarget(player);
        if (ShouldMoveAwayFromFelmystEncapsulateTarget(player, felmyst, encapsulateTarget))
            botAI->RequestSpellInterrupt();
    }
}

// The Conflagration target moves away from the raid, and a bot that pulls aggro on Alythess steps
// aside from its stack.
void RequestInterruptForEredarTwinsAlythessTargets(Creature* alythess)
{
    if (!alythess)
        return;

    ObjectGuid const conflagrationTargetGuid =
        GetEredarTwinsConflagrationTargetGuid(alythess, nullptr);
    if (!conflagrationTargetGuid.IsEmpty())
    {
        Player* conflagrationTarget = ObjectAccessor::GetPlayer(*alythess, conflagrationTargetGuid);
        if (PlayerbotAI* botAI = GetCastingSunwellBotAI(conflagrationTarget))
            botAI->RequestSpellInterrupt();
    }

    Unit* victim = alythess->GetVictim();
    Player* player = victim ? victim->ToPlayer() : nullptr;
    PlayerbotAI* botAI = GetCastingSunwellBotAI(player);
    if (!botAI || !IsHoldingAlythessAggro(player, alythess))
        return;

    Position const aside = GetEredarTwinsStepAsidePosition(
        alythess, player->GetPositionZ() > EREDAR_TWINS_BALCONY_Z);
    if (player->GetExactDist2d(aside) > EREDAR_TWINS_ARRIVAL_DISTANCE)
        botAI->RequestSpellInterrupt();
}

// A new void zone is about to summon a fiend, so bots within the fiend's clearance stop casting.
void RequestInterruptForBotsNearNewMuruVoidZone(Creature* voidZone)
{
    if (!voidZone || !voidZone->HasAura(Id(SwpSpells::SPELL_VOID_ZONE_VISUAL)))
        return;

    Map::PlayerList const& players = voidZone->GetMap()->GetPlayers();
    for (Map::PlayerList::const_iterator it = players.begin(); it != players.end(); ++it)
    {
        Player* player = it->GetSource();
        PlayerbotAI* botAI = GetCastingSunwellBotAI(player);
        if (botAI && player->GetExactDist(voidZone) < DARK_FIEND_CLEARANCE)
            botAI->RequestSpellInterrupt();
    }
}

// In phase 2, where bots keep clear of Dark Fiends, a fiend's victim stops casting to move away.
void RequestInterruptForMuruDarkFiendVictim(Creature* darkFiend)
{
    if (!darkFiend)
        return;

    Unit* victim = darkFiend->GetVictim();
    Player* player = victim ? victim->ToPlayer() : nullptr;
    PlayerbotAI* botAI = GetCastingSunwellBotAI(player);
    if (!botAI || player->GetExactDist(darkFiend) >= DARK_FIEND_CLEARANCE)
        return;

    InstanceScript* instance = darkFiend->GetInstanceScript();
    Creature* muru = instance ? instance->GetCreature(Id(SwpBosses::DATA_MURU)) : nullptr;
    if (IsMuruPhaseActive(muru))
        return;

    botAI->RequestSpellInterrupt();
}

// Records a new Armageddon as a hazard. Pending casts are left to finish, as there's time to finish
// a cast and still get out. Channels are interrupted by the actions.
void RecordKiljaedenArmageddonTarget(Creature* armageddonTarget)
{
    uint32 const instanceId = armageddonTarget->GetInstanceId();
    KiljaedenEncounterState const* state = FindKiljaedenState(instanceId);
    if (state && state->trackedArmageddonTargets.contains(armageddonTarget->GetGUID()))
        return;

    bool hasSunwellBot = false;
    Map::PlayerList const& players = armageddonTarget->GetMap()->GetPlayers();
    for (Map::PlayerList::const_iterator it = players.begin(); it != players.end(); ++it)
    {
        PlayerbotAI* botAI = GET_PLAYERBOT_AI(it->GetSource());
        if (botAI && botAI->HasStrategy("sunwell", BOT_STATE_COMBAT))
        {
            hasSunwellBot = true;
            break;
        }
    }

    if (!hasSunwellBot)
        return;

    KiljaedenState(instanceId).trackedArmageddonTargets.insert(armageddonTarget->GetGUID());
    AddKiljaedenArmageddon(instanceId, armageddonTarget->GetPosition());
}

} // end anonymous namespace

class FelmystSpellListenerScript : public AllSpellScript
{
public:
    FelmystSpellListenerScript() : AllSpellScript("FelmystSpellListenerScript") {}

    void OnSpellPrepare(Spell* spell, Unit* caster, SpellInfo const* spellInfo) override
    {
        if (!caster || spellInfo->Id != Id(SwpSpells::SPELL_ENCAPSULATE))
            return;

        Player* target = GetFirstPlayerSpellTarget(spell, caster);
        if (FindFirstSunwellCombatBotInGroup(target))
            RecordFelmystIncomingEncapsulateTarget(target);
    }

    void OnSpellCast(
        Spell* spell, Unit* caster, SpellInfo const* spellInfo, bool /*skipCheck*/) override
    {
        if (!caster || spellInfo->Id != Id(SwpSpells::SPELL_SUMMON_DEMONIC_VAPOR))
            return;

        Player* target = GetFirstPlayerSpellTarget(spell, caster);
        if (FindFirstSunwellCombatBotInGroup(target))
            RecordFelmystDemonicVaporSummon(target);

        if (PlayerbotAI* botAI = GetCastingSunwellBotAI(target))
            botAI->RequestSpellInterrupt();
    }
};

// Records a completed Conflagration cast, so its target stays clear of the group until the missile
// lands.
class EredarTwinsConflagrationSpellListenerScript : public AllSpellScript
{
public:
    EredarTwinsConflagrationSpellListenerScript()
        : AllSpellScript("EredarTwinsConflagrationSpellListenerScript") {}

    void OnSpellCast(
        Spell* spell, Unit* caster, SpellInfo const* spellInfo, bool /*skipCheck*/) override
    {
        if (!caster || spellInfo->Id != Id(SwpSpells::SPELL_CONFLAGRATION))
            return;

        Player* target = GetFirstPlayerSpellTarget(spell, caster);
        if (FindFirstSunwellCombatBotInGroup(target))
            RecordEredarTwinsConflagrationImpact(target);
    }
};

class MuruSpellFurySpellListenerScript : public AllSpellScript
{
public:
    MuruSpellFurySpellListenerScript() : AllSpellScript("MuruSpellFurySpellListenerScript") {}

    void OnSpellCast(
        Spell* /*spell*/, Unit* caster, SpellInfo const* spellInfo, bool /*skipCheck*/) override
    {
        if (!caster || spellInfo->Id != Id(SwpSpells::SPELL_SPELL_FURY))
            return;

        uint32 const spellsteal = Id(SwpSpells::SPELL_SPELLSTEAL);
        Map::PlayerList const& players = caster->GetMap()->GetPlayers();
        for (Map::PlayerList::const_iterator it = players.begin(); it != players.end(); ++it)
        {
            Player* player = it->GetSource();
            PlayerbotAI* botAI = GetCastingSunwellBotAI(player);
            if (!botAI || player->getClass() != CLASS_MAGE ||
                !IsInSpellReach(player, caster, spellsteal))
            {
                continue;
            }

            if (player->HasAura(Id(SwpSpells::SPELL_SPELL_FURY)) ||
                player->HasSpellCooldown(spellsteal) || !player->HasSpell(spellsteal))
            {
                continue;
            }

            botAI->RequestSpellInterrupt();
        }
    }
};

class KiljaedenDarknessSpellListenerScript : public AllSpellScript
{
public:
    KiljaedenDarknessSpellListenerScript()
        : AllSpellScript("KiljaedenDarknessSpellListenerScript") {}

    void OnSpellCast(
        Spell* /*spell*/, Unit* caster, SpellInfo const* spellInfo, bool /*skipCheck*/) override
    {
        if (!caster || spellInfo->Id != Id(SwpSpells::SPELL_DARKNESS_OF_A_THOUSAND_SOULS))
            return;

        Map::PlayerList const& players = caster->GetMap()->GetPlayers();
        for (Map::PlayerList::const_iterator it = players.begin(); it != players.end(); ++it)
        {
            Player* player = it->GetSource();
            PlayerbotAI* botAI = GetCastingSunwellBotAI(player);
            if (botAI && !HasKiljaedenDragonAura(player))
                botAI->RequestSpellInterrupt();
        }
    }
};

// XorWoW: a Shadow Spike that takes long enough to land is dodged by whoever stands under it.
class KiljaedenShadowSpikeSpellListenerScript : public AllSpellScript
{
public:
    KiljaedenShadowSpikeSpellListenerScript()
        : AllSpellScript("KiljaedenShadowSpikeSpellListenerScript") {}

    void OnSpellCast(
        Spell* spell, Unit* caster, SpellInfo const* spellInfo, bool /*skipCheck*/) override
    {
        if (!caster || spellInfo->Id != Id(SwpSpells::SPELL_SHADOW_SPIKE_MISSILE))
            return;

        WorldLocation const* destination = spell->m_targets.GetDstPos();
        if (!destination || !FindKiljaedenState(caster->GetInstanceId()))
            return;

        uint32 const flightMs = static_cast<uint32>(
            caster->GetExactDist(destination) / SHADOW_SPIKE_SPEED * IN_MILLISECONDS);
        if (flightMs < SHADOW_SPIKE_MIN_DODGE_TIME_MS)
            return;

        AddKiljaedenShadowSpike(caster->GetInstanceId(), *destination, flightMs);

        Map::PlayerList const& players = caster->GetMap()->GetPlayers();
        for (Map::PlayerList::const_iterator it = players.begin(); it != players.end(); ++it)
        {
            Player* player = it->GetSource();
            PlayerbotAI* botAI = GetCastingSunwellBotAI(player);
            if (botAI && !PlayerbotAI::IsTank(player) && !HasKiljaedenDragonAura(player) &&
                player->GetExactDist2d(destination) < SHADOW_SPIKE_CLEARANCE)
            {
                botAI->RequestSpellInterrupt();
            }
        }
    }
};

class SunwellCreatureUpdateScript : public AllCreatureScript
{
public:
    SunwellCreatureUpdateScript() : AllCreatureScript("SunwellCreatureUpdateScript") {}

    void OnAllCreatureUpdate(Creature* creature, uint32 /*diff*/) override
    {
        if (!creature)
            return;

        if (creature->GetEntry() == Id(SwpNpcs::NPC_FELMYST))
        {
            if (IsBossInProgress(creature, SWP_MAP_ID, Id(SwpBosses::DATA_FELMYST)))
            {
                RequestInterruptForBotsNeedingFelmystMovement(creature);
                RequestInterruptForBotsWithFelmystEncapsulate(creature);
            }
        }
        else if (creature->GetEntry() == Id(SwpNpcs::NPC_GRAND_WARLOCK_ALYTHESS))
        {
            if (IsBossInProgress(creature, SWP_MAP_ID, Id(SwpBosses::DATA_EREDAR_TWINS)))
                RequestInterruptForEredarTwinsAlythessTargets(creature);
        }
        else if (creature->GetEntry() == Id(SwpNpcs::NPC_DARKNESS))
        {
            if (IsBossInProgress(creature, SWP_MAP_ID, Id(SwpBosses::DATA_MURU)))
                RequestInterruptForBotsNearNewMuruVoidZone(creature);
        }
        else if (creature->GetEntry() == Id(SwpNpcs::NPC_DARK_FIEND))
        {
            if (IsBossInProgress(creature, SWP_MAP_ID, Id(SwpBosses::DATA_MURU)))
                RequestInterruptForMuruDarkFiendVictim(creature);
        }
        else if (creature->GetEntry() == Id(SwpNpcs::NPC_ARMAGEDDON_TARGET))
        {
            if (IsBossInProgress(creature, SWP_MAP_ID, Id(SwpBosses::DATA_KILJAEDEN)))
                RecordKiljaedenArmageddonTarget(creature);
        }
    }

    void OnCreatureRemoveWorld(Creature* creature) override
    {
        if (!creature || creature->GetEntry() != Id(SwpNpcs::NPC_ARMAGEDDON_TARGET))
            return;

        if (KiljaedenEncounterState* state = FindKiljaedenState(creature->GetInstanceId()))
            state->trackedArmageddonTargets.erase(creature->GetGUID());
    }
};

void AddSC_SunwellBotScripts()
{
    new FelmystSpellListenerScript();
    new EredarTwinsConflagrationSpellListenerScript();
    new MuruSpellFurySpellListenerScript();
    new KiljaedenDarknessSpellListenerScript();
    new KiljaedenShadowSpikeSpellListenerScript();
    new SunwellCreatureUpdateScript();
}
