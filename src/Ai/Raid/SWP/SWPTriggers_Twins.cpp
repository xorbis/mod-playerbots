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

bool EredarTwinsShouldLeaveBalconyTrigger::IsActiveInEncounter()
{
    if (bot->GetPositionZ() <= EREDAR_TWINS_BALCONY_Z)
        return false;

    Unit* alythess = FindAlythess(bot);
    Unit* sacrolash = FindSacrolash(bot);
    if (IsEredarTwinsConflagrationTarget(bot, alythess, sacrolash))
        return false;

    if (PlayerbotAI::IsMelee(bot))
        return true;

    // A ranged bot Sacrolash is chasing jumps down so she doesn't run up the ramp to the balcony.
    if (sacrolash)
        return sacrolash->GetVictim() == bot;

    // Healers wait out any Conflagration, since its target may be on the balcony, out of reach from
    // below.
    return !PlayerbotAI::IsHeal(bot) || !IsEredarTwinsConflagrationActive(bot, alythess, nullptr);
}

// Hunters misdirect all through phase 1 and not in phase 2.
bool EredarTwinsHunterShouldMisdirectTrigger::IsActiveInEncounter()
{
    return bot->getClass() == CLASS_HUNTER && CanUseMisdirection(bot) && FindSacrolash(bot);
}

bool EredarTwinsSacrolashShouldBeTankedTrigger::IsActiveInEncounter()
{
    if (bot->GetPositionZ() > EREDAR_TWINS_BALCONY_Z || !IsSacrolashTank(bot))
        return false;

    Unit* sacrolash = FindSacrolash(bot);
    return sacrolash && !IsEredarTwinsConflagrationTarget(bot, FindAlythess(bot), sacrolash);
}

bool EredarTwinsAlythessShouldBeTankedTrigger::IsActiveInEncounter()
{
    if (bot->GetPositionZ() > EREDAR_TWINS_BALCONY_Z || !IsAlythessTank(bot))
        return false;

    return !IsEredarTwinsConflagrationTarget(bot, FindAlythess(bot), FindSacrolash(bot));
}

bool EredarTwinsRangedShouldStackOnBalconyTrigger::IsActiveInEncounter()
{
    if (!PlayerbotAI::IsRanged(bot))
        return false;

    Unit* sacrolash = FindSacrolash(bot);
    if (!sacrolash || sacrolash->GetVictim() == bot)
        return false;

    return !IsEredarTwinsConflagrationTarget(bot, FindAlythess(bot), sacrolash);
}

bool EredarTwinsOnlyAlythessRemainsTrigger::IsActiveInEncounter()
{
    if (bot->GetPositionZ() > EREDAR_TWINS_BALCONY_Z)
        return false;

    if (IsAlythessTank(bot) || FindSacrolash(bot))
        return false;

    return !IsEredarTwinsConflagrationTarget(bot, FindAlythess(bot), nullptr);
}

bool EredarTwinsAlythessTargetsNonTankTrigger::IsActiveInEncounter()
{
    return IsHoldingAlythessAggro(bot, FindAlythess(bot));
}

bool EredarTwinsTooManyFlameTouchedStacksTrigger::IsActiveInEncounter()
{
    uint8 const botClass = bot->getClass();
    if (botClass != CLASS_ROGUE && botClass != CLASS_MAGE && botClass != CLASS_PALADIN)
        return false;

    if (PlayerbotAI::IsTank(bot))
        return false;

    Aura const* flameSear = bot->GetAura(Id(SwpSpells::SPELL_FLAME_SEAR));
    if (!flameSear || flameSear->GetDuration() < FLAME_SEAR_MIN_REMAINING_MS)
        return false;

    Aura const* flameTouched = bot->GetAura(Id(SwpSpells::SPELL_FLAME_TOUCHED));
    return flameTouched && flameTouched->GetStackAmount() >= FLAME_TOUCHED_PROTECT_STACKS;
}

bool EredarTwinsShouldHoldDpsAtStartTrigger::IsActiveInEncounter()
{
    EredarTwinsEncounterState const* state = FindEredarTwinsState(bot->GetInstanceId());
    if (state && state->dpsHoldStartMs)
        return false;

    return GetEncounterBoss() && IsMechanicTrackerBot(bot, SWP_MAP_ID);
}

bool EredarTwinsShouldFocusAttacksTrigger::IsActiveInEncounter()
{
    // Sacrolash tanks are included only to attack Alythess after Sacrolash is dead.
    return !PlayerbotAI::IsTank(bot) || (!IsAlythessTank(bot) && !FindSacrolash(bot));
}

bool EredarTwinsShouldManagePetAggressionTrigger::IsActiveInEncounter()
{
    if (!HasControllableMinion(bot))
        return false;

    return IsMinionStanceWrongForHold(bot, IsEredarTwinsStartHoldWindowActive(bot));
}

// Vanish interrupts the Conflagration cast, so a rogue that can Vanish does not need to run. In the
// very unlikely event that the rogue cannot Vanish during the cast but does while the missile is
// in-flight, the missile still lands and damages party members in range, but the rogue is not
// damaged or disoriented due to Vanish's SPELL_EFFECT_SANCTUARY, so it is still worth the cooldown.
bool EredarTwinsConflagrationTargetingRogueTrigger::IsActiveInEncounter()
{
    if (bot->getClass() != CLASS_ROGUE || bot->HasAura(Id(SwpSpells::SPELL_CONFLAGRATION)) ||
        bot->HasSpellCooldown(Id(SwpSpells::SPELL_VANISH_RANK_1)))
    {
        return false;
    }

    return IsEredarTwinsConflagrationTarget(bot, FindAlythess(bot), FindSacrolash(bot));
}

bool EredarTwinsActiveConflagrationTargetTrigger::IsActiveInEncounter()
{
    return IsEredarTwinsConflagrationTarget(bot, FindAlythess(bot), FindSacrolash(bot));
}

bool EredarTwinsConflagrationTargetIsStunnedTrigger::IsActiveInEncounter()
{
    uint8 const botClass = bot->getClass();
    if (botClass != CLASS_PALADIN && botClass != CLASS_PRIEST)
        return false;

    return FindEredarTwinsStunnedConflagrationTarget(bot);
}

// XorWoW, beyond upstream

bool EredarTwinsAlythessHasPyrogenicsTrigger::IsActiveInEncounter()
{
    uint32 spellId = 0;
    return FindPyrogenicsToRemove(bot, spellId);
}

bool EredarTwinsTooManyDarkTouchedStacksTrigger::IsActiveInEncounter()
{
    return FindBlazeToClearDarkTouched(bot);
}

// Out of Shadowfury to run with a Conflagration, or out of the disorient once nobody is near.
bool EredarTwinsShouldUsePvpTrinketTrigger::IsActiveInEncounter()
{
    if (bot->HasAura(Id(SwpSpells::SPELL_CONFLAGRATION)))
    {
        if (GetNearestPlayerInRadius(bot, CONFLAGRATION_SPLASH_RADIUS))
            return false;
    }
    else if (!bot->HasAura(Id(SwpSpells::SPELL_SHADOWFURY)) ||
             !IsEredarTwinsConflagrationTarget(bot, FindAlythess(bot), FindSacrolash(bot)))
    {
        return false;
    }

    return FindPvpTrinket(bot);
}
