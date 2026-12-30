/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SWPMultipliers.h"
#include "ChooseTargetActions.h"
#include "EncounterHelpers.h"
#include "FollowActions.h"
#include "GenericSpellActions.h"
#include "Playerbots.h"
#include "ReachTargetActions.h"
#include "SWPActions.h"
#include "SWPShared.h"

using namespace SwpHelpers;
using namespace EncounterHelpers;

// Upstream's cooldown rule for this boss: once the tanks have their lead on Sacrolash
float EredarTwinsDelayDpsCooldownsMultiplier::GetValueInEncounter(Action* action)
{
    if (!IsDpsCooldownAction(bot, action))
        return 1.0f;

    Unit* sacrolash = FindSacrolash(bot);
    return sacrolash && sacrolash->GetHealthPct() > EREDAR_TWINS_MAX_DPS_HEALTH_PCT ? 0.0f : 1.0f;
}

float EredarTwinsDisableDefaultTargetingMultiplier::GetValueInEncounter(Action* action)
{
    if (botAI->GetState() == BOT_STATE_NON_COMBAT)
        return 1.0f;

    return dynamic_cast<DpsAssistAction*>(action) || dynamic_cast<TankAssistAction*>(action) ||
        dynamic_cast<CastDebuffSpellOnAttackerAction*>(action) ||
        dynamic_cast<DropTargetAction*>(action) ? 0.0f : 1.0f;
}

float EredarTwinsHoldDpsAtStartMultiplier::GetValueInEncounter(Action* action)
{
    if (!IsDpsHoldCandidate(bot, action) ||
        dynamic_cast<EredarTwinsDpsPrioritizeSacrolashAction*>(action))
    {
        return 1.0f;
    }

    return IsEredarTwinsStartHoldActive(bot) ? GetDpsHoldValue(bot, action) : 1.0f;
}

float EredarTwinsControlThreatMultiplier::GetValueInEncounter(Action* action)
{
    if (PlayerbotAI::IsHeal(bot) || !IsDpsHoldCandidate(bot, action))
        return 1.0f;

    if (dynamic_cast<EredarTwinsDpsPrioritizeSacrolashAction*>(action))
        return 1.0f;

    EredarTwinsThreatHolds const holds =
        AI_VALUE(EredarTwinsThreatHolds, "eredar twins threat holds");
    if (holds.sacrolash.IsEmpty() && holds.alythess.IsEmpty())
        return 1.0f;

    auto const isHeldTwin = [&holds](Unit* unit)
    {
        return unit && (unit->GetGUID() == holds.sacrolash || unit->GetGUID() == holds.alythess);
    };

    if (!isHeldTwin(action->GetTarget()) && !isHeldTwin(AI_VALUE(Unit*, "current target")))
        return 1.0f;

    return GetDpsHoldValue(bot, action);
}

float EredarTwinsControlMovementMultiplier::GetValueInEncounter(Action* action)
{
    if (IsKillingSpree(bot, action))
    {
        // The phase 2 block is needed because Killing Spree puts the rogue in active Blaze range.
        Unit* sacrolash = FindSacrolash(bot);
        return !sacrolash || IsEredarTwinsConflagrationTarget(bot, FindAlythess(bot), sacrolash) ?
            0.0f : 1.0f;
    }

    if (dynamic_cast<CombatFormationMoveAction*>(action) ||
        dynamic_cast<AvoidAoeAction*>(action) || dynamic_cast<FleeAction*>(action) ||
        IsBlinkOrDisengage(bot, action) || dynamic_cast<FollowAction*>(action))
    {
        return 0.0f;
    }

    if (!dynamic_cast<ReachTargetAction*>(action) &&
        !dynamic_cast<CastReachTargetSpellAction*>(action))
    {
        return 1.0f;
    }

    // In phase 2, a reach or charge on the way to the stack would cross Alythess's tank positions.
    return PlayerbotAI::IsRanged(bot) || IsAlythessTank(bot) || !FindSacrolash(bot) ? 0.0f : 1.0f;
}

float EredarTwinsIsolateConflagrationMultiplier::GetValueInEncounter(Action* action)
{
    if (!dynamic_cast<ReachTargetAction*>(action) &&
        !dynamic_cast<CastReachTargetSpellAction*>(action))
    {
        return 1.0f;
    }

    Unit* sacrolash = FindSacrolash(bot);
    if (!sacrolash)
        return 1.0f;

    ObjectGuid const conflagrationTargetGuid =
        GetEredarTwinsConflagrationTargetGuid(FindAlythess(bot), sacrolash);
    if (conflagrationTargetGuid.IsEmpty())
        return 1.0f;

    if (conflagrationTargetGuid == bot->GetGUID())
        return 0.0f;

    // If Sacrolash's victim is targeted by Conflagration, keep others from moving toward Sacrolash.
    Unit* victim = sacrolash->GetVictim();
    return victim && victim->GetGUID() == conflagrationTargetGuid ? 0.0f : 1.0f;
}
