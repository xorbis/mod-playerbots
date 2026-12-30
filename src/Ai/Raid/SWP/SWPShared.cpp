/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SWPShared.h"
#include "Playerbots.h"
#include "SpellMgr.h"
#include "ThreatHelpers.h"
#include <algorithm>
#include <mutex>
#include <unordered_map>

using namespace EncounterHelpers;

namespace SwpHelpers
{

namespace
{

std::mutex swpStateMutex;
std::unordered_map<uint32, SwpInstanceState> swpStates;

}

Unit* GetSwpBoss(Player* bot, SwpBosses boss)
{
    if (!IsBossInProgress(bot, SWP_MAP_ID, Id(boss)))
        return nullptr;

    switch (boss)
    {
        case SwpBosses::DATA_FELMYST:
            return FindThreatTarget(bot, "felmyst");
        case SwpBosses::DATA_EREDAR_TWINS:
            return FindThreatTarget(bot, "grand warlock alythess");
        case SwpBosses::DATA_MURU:
            return FindThreatTarget(bot, "m'uru");
        case SwpBosses::DATA_KILJAEDEN:
            return FindThreatTarget(bot, "kil'jaeden");
    }

    return nullptr;
}

// Ice Block and Divine Shield stop a bot from contributing so should be cancelled; a Holy Paladin's
// Divine Shield and Cloak of Shadows don't so they can remain for their duration. A tank cancels at
// any health, since immunity suppresses its threat and it loses aggro for the duration.
uint32 GetCancelableSelfImmunity(Player* bot)
{
    uint32 const spellId = GetSelfImmunitySpell(bot);
    if (!spellId || bot->getClass() == CLASS_ROGUE || PlayerbotAI::IsHeal(bot) ||
        (!PlayerbotAI::IsTank(bot) && bot->GetHealthPct() < KEEP_SELF_IMMUNITY_HEALTH_PCT))
    {
        return 0;
    }

    return bot->HasAura(spellId) ? spellId : 0;
}

// The cooldown to set on a creature whose spell is cast for it.
uint32 GetManualCastCooldown(uint32 spellId)
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
    if (!spellInfo)
        return IN_MILLISECONDS;

    uint32 const cooldownMs = std::max(spellInfo->GetRecoveryTime(), spellInfo->StartRecoveryTime);
    return cooldownMs ? cooldownMs : IN_MILLISECONDS;
}

// A path step that keeps the unit a tank is meleeing in front of it, flagged backwards when it
// leads away from that unit. Pass the bot's Z to MoveTo().
bool GetTankPathStep(
    Player* bot, Position const& position, float arrivalDist, Unit* tankedUnit, float& stepX,
    float& stepY, bool& backwards)
{
    backwards = false;
    if (bot->GetExactDist2d(position) <= arrivalDist)
        return false;

    // A step's direction is known only once its path is built, so a tank always takes the shorter
    // backward length rather than build a second path.
    bool const tanking = tankedUnit && tankedUnit->GetVictim() == bot &&
        bot->IsWithinMeleeRange(tankedUnit);
    float const stepDistance = tanking ? PATH_BACKWARD_STEP_DISTANCE : PATH_STEP_DISTANCE;
    if (!GetPathStepTowardPoint(bot, position, arrivalDist, stepDistance, stepX, stepY))
        return false;

    float const botX = bot->GetPositionX();
    float const botY = bot->GetPositionY();
    backwards = tanking &&
        (stepX - botX) * (tankedUnit->GetPositionX() - botX) +
        (stepY - botY) * (tankedUnit->GetPositionY() - botY) < 0.0f;

    return true;
}

Position ClosestPointOnSegment(Position const& position, Position const& start, Position const& end)
{
    float const deltaX = end.GetPositionX() - start.GetPositionX();
    float const deltaY = end.GetPositionY() - start.GetPositionY();
    float const lengthSquared = deltaX * deltaX + deltaY * deltaY;
    if (lengthSquared <= 0.0f)
        return start;

    float const ratio = std::clamp(
        ((position.GetPositionX() - start.GetPositionX()) * deltaX +
         (position.GetPositionY() - start.GetPositionY()) * deltaY) / lengthSquared, 0.0f, 1.0f);

    return Position(
        start.GetPositionX() + ratio * deltaX, start.GetPositionY() + ratio * deltaY,
        start.GetPositionZ());
}

SwpInstanceState& SwpState(uint32 instanceId)
{
    std::lock_guard lock(swpStateMutex);
    return swpStates[instanceId];
}

SwpInstanceState* FindSwpState(uint32 instanceId)
{
    std::lock_guard lock(swpStateMutex);
    auto it = swpStates.find(instanceId);
    return it != swpStates.end() ? &it->second : nullptr;
}

bool SwpResetInstance(uint32 instanceId)
{
    std::lock_guard lock(swpStateMutex);
    auto it = swpStates.find(instanceId);
    if (it == swpStates.end())
        return false;

    bool const wasSet = it->second.felmyst.has_value() || it->second.eredarTwins.has_value() ||
        it->second.muru.has_value() || it->second.kiljaeden.has_value();
    it->second = SwpInstanceState{};
    return wasSet;
}

}
