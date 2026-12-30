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

// Upstream's cooldown rule for this boss: only on the ground, once she is in position
float FelmystDelayDpsCooldownsMultiplier::GetValueInEncounter(Action* action)
{
    if (!IsDpsCooldownAction(bot, action))
        return 1.0f;

    return IsFelmystDpsCooldownWindowOpen(bot, GetEncounterBoss()) ? 1.0f : 0.0f;
}

float FelmystControlMovementMultiplier::GetValueInEncounter(Action* action)
{
    return dynamic_cast<CombatFormationMoveAction*>(action) ||
        dynamic_cast<FollowAction*>(action) || dynamic_cast<FleeAction*>(action) ||
        IsBlinkOrDisengage(bot, action) ? 0.0f : 1.0f;
}

float FelmystWaitForLandingDpsMultiplier::GetValueInEncounter(Action* action)
{
    if (!IsDpsHoldCandidate(bot, action))
        return 1.0f;

    return IsFelmystLandingDpsHoldActive(bot) ? GetDpsHoldValue(bot, action) : 1.0f;
}

float FelmystHoldGroundPositionsMultiplier::GetValueInEncounter(Action* action)
{
    if (!dynamic_cast<MovementAction*>(action) &&
        !dynamic_cast<CastReachTargetSpellAction*>(action))
    {
        return 1.0f;
    }

    if (dynamic_cast<AttackAction*>(action))
        return 1.0f;

    Unit* felmyst = GetEncounterBoss();
    if (!felmyst || felmyst->IsFlying())
        return 1.0f;

    if (ShouldPositionInFelmystGroundStack(bot, felmyst))
    {
        if (bot->getClass() == CLASS_PRIEST && IsFelmystMassDispelReady(bot) &&
            GetFelmystGasNovaDispelTarget(bot))
        {
            return dynamic_cast<FelmystMoveIntoMassDispelReachAction*>(action) ? 1.0f : 0.0f;
        }

        return dynamic_cast<FelmystRangedStackInThreeGroupsAction*>(action) ||
            dynamic_cast<FelmystMeleeStackBehindBossAction*>(action) ||
            dynamic_cast<FelmystMoveToAirGroupPositionAction*>(action) ? 1.0f : 0.0f;
    }

    Player* encapsulateTarget = GetFelmystEncapsulateTarget(bot);
    if (!encapsulateTarget || dynamic_cast<FelmystRunAwayFromEncapsulatedPlayerAction*>(action))
        return 1.0f;

    // A healer at one side stack is out of range of the other side stack.
    return dynamic_cast<ReachPartyMemberToHealAction*>(action) &&
        action->GetTarget() == encapsulateTarget ? 1.0f : 0.0f;
}

float FelmystPrioritizeDemonicVaporAvoidanceMultiplier::GetValueInEncounter(Action* action)
{
    if (!dynamic_cast<ReachTargetAction*>(action) &&
        !dynamic_cast<CastReachTargetSpellAction*>(action))
    {
        return 1.0f;
    }

    Unit* felmyst = GetEncounterBoss();
    if (!felmyst || !felmyst->IsFlying())
        return 1.0f;

    if (GetFelmystFogLaneToClear(bot, felmyst) != FogLane::None)
        return 1.0f;

    return IsFelmystLanding(felmyst) ? 1.0f : 0.0f;
}

float FelmystPrioritizeFogAvoidanceMultiplier::GetValueInEncounter(Action* action)
{
    if (!dynamic_cast<MovementAction*>(action) &&
        !dynamic_cast<CastReachTargetSpellAction*>(action))
    {
        return 1.0f;
    }

    if (dynamic_cast<AttackAction*>(action) ||
        dynamic_cast<FelmystMoveToSafeFogLaneAction*>(action))
    {
        return 1.0f;
    }

    Unit* felmyst = GetEncounterBoss();
    if (!felmyst || !felmyst->IsFlying())
        return 1.0f;

    return IsFelmystFogMovementSuppressed(felmyst) ? 0.0f : 1.0f;
}

float FelmystFocusAttacksOnCharmedPlayerMultiplier::GetValueInEncounter(Action* action)
{
    if (!PlayerbotAI::IsDps(bot))
        return 1.0f;

    // The charmed player is still friendly to group members so is considered to be an invalid
    // target by bots. Blocking drop target allows a charmed player to be attacked.
    if (!dynamic_cast<DropTargetAction*>(action) && !dynamic_cast<DpsAssistAction*>(action))
        return 1.0f;

    return GetFelmystCharmedTarget(botAI) ? 0.0f : 1.0f;
}

// DoTs go only on Felmyst, because skeletons and charmed players die too quickly under the raid's
// damage for a DoT to pay off.
float FelmystDisableDotsOnAddsMultiplier::GetValueInEncounter(Action* action)
{
    if (!dynamic_cast<CastDebuffSpellOnAttackerAction*>(action))
        return 1.0f;

    Unit* felmyst = GetEncounterBoss();
    if (!felmyst)
        return 1.0f;

    return action->GetTarget() == felmyst ? 1.0f : 0.0f;
}
