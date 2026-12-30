/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SWPTriggers.h"
#include "EncounterHelpers.h"
#include "Pet.h"
#include "Playerbots.h"
#include "SWPShared.h"
#include "ThreatHelpers.h"

using namespace SwpHelpers;
using namespace EncounterHelpers;

bool MuruHunterShouldMisdirectTrigger::IsActiveInEncounter()
{
    if (bot->getClass() != CLASS_HUNTER || !CanUseMisdirection(bot))
        return false;

    Unit* voidSentinel = FindThreatTarget(bot, "void sentinel");
    if (voidSentinel && voidSentinel->GetHealthPct() > MURU_MISDIRECT_MIN_TARGET_HEALTH_PCT)
        return true;

    Unit* entropius = FindThreatTarget(bot, "entropius");
    return entropius && entropius->GetHealthPct() > MURU_MISDIRECT_MIN_TARGET_HEALTH_PCT;
}

bool MuruEntropiusShouldBeTankedTrigger::IsActiveInEncounter()
{
    if (!PlayerbotAI::IsTank(bot) || !PlayerbotAI::IsMainTank(bot))
        return false;

    Unit* entropius = FindThreatTarget(bot, "entropius");
    return entropius && AI_VALUE(Unit*, "current target") != entropius;
}

bool MuruTankIsAttackingHeldMuruTrigger::IsActiveInEncounter()
{
    if (!PlayerbotAI::IsTank(bot))
        return false;

    Unit* muru = GetEncounterBoss();
    return muru && IsAttackingTarget(bot, muru) && IsMuruHeldForBot(botAI, muru);
}

bool MuruTankHasNothingToTankWhileMuruIsHeldTrigger::IsActiveInEncounter()
{
    if (!PlayerbotAI::IsTank(bot))
        return false;

    Unit* target = AI_VALUE(Unit*, "current target");
    if (target && target->IsAlive() && !IsMuruVoidSentinelTankedByOther(bot, target))
        return false;

    Unit* muru = GetEncounterBoss();
    return muru && IsMuruHeldForBot(botAI, muru);
}

bool MuruRangedShouldStackOrSpreadTrigger::IsActiveInEncounter()
{
    return PlayerbotAI::IsRanged(bot);
}

// The tracker is checked before state because this trigger needs to run through all of phase 1.
bool MuruShouldHoldDpsOnEntropiusTrigger::IsActiveInEncounter()
{
    if (!IsMechanicTrackerBot(bot, SWP_MAP_ID))
        return false;

    MuruEncounterState const* state = FindMuruState(bot->GetInstanceId());
    if (state && state->entropiusDpsHoldStartMs)
        return false;

    return FindThreatTarget(bot, "entropius");
}

bool MuruShouldAssignDpsPriorityTrigger::IsActiveInEncounter()
{
    return PlayerbotAI::IsDps(bot);
}

bool MuruVoidSentinelShouldBeTankedTrigger::IsActiveInEncounter()
{
    return PlayerbotAI::IsTank(bot) && FindThreatTarget(bot, "void sentinel");
}

bool MuruEntranceShouldBeGuardedTrigger::IsActiveInEncounter()
{
    if (!PlayerbotAI::IsAssistTankOfIndex(bot, 1, true))
        return false;

    Unit* muru = GetEncounterBoss();
    if (!IsMuruPhaseActive(muru))
        return false;

    Unit* voidSentinel = FindThreatTarget(bot, "void sentinel");
    if (voidSentinel && voidSentinel->GetVictim() == bot)
        return false;

    return !FindThreatTarget(bot, "shadowsword fury mage") &&
        !FindThreatTarget(bot, "shadowsword berserker");
}

bool MuruDarkFiendsSpawnedTrigger::IsActiveInEncounter()
{
    uint8 const botClass = bot->getClass();
    if (botClass == CLASS_PRIEST)
        return IsMuruDarkFiendInSpellReach(botAI, Id(SwpSpells::SPELL_DISPEL_MAGIC_RANK_1));

    return botClass == CLASS_SHAMAN &&
        IsMuruDarkFiendInSpellReach(botAI, Id(SwpSpells::SPELL_PURGE_RANK_1));
}

bool MuruDarknessIsActiveTrigger::IsActiveInEncounter()
{
    if (!PlayerbotAI::IsMelee(bot))
        return false;

    Unit* muru = GetEncounterBoss();
    if (!IsMuruDarknessActive(muru))
        return false;

    // Darkness lasts 20s, and Entropius is summoned 9s after M'uru's phase ends, so Darkness cast
    // late in phase 1 can still be up. The main tank must go in anyway to pick up Entropius.
    return IsMuruPhaseActive(muru) || !PlayerbotAI::IsTank(bot) ||
        !PlayerbotAI::IsMainTank(bot) || !FindThreatTarget(bot, "entropius");
}

bool MuruBerserkerHasFlurryTrigger::IsActiveInEncounter()
{
    return FindMuruBerserkerToStun(botAI);
}

bool MuruBerserkerCanBeDisarmedTrigger::IsActiveInEncounter()
{
    return FindMuruBerserkerToDisarm(botAI, GetReadyBerserkerDisarm(bot));
}

bool MuruFuryMageCastingFelFireballTrigger::IsActiveInEncounter()
{
    return FindMuruFuryMageToInterrupt(botAI);
}

bool MuruFuryMageHasSpellFuryTrigger::IsActiveInEncounter()
{
    return FindMuruFuryMageToSpellsteal(botAI);
}

bool MuruVoidSpawnAvailableForEnslaveTrigger::IsActiveInEncounter()
{
    if (bot->getClass() != CLASS_WARLOCK || bot->GetCharm())
        return false;

    return FindAvailableVoidSpawnForEnslave(botAI);
}

bool MuruWarlockHasEnslavedVoidSpawnTrigger::IsActiveInEncounter()
{
    return bot->getClass() == CLASS_WARLOCK && GetEnslavedVoidSpawn(bot);
}

bool MuruVoidZoneIsNearTrigger::IsActiveInEncounter()
{
    return !IsMuruPhaseActive(GetEncounterBoss()) && IsMuruVoidZoneNear(botAI);
}

// Phase 1 fiends spawn around M'uru, where Mass Dispel kills them before they reach anyone, so
// no one needs to move away from them.
bool MuruDarkFiendIsNearTrigger::IsActiveInEncounter()
{
    return !IsMuruPhaseActive(GetEncounterBoss()) && IsMuruDarkFiendNear(botAI);
}

bool MuruTheSingularityIsNearTrigger::IsActiveInEncounter()
{
    Unit* entropius = FindThreatTarget(bot, "entropius");
    if (!entropius)
        return false;

    Creature* singularity = GetNearestMuruSingularity(bot);
    return singularity && bot->GetExactDist(singularity) < GetSingularityClearance(bot, entropius);
}

// An enslaved Void Spawn is commanded by its own action, so its stance isn't managed here.
bool MuruShouldManagePetAggressionTrigger::IsActiveInEncounter()
{
    if (!HasControllableMinion(bot) || GetEnslavedVoidSpawn(bot))
        return false;

    return IsMinionStanceWrongForHold(bot, ShouldMuruPetsBePassive(botAI, GetEncounterBoss()));
}

bool MuruPetShouldSwitchTargetTrigger::IsActiveInEncounter()
{
    Pet* pet = bot->GetPet();
    if (!pet || !pet->IsAlive())
        return false;

    Unit* muru = GetEncounterBoss();
    bool const shouldBePassive = ShouldMuruPetsBePassive(botAI, muru);
    if (pet->HasReactState(REACT_PASSIVE) && !shouldBePassive)
        return false;

    if (Unit* target = GetMuruPetTarget(botAI, pet, muru))
        return pet->GetVictim() != target;

    return shouldBePassive && muru && pet->GetVictim() == muru;
}

// XorWoW, beyond upstream

bool MuruTankHasBerserkerForBossTrigger::IsActiveInEncounter()
{
    return FindMuruBerserkerToBringToBoss(botAI) &&
        bot->GetExactDist2d(MURU_ADD_TANK_POSITION) > SWP_ARRIVAL_DISTANCE;
}

bool MuruVoidSentinelCastingVoidBlastTrigger::IsActiveInEncounter()
{
    uint32 spellId = 0;
    return FindMuruVoidBlastToCounter(botAI, spellId);
}
