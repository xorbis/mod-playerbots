/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SWPTriggers.h"
#include "EncounterHelpers.h"
#include "Playerbots.h"
#include "SWPShared.h"

using namespace SwpHelpers;
using namespace EncounterHelpers;

bool SunwellNoEncounterInProgressTrigger::IsActive()
{
    return !IsEncounterInProgress(bot, SWP_MAP_ID);
}

bool FelmystHunterShouldMisdirectTrigger::IsActiveInEncounter()
{
    if (bot->getClass() != CLASS_HUNTER || !CanUseMisdirection(bot))
        return false;

    Unit* felmyst = GetEncounterBoss();
    if (!felmyst)
        return false;

    if (felmyst->GetHealthPct() > BOSS_ENGAGED_HEALTH_PCT)
        return true;

    if (felmyst->IsFlying())
        return false;

    Player* mainTank = GetGroupMainTank(bot);
    return mainTank && felmyst->GetVictim() != mainTank;
}

bool FelmystGroundPhaseShouldBeTankedTrigger::IsActiveInEncounter()
{
    if (!PlayerbotAI::IsTank(bot))
        return false;

    Unit* felmyst = GetEncounterBoss();
    if (!felmyst || felmyst->IsFlying())
        return false;

    // An assist tank that pulls aggro on Felmyst holds position until the main tank takes her back.
    if (felmyst->GetVictim() != bot && !PlayerbotAI::IsMainTank(bot))
        return false;

    return !HasFelmystEarlyMoveStarted(botAI);
}

bool FelmystRangedShouldPositionToDispelAndFleeTrigger::IsActiveInEncounter()
{
    if (!PlayerbotAI::IsRanged(bot) || HasFelmystEarlyMoveStarted(botAI))
        return false;

    Unit* felmyst = GetEncounterBoss();
    return felmyst && ShouldPositionInFelmystGroundStack(bot, felmyst);
}

bool FelmystMeleeShouldStayTogetherTrigger::IsActiveInEncounter()
{
    if (!PlayerbotAI::IsMelee(bot) || HasFelmystEarlyMoveStarted(botAI))
        return false;

    Unit* felmyst = GetEncounterBoss();
    return felmyst && ShouldPositionInFelmystGroundStack(bot, felmyst);
}

bool FelmystEncapsulateOnMageOrPaladinTrigger::IsActiveInEncounter()
{
    uint8 const botClass = bot->getClass();
    // XorWoW: a rogue too, whose Cloak of Shadows is the fallback for a Vanish that came too late
    if (botClass != CLASS_MAGE && botClass != CLASS_PALADIN && botClass != CLASS_ROGUE)
        return false;

    if (!bot->HasAura(Id(SwpSpells::SPELL_ENCAPSULATE)))
        return false;

    if (!PlayerbotAI::IsTank(bot))
        return true;

    // A Paladin should not bubble if it is actively tanking, or assigned to tank, Felmyst.
    Unit* felmyst = GetEncounterBoss();
    return felmyst && felmyst->GetVictim() != bot && !PlayerbotAI::IsMainTank(bot);
}

// Vanish interrupts Encapsulate during its 1s cast.
bool FelmystEncapsulateTargetingRogueTrigger::IsActiveInEncounter()
{
    if (bot->getClass() != CLASS_ROGUE || bot->HasAura(Id(SwpSpells::SPELL_ENCAPSULATE)) ||
        bot->HasSpellCooldown(Id(SwpSpells::SPELL_VANISH_RANK_1)))
    {
        return false;
    }

    return GetFelmystEncapsulateTarget(bot) == bot;
}

bool FelmystNearEncapsulatedPlayerTrigger::IsActiveInEncounter()
{
    Unit* felmyst = GetEncounterBoss();
    if (!felmyst || felmyst->IsFlying())
        return false;

    return ShouldMoveAwayFromFelmystEncapsulateTarget(
        bot, felmyst, GetFelmystEncapsulateTarget(bot));
}

bool FelmystPlayerHasGasNovaTrigger::IsActiveInEncounter()
{
    if (bot->getClass() != CLASS_PRIEST)
        return false;

    Unit* felmyst = GetEncounterBoss();
    if (!felmyst || felmyst->IsFlying())
        return false;

    return GetFelmystGasNovaDispelTarget(bot);
}

// The early move ends at takeoff, which clears the touchdown time it started under.
bool FelmystTakeoffIsNearTrigger::HasEarlyMoveStarted() const
{
    FelmystEncounterState const* state = FindFelmystState(bot->GetInstanceId());
    return _earlyMoveTouchdownMs && state && state->touchdownMs == _earlyMoveTouchdownMs;
}

bool FelmystTakeoffIsNearTrigger::IsActiveInEncounter()
{
    Unit* felmyst = GetEncounterBoss();
    if (!felmyst)
        return false;

    AdvanceFelmystEncounterState(felmyst);

    // Once started, the early move stays on until takeoff. Otherwise it would switch off as the bot
    // nears G0, and its ground position action would take it back to its stack.
    if (HasEarlyMoveStarted())
        return true;

    FelmystEncounterState const* state = FindFelmystState(bot->GetInstanceId());
    if (!state || !IsFelmystEarlyMoveDue(bot, felmyst))
        return false;

    _earlyMoveTouchdownMs = state->touchdownMs;
    return true;
}

bool HasFelmystEarlyMoveStarted(PlayerbotAI* botAI)
{
    Trigger* trigger = botAI->GetAiObjectContext()->GetTrigger("felmyst takeoff is near");
    return trigger && static_cast<FelmystTakeoffIsNearTrigger*>(trigger)->HasEarlyMoveStarted();
}

bool FelmystAirPhaseHasStartedTrigger::IsActiveInEncounter()
{
    Unit* felmyst = GetEncounterBoss();
    if (!felmyst)
        return false;

    AdvanceFelmystEncounterState(felmyst);
    return IsFelmystAirGroupMoveActive(bot, felmyst);
}

bool FelmystShouldAvoidDemonicVaporTrailsTrigger::IsActiveInEncounter()
{
    Unit* felmyst = GetEncounterBoss();
    if (!felmyst)
        return false;

    AdvanceFelmystEncounterState(felmyst);
    if (!felmyst->IsFlying() || GetFelmystOwnDemonicVapor(bot))
        return false;

    return GetFelmystFogLaneToClear(bot, felmyst) == FogLane::None;
}

bool FelmystTargetedByDemonicVaporTrigger::IsActiveInEncounter()
{
    Unit* felmyst = GetEncounterBoss();
    return felmyst && felmyst->IsFlying() && GetFelmystOwnDemonicVapor(bot);
}

bool FelmystFogOfCorruptionIsActiveTrigger::IsActiveInEncounter()
{
    Unit* felmyst = GetEncounterBoss();
    if (!felmyst)
        return false;

    AdvanceFelmystEncounterState(felmyst);
    if (!felmyst->IsFlying())
        return false;

    return GetFelmystFogLaneToClear(bot, felmyst) != FogLane::None ||
        GetFelmystPostThirdBreathLane(felmyst) != FogLane::None;
}

bool FelmystMeleeCannotReachFlyingBossTrigger::IsActiveInEncounter()
{
    if (!PlayerbotAI::IsMelee(bot))
        return false;

    Unit* felmyst = GetEncounterBoss();
    if (!felmyst || AI_VALUE(Unit*, "current target") != felmyst)
        return false;

    return IsFelmystAirPhaseTargetSuppressed(felmyst);
}

bool FelmystPlayerIsCharmedByFogTrigger::IsActiveInEncounter()
{
    return PlayerbotAI::IsDps(bot) && GetFelmystCharmedTarget(botAI);
}

bool FelmystShouldHoldDpsWhileLandingTrigger::IsActiveInEncounter()
{
    return IsMechanicTrackerBot(bot, SWP_MAP_ID);
}

bool FelmystLandingDpsHoldIsActiveTrigger::IsActiveInEncounter()
{
    return IsFelmystLandingDpsHoldActive(bot);
}

bool FelmystShouldManagePetAggressionTrigger::IsActiveInEncounter()
{
    if (!HasControllableMinion(bot))
        return false;

    return IsMinionStanceWrongForHold(bot, IsFelmystPetHoldActive(bot));
}

// XorWoW

// After an Encapsulate, back to work: Ice Block and Divine Shield last longer than it does
bool FelmystImmunityToCancelTrigger::IsActiveInEncounter()
{
    return !bot->HasAura(Id(SwpSpells::SPELL_ENCAPSULATE)) &&
        !bot->HasAura(Id(SwpSpells::SPELL_ENCAPSULATE_PULSE)) &&
        GetFelmystEncapsulateTarget(bot) != bot && GetCancelableSelfImmunity(bot) != 0;
}

bool FelmystTankIsCorrodedTrigger::IsActiveInEncounter()
{
    return GetFelmystCorrosionCooldown(bot) != 0;
}

bool FelmystIsAboutToLandTrigger::IsActiveInEncounter()
{
    return GetFelmystLandingThreatDrop(bot, GetEncounterBoss()) != 0;
}
