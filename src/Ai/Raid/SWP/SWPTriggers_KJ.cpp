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

bool KiljaedenHandsOfTheDeceiverAreActiveTrigger::IsActiveInEncounter()
{
    return !GetKiljaedenHands(botAI).empty();
}

bool KiljaedenHandsShouldBeTankedSeparatelyTrigger::IsActiveInEncounter()
{
    if (!PlayerbotAI::IsTank(bot))
        return false;

    Unit* hand = GetKiljaedenTankedHand(botAI);
    return hand && AI_VALUE(Unit*, "current target") != hand;
}

bool KiljaedenHunterShouldMisdirectTrigger::IsActiveInEncounter()
{
    if (bot->getClass() != CLASS_HUNTER || !CanUseMisdirection(bot))
        return false;

    Unit* hand = nullptr;
    Player* tank = nullptr;
    return TryGetKiljaedenMisdirect(botAI, hand, tank) && hand->GetVictim() != tank;
}

bool KiljaedenShouldHoldDpsAtStartTrigger::IsActiveInEncounter()
{
    KiljaedenEncounterState const* state = FindKiljaedenState(bot->GetInstanceId());
    if (state && state->dpsHoldStartMs)
        return false;

    // Kil'jaeden becoming attackable puts the raid on his threat list. Not until then does the
    // tracker start the hold's clock, ensuring no bot attacks Kil'jaeden before it starts.
    return GetEncounterBoss() && IsMechanicTrackerBot(bot, SWP_MAP_ID);
}

bool KiljaedenDpsHoldIsActiveTrigger::IsActiveInEncounter()
{
    return IsKiljaedenStartDpsHoldActive(botAI);
}

bool KiljaedenShouldBeTankedTrigger::IsActiveInEncounter()
{
    return PlayerbotAI::IsTank(bot) && AreKiljaedenPositionsActive(bot);
}

bool KiljaedenMeleeShouldSplitIntoTwoGroupsTrigger::IsActiveInEncounter()
{
    return PlayerbotAI::IsMelee(bot) && !PlayerbotAI::IsTank(bot) &&
        AreKiljaedenPositionsActive(bot);
}

bool KiljaedenRangedShouldKeepFormationTrigger::IsActiveInEncounter()
{
    if (!PlayerbotAI::IsRanged(bot) || !AreKiljaedenPositionsActive(bot))
        return false;

    // Allow Demo Locks with Metamorphosis to AoE the Reflections they can reach without entering
    // the Knockback because of their extremely strong AoE damage.
    if (bot->getClass() != CLASS_WARLOCK || !bot->HasAura(Id(SwpSpells::SPELL_METAMORPHOSIS)))
        return true;

    for (ObjectGuid const& guid : context->GetValue<GuidVector>("attackers")->RefGet())
    {
        Unit* unit = botAI->GetUnit(guid);
        if (unit && unit->GetEntry() == Id(SwpNpcs::NPC_SINISTER_REFLECTION) &&
            !IsMeleeBlockedByKiljaedenKnockback(*bot, *unit))
        {
            return false;
        }
    }

    return true;
}

bool KiljaedenFireBloomOnImmunityClassTrigger::IsActiveInEncounter()
{
    if (!bot->HasAura(Id(SwpSpells::SPELL_FIRE_BLOOM)))
        return false;

    Unit* kiljaeden = GetEncounterBoss();
    return kiljaeden && CanClearKiljaedenFireBloomWithImmunity(bot, kiljaeden);
}

bool KiljaedenCastingDarknessOfAThousandSoulsTrigger::IsActiveInEncounter()
{
    if (HasKiljaedenDragonAura(bot))
        return false;

    Unit* kiljaeden = GetEncounterBoss();
    if (!kiljaeden || !IsKiljaedenCastingDarknessOfAThousandSouls(kiljaeden))
        return false;

    // With no dragon up, an orb is the raid's only hope.
    return !ShouldUseKiljaedenDragonOrb(bot, kiljaeden);
}

bool KiljaedenDragonOrbIsActiveTrigger::IsActiveInEncounter()
{
    return ShouldUseKiljaedenDragonOrb(bot, GetEncounterBoss());
}

bool KiljaedenBotControlsDragonTrigger::IsActiveInEncounter()
{
    return HasKiljaedenDragonAura(bot) && GetKiljaedenControlledDragon(bot);
}

// Shield of the Blue stuns the dragon that casts it. The dragon dies on the last tick of its
// second Shield, before the stun expires. The possession ends before the stun is removed,
// so the unroot is applied to the dragon, while the orb user bot is left with the root flag set.
bool KiljaedenStaleRootAfterDragonTrigger::IsActiveInEncounter()
{
    if (!HasUsedKiljaedenDragonOrb(bot) || HasKiljaedenDragonAura(bot))
        return false;

    return HasStaleRootFlag(bot);
}

// XorWoW, beyond upstream

bool KiljaedenShouldAnnounceDragonOrbUserTrigger::IsActiveInEncounter()
{
    return ShouldAnnounceKiljaedenDragonOrbUser(bot);
}

bool KiljaedenHandsShouldBeSeparatedTrigger::IsActiveInEncounter()
{
    if (!PlayerbotAI::IsTank(bot))
        return false;

    Unit* hand = GetKiljaedenTankedHand(botAI);
    if (!hand || hand->GetVictim() != bot || !bot->IsWithinMeleeRange(hand))
        return false;

    Position position;
    return TryGetKiljaedenHandTankPosition(botAI, position) &&
        bot->GetExactDist2d(position) > SWP_ARRIVAL_DISTANCE;
}

bool KiljaedenRangedHasPriorityTargetTrigger::IsActiveInEncounter()
{
    Unit* target = GetKiljaedenRangedPriorityTarget(botAI);
    return target && AI_VALUE(Unit*, "current target") != target;
}

// An immunity that cleared Fire Bloom has done its work. During Darkness it may save the bot.
bool KiljaedenImmunityToCancelTrigger::IsActiveInEncounter()
{
    return !bot->HasAura(Id(SwpSpells::SPELL_FIRE_BLOOM)) && GetCancelableSelfImmunity(bot) != 0 &&
        !IsKiljaedenCastingDarknessOfAThousandSouls(GetEncounterBoss());
}
