/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SWPMultipliers.h"
#include "ChooseTargetActions.h"
#include "DruidActions.h"
#include "DruidBearActions.h"
#include "EncounterHelpers.h"
#include "FollowActions.h"
#include "GenericSpellActions.h"
#include "HunterActions.h"
#include "MageActions.h"
#include "NonCombatActions.h"
#include "PaladinActions.h"
#include "Playerbots.h"
#include "ReachTargetActions.h"
#include "RogueActions.h"
#include "ShamanActions.h"
#include "SWPActions.h"
#include "SWPShared.h"
#include "ThreatHelpers.h"
#include "WarriorActions.h"
#include "WipeAction.h"

using namespace SwpHelpers;
using namespace EncounterHelpers;

// Upstream's shared rules, for this boss. No drinking between the Hands and Kil'jaeden, Cloak of
// Shadows is for Fire Bloom, cooldowns are for phase 3 and Bloodlust for phase 4, the tightest race.
float KiljaedenManageCooldownsMultiplier::GetValueInEncounter(Action* action)
{
    if (dynamic_cast<DrinkAction*>(action) || dynamic_cast<EatAction*>(action) ||
        dynamic_cast<CastCloakOfShadowsAction*>(action))
    {
        return 0.0f;
    }

    if (!IsDpsCooldownAction(bot, action))
        return 1.0f;

    Unit* kiljaeden = GetEncounterBoss();
    if (!kiljaeden)
        return 0.0f;

    bool const isBloodlust = dynamic_cast<CastHeroismAction*>(action) ||
        dynamic_cast<CastBloodlustAction*>(action);
    float const healthPct = isBloodlust ? KILJAEDEN_PHASE4_HEALTH_PCT : KILJAEDEN_PHASE3_HEALTH_PCT;
    return kiljaeden->GetHealthPct() > healthPct ? 0.0f : 1.0f;
}

float KiljaedenKeepPriorityTargetMultiplier::GetValueInEncounter(Action* action)
{
    return dynamic_cast<DpsAssistAction*>(action) && GetKiljaedenRangedPriorityTarget(botAI) ?
        0.0f : 1.0f;
}

float KiljaedenSingleTargetHandsMultiplier::GetValueInEncounter(Action* action)
{
    // The only Shaman spell classified as ActionThreatType::Aoe is Chain Lightning, which is a
    // strong single-target spell in addition to providing AoE damage.
    if (bot->getClass() == CLASS_SHAMAN)
        return 1.0f;

    if (!PlayerbotAI::IsDps(bot))
        return 1.0f;

    if (!dynamic_cast<CastDebuffSpellOnAttackerAction*>(action) &&
        action->getThreatType() != Action::ActionThreatType::Aoe)
    {
        return 1.0f;
    }

    return GetKiljaedenHands(botAI).empty() ? 1.0f : 0.0f;
}

// With a tank for each Hand, only a Hand's own tank taunts it, and no hunter misdirects a Hand
// onto the main tank.
float KiljaedenHandsControlThreatMultiplier::GetValueInEncounter(Action* action)
{
    bool const isMainTankMisdirect =
        bot->getClass() == CLASS_HUNTER && dynamic_cast<CastMisdirectionOnMainTankAction*>(action);
    if (!isMainTankMisdirect && !IsTauntAction(bot, action))
        return 1.0f;

    // The adds that come with Kil'jaeden belong to the other tanks.
    if (isMainTankMisdirect && GetEncounterBoss())
        return 0.0f;

    if (GetKiljaedenHands(botAI).empty() || !AreKiljaedenHandTanksAssigned(botAI))
        return 1.0f;

    if (isMainTankMisdirect)
        return 0.0f;

    if (dynamic_cast<CastChallengingShoutAction*>(action) ||
        dynamic_cast<CastChallengingRoarAction*>(action) ||
        dynamic_cast<CastRighteousDefenseAction*>(action))
    {
        return 0.0f;
    }

    std::optional<KiljaedenHand> const which = GetKiljaedenHandIdentity(action->GetTarget());
    if (!which)
        return 1.0f;

    // Any tank may taunt a Hand whose assigned tank is dead.
    Player* const handTank = GetKiljaedenHandTank(botAI, *which);
    return !handTank || handTank == bot ? 1.0f : 0.0f;
}

float KiljaedenDisableMainTankAssistMultiplier::GetValueInEncounter(Action* action)
{
    if (botAI->GetState() == BOT_STATE_NON_COMBAT)
        return 1.0f;

    if (!dynamic_cast<TankAssistAction*>(action))
        return 1.0f;

    Unit* kiljaeden = GetEncounterBoss();
    return kiljaeden && kiljaeden->GetVictim() == bot ? 0.0f : 1.0f;
}

float KiljaedenHoldDpsAtStartMultiplier::GetValueInEncounter(Action* action)
{
    if (!IsDpsHoldCandidate(bot, action) || !IsKiljaedenStartDpsHoldActive(botAI) ||
        dynamic_cast<KiljaedenAttackPriorityTargetAction*>(action))
    {
        return 1.0f;
    }

    Unit* kiljaeden = GetEncounterBoss();
    if (!kiljaeden)
        return 1.0f;

    // Ranged are not held from attacking remaining Volatile Felfire Fiends.
    if (PlayerbotAI::IsRanged(bot) && action->GetTarget() != kiljaeden &&
        AI_VALUE(Unit*, "current target") != kiljaeden)
    {
        return 1.0f;
    }

    return GetDpsHoldValue(bot, action);
}

float KiljaedenControlMovementMultiplier::GetValueInEncounter(Action* action)
{
    bool const isReachSpell = dynamic_cast<CastReachTargetSpellAction*>(action);
    bool const isTeleport = IsBlinkOrDisengage(bot, action) || IsKillingSpree(bot, action);
    if (!isReachSpell && !isTeleport && !dynamic_cast<MovementAction*>(action))
        return 1.0f;

    if (!GetEncounterBoss() && !AreKiljaedenHandsDefeated(bot))
        return 1.0f;

    // Charges go straight to their target, into Kil'jaeden's Knockback if he is in the way.
    if (isReachSpell)
    {
        Unit* target = action->GetTarget();
        return target && IsLineThroughKiljaedenKnockback(*bot, *target) ? 0.0f : 1.0f;
    }

    // Killing Spree teleports the rogue into Kil'jaeden's Knockback.
    if (isTeleport)
        return 0.0f;

    if (dynamic_cast<ReachTargetAction*>(action))
        return IsReachTargetHeld(action) ? 0.0f : 1.0f;

    return dynamic_cast<CombatFormationMoveAction*>(action) || dynamic_cast<FleeAction*>(action) ||
        dynamic_cast<FollowAction*>(action) ? 0.0f : 1.0f;
}

// Once the Hands are down, everyone but the tanks has a fixed position, and a reach goes straight
// to its target, possibly through Kil'jaeden's Knockback or into Fire Bloom or Armageddon.
bool KiljaedenControlMovementMultiplier::IsReachTargetHeld(Action* action)
{
    // Demo Locks in Metamorphosis leave their positions to melee Reflections they can reach
    // without crossing Kil'jaeden's Knockback.
    if (bot->getClass() == CLASS_WARLOCK && bot->HasAura(Id(SwpSpells::SPELL_METAMORPHOSIS)) &&
        dynamic_cast<ReachMeleeAction*>(action))
    {
        Unit* target = action->GetTarget();
        return !target || target->GetEntry() != Id(SwpNpcs::NPC_SINISTER_REFLECTION) ||
            IsMeleeBlockedByKiljaedenKnockback(*bot, *target);
    }

    return !PlayerbotAI::IsTank(bot);
}

float KiljaedenPrioritizeDarknessProtectionMultiplier::GetValueInEncounter(Action* action)
{
    if (!dynamic_cast<MovementAction*>(action))
        return 1.0f;

    if (dynamic_cast<AttackAction*>(action) ||
        dynamic_cast<KiljaedenStackForShieldOfTheBlueAction*>(action) ||
        dynamic_cast<KiljaedenUseDragonOrbAction*>(action))
    {
        return 1.0f;
    }

    if (HasKiljaedenDragonAura(bot))
        return 1.0f;

    Unit* kiljaeden = GetEncounterBoss();
    return kiljaeden && IsKiljaedenCastingDarknessOfAThousandSouls(kiljaeden) ? 0.0f : 1.0f;
}

float KiljaedenControlDragonMultiplier::GetValueInEncounter(Action* action)
{
    if (!HasKiljaedenDragonAura(bot))
        return 1.0f;

    return dynamic_cast<KiljaedenDragonBuffAndProtectRaidAction*>(action) ||
        dynamic_cast<WipeAction*>(action) ? 1.0f : 0.0f;
}
