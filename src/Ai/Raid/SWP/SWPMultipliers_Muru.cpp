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
#include "HunterActions.h"
#include "Playerbots.h"
#include "ReachTargetActions.h"
#include "ShamanActions.h"
#include "SWPActions.h"
#include "SWPShared.h"
#include "ThreatHelpers.h"

using namespace SwpHelpers;
using namespace EncounterHelpers;

// Upstream's cooldown rule for this boss: everything on Entropius once it is tanked, all but
// Bloodlust on M'uru too
float MuruDelayDpsCooldownsMultiplier::GetValueInEncounter(Action* action)
{
    if (!IsDpsCooldownAction(bot, action))
        return 1.0f;

    Unit* entropius = FindThreatTarget(bot, "entropius");
    if (entropius && entropius->GetHealthPct() < BOSS_ENGAGED_HEALTH_PCT)
        return 1.0f;

    if (dynamic_cast<CastBloodlustAction*>(action) || dynamic_cast<CastHeroismAction*>(action))
        return 0.0f;

    Unit* muru = GetEncounterBoss();
    return muru && muru->GetHealthPct() <= MURU_MAX_DPS_HEALTH_PCT ? 1.0f : 0.0f;
}

float MuruDisableDefaultTargetingMultiplier::GetValueInEncounter(Action* action)
{
    if (botAI->GetState() == BOT_STATE_NON_COMBAT)
        return 1.0f;

    if (dynamic_cast<DpsAssistAction*>(action))
        return 0.0f;

    // As the designated Sentinel tank, when one is up, the first assist tank ignores other targets.
    if (dynamic_cast<TankAssistAction*>(action))
    {
        return PlayerbotAI::IsAssistTankOfIndex(bot, 0, true) &&
            FindThreatTarget(bot, "void sentinel") ? 0.0f : 1.0f;
    }

    if (!dynamic_cast<CastDebuffSpellOnAttackerAction*>(action))
        return 1.0f;

    // Secondary DoTs shouldn't be placed on Void Spawn, which have low HP and die very quickly.
    Unit* target = action->GetTarget();
    return target && target->GetEntry() == Id(SwpNpcs::NPC_VOID_SPAWN) ? 0.0f : 1.0f;
}

float MuruControlMovementMultiplier::GetValueInEncounter(Action* action)
{
    if (dynamic_cast<SetBehindTargetAction*>(action))
        return 1.0f;

    if (dynamic_cast<CombatFormationMoveAction*>(action) || dynamic_cast<FleeAction*>(action) ||
        IsBlinkOrDisengage(bot, action) || dynamic_cast<FollowAction*>(action))
    {
        return 0.0f;
    }

    if (!dynamic_cast<ReachTargetAction*>(action) &&
        !dynamic_cast<CastReachTargetSpellAction*>(action))
    {
        return 1.0f;
    }

    Unit* target = action->GetTarget();

    // The first assist tank is the designated Sentinel tank so is always permitted to reach them.
    if (PlayerbotAI::IsAssistTankOfIndex(bot, 0, true) && target &&
        target->GetEntry() == Id(SwpNpcs::NPC_VOID_SENTINEL))
    {
        return 1.0f;
    }

    Unit* muru = GetEncounterBoss();
    if (!muru)
        return 1.0f;

    // Ranged stay stacked through phase 1. The DPS assignment action ensures targets are in range.
    if (PlayerbotAI::IsRanged(bot) && IsMuruPhaseActive(muru))
        return 0.0f;

    // Tanks keep M'uru selected during an attack hold only to stay in combat, so they shouldn't
    // move to it.
    if (target == muru && PlayerbotAI::IsTank(bot) && IsMuruHeldForBot(botAI, muru))
        return 0.0f;

    if (!IsMuruDarknessActive(muru))
        return 1.0f;

    // Moving into Darkness to pick up a target is permitted only for the main tank to pick up
    // Entropius if a phase transition happens during Darkness.
    if (target && IsMeleeTargetInMuruDarkness(muru, target))
    {
        if (target->GetEntry() != Id(SwpNpcs::NPC_ENTROPIUS) || !PlayerbotAI::IsTank(bot) ||
            !PlayerbotAI::IsMainTank(bot))
        {
            return 0.0f;
        }
    }
    else if (target &&
        target->GetExactDist2d(GetMuruHoldingPosition(bot)) < MURU_HOLDING_POSITION_RADIUS)
    {
        return 1.0f;
    }

    // Any other reach action during Darkness: tanks only, after the early window.
    return PlayerbotAI::IsTank(bot) && !IsMuruDarknessEarlyWindowActive(muru) ? 1.0f : 0.0f;
}

// A brief hold, on Entropius only (not adds), for ENTROPIUS_DPS_HOLD_MS at the start of phase 2.
float MuruHoldDpsOnEntropiusMultiplier::GetValueInEncounter(Action* action)
{
    if (PlayerbotAI::IsTank(bot))
        return 1.0f;

    if (!IsDpsHoldCandidate(bot, action) || dynamic_cast<MuruAssignDpsPriorityAction*>(action))
        return 1.0f;

    Unit* target = action->GetTarget();
    if (!target || target->GetEntry() != Id(SwpNpcs::NPC_ENTROPIUS))
        return 1.0f;

    return IsEntropiusDpsHoldActive(bot) ? GetDpsHoldValue(bot, action) : 1.0f;
}

// Unlike most DPS holds, this one covers tanks, because M'uru can't be tanked.
float MuruHoldDpsOnMuruMultiplier::GetValueInEncounter(Action* action)
{
    if (!IsDpsHoldCandidate(bot, action) || dynamic_cast<MuruAssignDpsPriorityAction*>(action))
        return 1.0f;

    Unit* muru = GetEncounterBoss();
    if (!muru || action->GetTarget() != muru)
        return 1.0f;

    return IsMuruHeldForBot(botAI, muru) ? GetDpsHoldValue(bot, action) : 1.0f;
}

float MuruLetMagesStealSpellFuryMultiplier::GetValueInEncounter(Action* action)
{
    uint8 const botClass = bot->getClass();
    if (botClass != CLASS_HUNTER && botClass != CLASS_SHAMAN)
        return 1.0f;

    if (!dynamic_cast<CastPurgeAction*>(action) &&
        !dynamic_cast<CastTranquilizingShotAction*>(action))
    {
        return 1.0f;
    }

    Unit* target = action->GetTarget();
    if (!target || target->GetEntry() != Id(SwpNpcs::NPC_SHADOWSWORD_FURY_MAGE))
        return 1.0f;

    return IsSpellFuryReservedForMages(target) ? 0.0f : 1.0f;
}

// M'uru turns unselectable when defeated, 9s before Entropius appears. If no adds are up during
// that period, bots switch to their non-combat engines. Keeping them in combat stops undesirable
// non-combat actions (e.g., healers using weak heals, tanks and DPS wasting mana healing).
float MuruHoldCombatThroughTransitionMultiplier::GetValueInEncounter(Action* action)
{
    if (!dynamic_cast<DropTargetAction*>(action))
        return 1.0f;

    Unit* muru = GetEncounterBoss();
    if (!muru || !muru->IsAlive() || IsMuruPhaseActive(muru))
        return 1.0f;

    return FindThreatTarget(bot, "entropius") ? 1.0f : 0.0f;
}
