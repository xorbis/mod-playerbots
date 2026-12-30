/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SWPEncounter_KJ.h"
#include "EncounterHelpers.h"
#include "InstanceScript.h"
#include "PlayerbotAI.h"
#include "PlayerbotTextMgr.h"
#include "Playerbots.h"
#include "SWPShared.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <map>
#include <string>

using namespace EncounterHelpers;

namespace SwpHelpers
{

namespace
{

GuidVector const& GetKiljaedenAdds(Player* bot)
{
    return GetInstanceObjectList(
        SwpState(bot->GetInstanceId()).kiljaedenAdds, KILJAEDEN_ADD_CACHE_INTERVAL_MS, bot,
        FindKiljaedenAddGuids);
}

Unit* FindKiljaedenHand(std::vector<Unit*> const& hands, KiljaedenHand which)
{
    for (Unit* hand : hands)
    {
        if (GetKiljaedenHandIdentity(hand) == which)
            return hand;
    }

    return nullptr;
}

Unit* GetKiljaedenHand(PlayerbotAI* botAI, KiljaedenHand which)
{
    return FindKiljaedenHand(GetKiljaedenHands(botAI), which);
}

// A stun or silence that lets a bot control a side Hand (west or east) out of melee range. The
// shortest range is Hammer of Justice, and holy paladins will move into range to cast it.
bool CanControlKiljaedenSideHand(Player* member)
{
    switch (member->getClass())
    {
        case CLASS_DEATH_KNIGHT:
            return member->HasSpell(Id(SwpSpells::SPELL_STRANGULATE));
        case CLASS_HUNTER:
            return member->HasSpell(Id(SwpSpells::SPELL_SILENCING_SHOT));
        case CLASS_PALADIN:
            return PlayerbotAI::IsHeal(member);
        case CLASS_PRIEST:
            return member->HasSpell(Id(SwpSpells::SPELL_SILENCE));
        case CLASS_WARLOCK:
            // Having rank 1 means the warlock has the talent. The cast itself still uses the
            // highest rank known.
            return member->HasSpell(Id(SwpSpells::SPELL_SHADOWFURY_RANK_1));
        default:
            return false;
    }
}

void BuildKiljaedenHandsPlan(PlayerbotAI* botAI, KiljaedenHandsPlan& plan)
{
    plan.isBuilt = true;

    Player* bot = botAI->GetBot();
    Group* group = bot->GetGroup();
    if (!group)
        return;

    Player* eastTank = GetGroupMainTank(bot);
    Player* centerTank = GetGroupAssistTank(bot, 0);
    Player* westTank = GetGroupAssistTank(bot, 1);
    if (eastTank && centerTank)
    {
        if (!westTank)
            westTank = centerTank;

        // Hands are in kill order, so the main tank holds the last one to try to have some rage
        // remaining to pick up Kil'jaeden.
        plan.tanks = { centerTank->GetGUID(), westTank->GetGUID(), eastTank->GetGUID() };
        for (uint8 index = 0; index < KILJAEDEN_HAND_COUNT; ++index)
            plan.handControlAssignments.emplace(plan.tanks[index], static_cast<KiljaedenHand>(index));
    }

    uint8 misdirectCount = 0;
    std::array<uint8, MAX_CLASSES> sideHandClassCounts = {};
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !member->IsAlive() || !bot->IsInMap(member) || !GET_PLAYERBOT_AI(member))
            continue;

        // A tank stuns or silences the Hand it tanks when there are three tanks (above), and
        // otherwise any Hand in reach.
        if (PlayerbotAI::IsTank(member))
            continue;

        ObjectGuid const guid = member->GetGUID();
        uint8 const memberClass = member->getClass();
        if (memberClass == CLASS_HUNTER)
        {
            plan.misdirectAssignments[guid] =
                static_cast<KiljaedenHand>(misdirectCount++ % KILJAEDEN_HAND_COUNT);
        }

        if (CanControlKiljaedenSideHand(member))
        {
            // Assign class by class in group order: the 1st on the east Hand (the last to die),
            // the 2nd on the west Hand, and so on.
            uint8& count = sideHandClassCounts[memberClass];
            plan.handControlAssignments[guid] =
                count++ % 2 == 0 ? KiljaedenHand::East : KiljaedenHand::West;
        }
        else if (PlayerbotAI::IsMelee(member))
        {
            // Melee dps (other than DKs) use their stuns/silences on the skulled Hand (in practice,
            // their target). DKs use Strangulate on the east/west Hands.
            plan.skullHandMelee.insert(guid);
        }
    }
}

KiljaedenHandsPlan const& GetKiljaedenHandsPlan(PlayerbotAI* botAI)
{
    KiljaedenHandsPlan& plan = KiljaedenState(botAI->GetBot()->GetInstanceId()).handsPlan;
    if (!plan.isBuilt && !GetKiljaedenHands(botAI).empty())
        BuildKiljaedenHandsPlan(botAI, plan);

    return plan;
}

bool IsOutsideArmageddons(
    Position const& position, std::vector<KiljaedenArmageddon> const& armageddons)
{
    for (KiljaedenArmageddon const& armageddon : armageddons)
    {
        if (position.GetExactDist2d(armageddon.destination) < armageddon.clearance)
            return false;
    }

    return true;
}

bool ShouldRebuildKiljaedenAssignments(std::optional<uint32>& lastRebuildMs, uint32 intervalMs)
{
    uint32 const now = getMSTime();
    if (lastRebuildMs && getMSTimeDiff(*lastRebuildMs, now) < intervalMs)
        return false;

    lastRebuildMs = now;
    return true;
}

float GetNearestArmageddonDistance(
    Position const& position, std::vector<KiljaedenArmageddon> const& armageddons)
{
    float nearestDistance = std::numeric_limits<float>::max();

    for (KiljaedenArmageddon const& armageddon : armageddons)
    {
        nearestDistance = std::min(
            nearestDistance, position.GetExactDist2d(armageddon.destination));
    }

    return nearestDistance;
}

// A point on the ring around Kil'jaeden to aim for when the straight line to the destination would
// pass through his Knockback: a little past the bot's tangent to the ring, on the side nearer the
// destination.
bool TryGetKiljaedenDetourPoint(Player* bot, Position const& destination, Position& detourPoint)
{
    if (!IsLineThroughKiljaedenKnockback(*bot, destination))
        return false;

    Position const& center = SUNWELL_CENTER_POSITION;
    float const radius = KILJAEDEN_KNOCKBACK_CLEARANCE;
    float const botDistance = std::max(bot->GetExactDist2d(center), radius);
    float const botAngle = center.GetAngle(bot);
    float const arc = Position::NormalizeOrientation(center.GetAngle(&destination) - botAngle);
    float const turn = arc <= static_cast<float>(M_PI) ? 1.0f : -1.0f;
    float const angle =
        botAngle + turn * (std::acos(radius / botDistance) + KILJAEDEN_ROUTE_LEAD_ANGLE);

    detourPoint = Position(
        center.GetPositionX() + std::cos(angle) * radius,
        center.GetPositionY() + std::sin(angle) * radius, bot->GetPositionZ());
    return true;
}

bool IsDragonOrbUserCandidate(Player* bot, Player* member)
{
    return member && member->IsAlive() && bot->IsInMap(member) && GET_PLAYERBOT_AI(member) &&
        bot->IsInSameRaidWith(member);
}

// Assistants first, as upstream's rule to choose the bot, then the damage dealer that costs the
// raid the least. The main tank is never chosen, nor a healer or a tank that isn't an assistant.
uint8 GetDragonOrbUserRank(Player* member, bool isAssistant)
{
    constexpr uint8 none = std::numeric_limits<uint8>::max();
    if (PlayerbotAI::IsMainTank(member))
        return none;

    bool const isTank = PlayerbotAI::IsTank(member);
    bool const isHealer = PlayerbotAI::IsHeal(member);
    if (isAssistant)
        return isHealer ? 2 : isTank ? 1 : 0;

    if (isTank || isHealer)
        return none;

    return PlayerbotAI::IsMelee(member) ? 3 : 4;
}

bool IsDragonOrbReady(GameObject* orb)
{
    return !orb->HasGameObjectFlag(GO_FLAG_IN_USE) &&
        !orb->HasGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
}

// Spell::TriggerGlobalCooldown's rule for a charmed caster, which a triggered cast skips.
uint32 GetManualCastGlobalCooldown(uint32 spellId)
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
    if (!spellInfo)
        return IN_MILLISECONDS;

    if (spellInfo->StartRecoveryTime)
        return spellInfo->StartRecoveryTime;

    return spellInfo->GetRecoveryTime() ? 0 : IN_MILLISECONDS;
}

bool IsDragonGroupTarget(Player* bot, Player* member)
{
    return member && member != bot && member->IsAlive() &&
        bot->IsInMap(member) && !PlayerbotAI::IsTank(member);
}

bool HasAuraFromDragon(Player* member, uint32 spellId)
{
    return spellId && member && member->HasAura(spellId);
}

} // end anonymous namespace

GuidVector FindKiljaedenAddGuids(Player* bot)
{
    GuidVector guids = FindCreatureGuidsAround(
        bot, SUNWELL_CENTER_POSITION, KILJAEDEN_ADD_SEARCH_RADIUS,
        { Id(SwpNpcs::NPC_HAND_OF_THE_DECEIVER), Id(SwpNpcs::NPC_SINISTER_REFLECTION),
          Id(SwpNpcs::NPC_VOLATILE_FELFIRE_FIEND), Id(SwpNpcs::NPC_SHIELD_ORB) });
    std::sort(guids.begin(), guids.end());
    return guids;
}

std::vector<Unit*> GetKiljaedenHands(PlayerbotAI* botAI)
{
    std::vector<Unit*> hands;
    for (ObjectGuid const& guid : GetKiljaedenAdds(botAI->GetBot()))
    {
        if (guid.GetEntry() != Id(SwpNpcs::NPC_HAND_OF_THE_DECEIVER))
            continue;

        Unit* hand = botAI->GetUnit(guid);
        if (hand && hand->IsAlive())
            hands.push_back(hand);
    }

    return hands;
}

// Read during the encounter only, where no living Hand means the last one has died. Kil'jaeden is
// summoned when the last one dies but engages 11s later.
bool AreKiljaedenHandsDefeated(Player* bot)
{
    for (ObjectGuid const& guid : GetKiljaedenAdds(bot))
    {
        if (guid.GetEntry() != Id(SwpNpcs::NPC_HAND_OF_THE_DECEIVER))
            continue;

        Creature* hand = ObjectAccessor::GetCreature(*bot, guid);
        if (hand && hand->IsAlive())
            return false;
    }

    return true;
}

Creature* GetNearestSinisterReflection(Player* bot)
{
    Creature* nearest = nullptr;
    float nearestDistance = std::numeric_limits<float>::max();
    for (ObjectGuid const& guid : GetKiljaedenAdds(bot))
    {
        if (guid.GetEntry() != Id(SwpNpcs::NPC_SINISTER_REFLECTION))
            continue;

        Creature* reflection = ObjectAccessor::GetCreature(*bot, guid);
        if (!reflection || !reflection->IsAlive())
            continue;

        float const distance = bot->GetDistance(reflection);
        if (distance < nearestDistance)
        {
            nearestDistance = distance;
            nearest = reflection;
        }
    }

    return nearest;
}

bool IsKiljaedenHandControlClaimed(Unit* hand)
{
    KiljaedenEncounterState* state = FindKiljaedenState(hand->GetInstanceId());
    if (!state)
        return false;

    auto const claimItr = state->handControlClaims.find(hand->GetGUID());
    if (claimItr == state->handControlClaims.end())
        return false;

    if (getMSTimeDiff(claimItr->second, getMSTime()) < HAND_CONTROL_CLAIM_MS)
        return true;

    state->handControlClaims.erase(claimItr);
    return false;
}

void ClaimKiljaedenHandControl(Unit* hand)
{
    KiljaedenState(hand->GetInstanceId()).handControlClaims[hand->GetGUID()] = getMSTime();
}

std::optional<KiljaedenHand> GetKiljaedenHandIdentity(Unit* hand)
{
    Creature* creature = hand ? hand->ToCreature() : nullptr;
    if (!creature || creature->GetEntry() != Id(SwpNpcs::NPC_HAND_OF_THE_DECEIVER))
        return std::nullopt;

    Position const& home = creature->GetHomePosition();
    for (uint8 index = 0; index < KILJAEDEN_HAND_COUNT; ++index)
    {
        if (home.GetExactDist2d(KILJAEDEN_HAND_SPAWN_POSITIONS[index]) <= HAND_SPAWN_TOLERANCE)
            return static_cast<KiljaedenHand>(index);
    }

    return std::nullopt;
}

// The Hand being killed: the first living one in kill order, which the tracker marks with skull.
Unit* GetKiljaedenSkullHand(PlayerbotAI* botAI)
{
    Unit* skullHand = nullptr;
    uint8 skullIndex = KILJAEDEN_HAND_COUNT;
    for (Unit* hand : GetKiljaedenHands(botAI))
    {
        std::optional<KiljaedenHand> const which = GetKiljaedenHandIdentity(hand);
        uint8 const index = which ? static_cast<uint8>(*which) : KILJAEDEN_HAND_COUNT;
        if (!skullHand || index < skullIndex)
        {
            skullHand = hand;
            skullIndex = index;
        }
    }

    return skullHand;
}

bool AreKiljaedenHandTanksAssigned(PlayerbotAI* botAI)
{
    return !GetKiljaedenHandsPlan(botAI).tanks[0].IsEmpty();
}

Player* GetKiljaedenHandTank(PlayerbotAI* botAI, KiljaedenHand which)
{
    ObjectGuid const guid = GetKiljaedenHandsPlan(botAI).tanks[static_cast<uint8>(which)];
    if (guid.IsEmpty())
        return nullptr;

    Player* tank = ObjectAccessor::GetPlayer(*botAI->GetBot(), guid);
    return tank && tank->IsAlive() ? tank : nullptr;
}

// Hunters misdirect in kill order, so the first hunter misdirects to the first assist tank, the
// second to the second assist tank, and the third to the main tank.
bool TryGetKiljaedenMisdirect(PlayerbotAI* botAI, Unit*& hand, Player*& tank)
{
    KiljaedenHandsPlan const& plan = GetKiljaedenHandsPlan(botAI);
    auto const assignmentItr = plan.misdirectAssignments.find(botAI->GetBot()->GetGUID());
    if (assignmentItr == plan.misdirectAssignments.end())
        return false;

    hand = GetKiljaedenHand(botAI, assignmentItr->second);
    tank = GetKiljaedenHandTank(botAI, assignmentItr->second);
    return hand && tank;
}

// The first of the tank's Hands, in kill order. A tank with two takes the one it doesn't hold first.
Unit* GetKiljaedenTankedHand(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    KiljaedenHandsPlan const& plan = GetKiljaedenHandsPlan(botAI);
    std::vector<Unit*> const hands = GetKiljaedenHands(botAI);
    Unit* tankedHand = nullptr;
    for (uint8 index = 0; index < KILJAEDEN_HAND_COUNT; ++index)
    {
        if (plan.tanks[index] != bot->GetGUID())
            continue;

        Unit* hand = FindKiljaedenHand(hands, static_cast<KiljaedenHand>(index));
        if (!hand)
            continue;

        if (hand->GetVictim() != bot)
            return hand;

        if (!tankedHand)
            tankedHand = hand;
    }

    return tankedHand;
}

bool IsKiljaedenHandOfOtherTank(PlayerbotAI* botAI, Unit* hand)
{
    std::optional<KiljaedenHand> const which = GetKiljaedenHandIdentity(hand);
    if (!which)
        return false;

    Player* tank = GetKiljaedenHandTank(botAI, *which);
    return tank && tank != botAI->GetBot();
}

bool TryGetKiljaedenHandTankPosition(PlayerbotAI* botAI, Position& position)
{
    KiljaedenHandsPlan const& plan = GetKiljaedenHandsPlan(botAI);
    auto const itr = std::ranges::find(plan.tanks, botAI->GetBot()->GetGUID());
    if (itr == plan.tanks.end())
        return false;

    position = KILJAEDEN_HAND_TANK_POSITIONS[std::distance(plan.tanks.begin(), itr)];
    return true;
}

// XorWoW: what ranged dps drop everything for when they reach it from where they stand: a Volatile
// Felfire Fiend, before it explodes on somebody, then a Shield Orb.
Unit* GetKiljaedenRangedPriorityTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!PlayerbotAI::IsRanged(bot) || PlayerbotAI::IsHeal(bot) || PlayerbotAI::IsTank(bot))
        return nullptr;

    Unit* currentTarget = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    float const standardSpellRange = GetStandardSpellRange(botAI);
    for (SwpNpcs const entry : { SwpNpcs::NPC_VOLATILE_FELFIRE_FIEND, SwpNpcs::NPC_SHIELD_ORB })
    {
        Unit* nearest = nullptr;
        for (ObjectGuid const& guid : GetKiljaedenAdds(bot))
        {
            if (guid.GetEntry() != Id(entry))
                continue;

            Unit* add = botAI->GetUnit(guid);
            if (!add || !add->IsAlive() ||
                !IsWithinStandardSpellRange(bot, add, standardSpellRange) ||
                !bot->IsValidAttackTarget(add) || !bot->IsWithinLOSInMap(add))
            {
                continue;
            }

            if (add == currentTarget)
                return add;

            if (!nearest || bot->GetExactDist(add) < bot->GetExactDist(nearest))
                nearest = add;
        }

        if (nearest)
            return nearest;
    }

    return nullptr;
}

bool TryGetKiljaedenControlledHand(PlayerbotAI* botAI, Unit*& hand)
{
    hand = nullptr;
    KiljaedenHandsPlan const& plan = GetKiljaedenHandsPlan(botAI);
    ObjectGuid const guid = botAI->GetBot()->GetGUID();
    if (plan.skullHandMelee.contains(guid))
    {
        hand = GetKiljaedenSkullHand(botAI);
        return true;
    }

    auto const assignmentItr = plan.handControlAssignments.find(guid);
    if (assignmentItr == plan.handControlAssignments.end())
        return false;

    std::vector<Unit*> const hands = GetKiljaedenHands(botAI);
    for (uint8 index = static_cast<uint8>(assignmentItr->second); index < KILJAEDEN_HAND_COUNT;
         ++index)
    {
        hand = FindKiljaedenHand(hands, static_cast<KiljaedenHand>(index));
        if (hand)
            return true;
    }

    hand = GetKiljaedenSkullHand(botAI);
    return true;
}

void AddKiljaedenArmageddon(uint32 instanceId, Position const& destination)
{
    PruneExpiredKiljaedenArmageddons(instanceId);
    KiljaedenState(instanceId).armageddons.push_back(
        { destination, getMSTime(), ARMAGEDDON_CLEARANCE, ARMAGEDDON_AVOIDANCE_DURATION_MS, false });
}

void AddKiljaedenShadowSpike(uint32 instanceId, Position const& destination, uint32 flightMs)
{
    PruneExpiredKiljaedenArmageddons(instanceId);
    KiljaedenEncounterState& state = KiljaedenState(instanceId);
    state.armageddons.push_back(
        { destination, getMSTime(), SHADOW_SPIKE_CLEARANCE, flightMs + SHADOW_SPIKE_LINGER_MS, true });
    // No time to lose until the next reshuffle
    state.rangedArmageddonRebuildMs.reset();
}

bool IsOutsideKiljaedenArmageddons(uint32 instanceId, Position const& position, uint32 minAgeMs)
{
    KiljaedenEncounterState const* state = FindKiljaedenState(instanceId);
    if (!state)
        return true;

    uint32 const now = getMSTime();
    for (KiljaedenArmageddon const& armageddon : state->armageddons)
    {
        if ((armageddon.isShadowSpike || getMSTimeDiff(armageddon.recordedMs, now) >= minAgeMs) &&
            position.GetExactDist2d(armageddon.destination) < armageddon.clearance)
        {
            return false;
        }
    }

    return true;
}

void PruneExpiredKiljaedenArmageddons(uint32 instanceId)
{
    KiljaedenEncounterState* state = FindKiljaedenState(instanceId);
    if (!state)
        return;

    uint32 const now = getMSTime();
    std::erase_if(state->armageddons, [now](KiljaedenArmageddon const& armageddon) {
        return getMSTimeDiff(armageddon.recordedMs, now) >= armageddon.durationMs;
    });
}

void EnsureKiljaedenRangedAssignments(Player* bot)
{
    Group* group = bot->GetGroup();
    if (!group)
        return;

    KiljaedenEncounterState& state = KiljaedenState(bot->GetInstanceId());
    if (!ShouldRebuildKiljaedenAssignments(
            state.rangedAssignmentRebuildMs, KILJAEDEN_RANGED_ASSIGNMENT_REBUILD_INTERVAL_MS))
    {
        return;
    }

    auto& assignments = state.rangedAssignments;
    std::erase_if(assignments, [bot](auto const& assignment)
    {
        Player* member = ObjectAccessor::GetPlayer(*bot, assignment.first);
        return !member || !bot->IsInSameRaidWith(member) || !GET_PLAYERBOT_AI(member) ||
            !PlayerbotAI::IsRanged(member);
    });

    std::array<uint8, KILJAEDEN_TOTAL_RANGED_SLOT_COUNT> slotCounts = {};
    for (auto const& assignment : assignments)
    {
        if (assignment.second < KILJAEDEN_TOTAL_RANGED_SLOT_COUNT)
            ++slotCounts[assignment.second];
    }

    auto const assignNextSlot = [&](Player* member)
    {
        uint8 const slotIndex = static_cast<uint8>(std::distance(
            slotCounts.begin(), std::min_element(slotCounts.begin(), slotCounts.end())));
        assignments[member->GetGUID()] = slotIndex;
        ++slotCounts[slotIndex];
    };

    std::vector<Player*> healers;
    std::vector<Player*> rangedDamage;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !bot->IsInMap(member) || !GET_PLAYERBOT_AI(member) ||
            !PlayerbotAI::IsRanged(member))
        {
            continue;
        }

        if (assignments.contains(member->GetGUID()))
            continue;

        if (PlayerbotAI::IsHeal(member))
            healers.push_back(member);
        else
            rangedDamage.push_back(member);
    }

    auto const sortByGuid = [](std::vector<Player*>& members)
    {
        std::sort(members.begin(), members.end(),
            [](Player* left, Player* right) { return left->GetGUID() < right->GetGUID(); });
    };

    sortByGuid(healers);
    sortByGuid(rangedDamage);

    for (Player* member : healers)
        assignNextSlot(member);

    for (Player* member : rangedDamage)
        assignNextSlot(member);
}

// A ranged bot whose slot is within the clearance of where an Armageddon or Shadow Spike will land moves to
// the free slot nearest its own. A slot is free if no Armageddon will land that close and fewer
// than KILJAEDEN_MAX_BOTS_PER_RANGED_SLOT bots use it. Tie-breaks are in shouldTakeCandidate.
void EnsureKiljaedenRangedArmageddonAssignments(Player* bot)
{
    struct KiljaedenRangedBotAssignment
    {
        ObjectGuid guid;
        uint8 slotIndex = 0;
    };

    struct CandidateSlotScore
    {
        uint8 slotIndex = 0;
        float moveDistance = 0.0f;
        uint8 occupancy = 0;
        float armageddonDistance = 0.0f;
    };

    uint32 const instanceId = bot->GetInstanceId();
    PruneExpiredKiljaedenArmageddons(instanceId);

    KiljaedenEncounterState* state = FindKiljaedenState(instanceId);
    if (!state)
        return;

    // With no Armageddons up, bots go back to their own slots.
    Group* group = bot->GetGroup();
    if (state->armageddons.empty() || !group)
    {
        state->rangedArmageddonAssignments.clear();
        return;
    }

    if (!ShouldRebuildKiljaedenAssignments(
            state->rangedArmageddonRebuildMs, ARMAGEDDON_ASSIGNMENT_REBUILD_INTERVAL_MS))
    {
        return;
    }

    auto const& armageddons = state->armageddons;
    auto const& assignments = state->rangedAssignments;

    std::vector<KiljaedenRangedBotAssignment> rangedBots;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !bot->IsInMap(member) || !GET_PLAYERBOT_AI(member) ||
            !PlayerbotAI::IsRanged(member))
        {
            continue;
        }

        auto const assignmentItr = assignments.find(member->GetGUID());
        if (assignmentItr == assignments.end())
            continue;

        rangedBots.push_back({ member->GetGUID(), assignmentItr->second });
    }

    // Displaced bots choose in this order, so a lower slot gets the first pick.
    std::sort(rangedBots.begin(), rangedBots.end(),
        [](KiljaedenRangedBotAssignment const& left, KiljaedenRangedBotAssignment const& right)
        {
            if (left.slotIndex != right.slotIndex)
                return left.slotIndex < right.slotIndex;

            return left.guid < right.guid;
        });

    std::array<bool, KILJAEDEN_TOTAL_RANGED_SLOT_COUNT> safeSlots = {};
    std::array<float, KILJAEDEN_TOTAL_RANGED_SLOT_COUNT> nearestArmageddonDistances = {};

    for (uint8 slotIndex = 0; slotIndex < KILJAEDEN_TOTAL_RANGED_SLOT_COUNT; ++slotIndex)
    {
        Position const& slotPosition = KILJAEDEN_RANGED_POSITIONS[slotIndex];
        safeSlots[slotIndex] = IsOutsideArmageddons(slotPosition, armageddons);
        nearestArmageddonDistances[slotIndex] =
            GetNearestArmageddonDistance(slotPosition, armageddons);
    }

    std::array<uint8, KILJAEDEN_TOTAL_RANGED_SLOT_COUNT> plannedOccupancy = {};
    auto& armageddonAssignments = state->rangedArmageddonAssignments;
    armageddonAssignments.clear();

    auto const getCandidateScore =
        [&](KiljaedenRangedBotAssignment const& rangedBot, uint8 candidateSlotIndex)
    {
        CandidateSlotScore score;
        score.slotIndex = candidateSlotIndex;
        score.moveDistance = KILJAEDEN_RANGED_POSITIONS[rangedBot.slotIndex].GetExactDist2d(
            KILJAEDEN_RANGED_POSITIONS[candidateSlotIndex]);
        score.occupancy = plannedOccupancy[candidateSlotIndex];
        score.armageddonDistance = nearestArmageddonDistances[candidateSlotIndex];
        return score;
    };

    auto const shouldTakeCandidate =
        [&](CandidateSlotScore const& candidate, CandidateSlotScore const& best, bool bestFound)
    {
        if (!bestFound)
            return true;

        if (candidate.moveDistance != best.moveDistance)
            return candidate.moveDistance < best.moveDistance;

        if (candidate.occupancy != best.occupancy)
            return candidate.occupancy < best.occupancy;

        if (candidate.armageddonDistance != best.armageddonDistance)
            return candidate.armageddonDistance > best.armageddonDistance;

        return candidate.slotIndex < best.slotIndex;
    };

    std::vector<KiljaedenRangedBotAssignment> displacedBots;
    for (KiljaedenRangedBotAssignment const& rangedBot : rangedBots)
    {
        if (!safeSlots[rangedBot.slotIndex])
        {
            displacedBots.push_back(rangedBot);
            continue;
        }

        armageddonAssignments[rangedBot.guid] = rangedBot.slotIndex;
        ++plannedOccupancy[rangedBot.slotIndex];
    }

    for (KiljaedenRangedBotAssignment const& rangedBot : displacedBots)
    {
        bool bestFound = false;
        // With no free slot, the bot keeps its own.
        CandidateSlotScore bestCandidate;
        bestCandidate.slotIndex = rangedBot.slotIndex;

        for (uint8 candidateSlotIndex = 0;
             candidateSlotIndex < KILJAEDEN_TOTAL_RANGED_SLOT_COUNT; ++candidateSlotIndex)
        {
            if (!safeSlots[candidateSlotIndex] ||
                plannedOccupancy[candidateSlotIndex] >= KILJAEDEN_MAX_BOTS_PER_RANGED_SLOT)
            {
                continue;
            }

            CandidateSlotScore const candidate = getCandidateScore(rangedBot, candidateSlotIndex);
            if (!shouldTakeCandidate(candidate, bestCandidate, bestFound))
                continue;

            bestFound = true;
            bestCandidate = candidate;
        }

        armageddonAssignments[rangedBot.guid] = bestCandidate.slotIndex;
        if (bestFound)
            ++plannedOccupancy[bestCandidate.slotIndex];
    }
}

// True for the whole of Darkness of a Thousand Souls: its 0.75s cast and its 8s channel.
bool IsKiljaedenCastingDarknessOfAThousandSouls(Unit* kiljaeden)
{
    return kiljaeden &&
        kiljaeden->FindCurrentSpellBySpellId(Id(SwpSpells::SPELL_DARKNESS_OF_A_THOUSAND_SOULS));
}

// Milliseconds until Darkness of a Thousand Souls lands. The spell is a 0.75s cast, followed by an
// 8s channel, with damage coming only at the end of the channel. The spell's timer counts down
// only the part in progress, so during the cast, the channel's duration is added.
int32 GetKiljaedenDarknessTimeLeftMs(Unit* kiljaeden)
{
    if (!kiljaeden)
        return -1;

    Spell* darkness =
        kiljaeden->FindCurrentSpellBySpellId(Id(SwpSpells::SPELL_DARKNESS_OF_A_THOUSAND_SOULS));
    if (!darkness)
        return -1;

    int32 timeLeftMs = darkness->GetCastTimeRemaining();
    if (darkness->getState() == SPELL_STATE_PREPARING)
        timeLeftMs += darkness->GetSpellInfo()->GetDuration();

    return timeLeftMs;
}

// As is standard, the hold is active until its clock is started by the mechanic tracker.
// Kil'jaeden is found once he engages the raid, which is when he becomes attackable.
bool IsKiljaedenStartDpsHoldActive(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    KiljaedenEncounterState const* state = FindKiljaedenState(bot->GetInstanceId());
    bool const isHoldActive = state && state->dpsHoldStartMs ?
        getMSTimeDiff(*state->dpsHoldStartMs, getMSTime()) < KILJAEDEN_DPS_HOLD_MS :
        GetSwpBoss(bot, SwpBosses::DATA_KILJAEDEN) != nullptr;

    return isHoldActive && (!PlayerbotAI::IsTank(bot) || !PlayerbotAI::IsMainTank(bot));
}

// From the last Hand's death, except while the bot controls a dragon or Kil'jaeden casts Darkness.
bool AreKiljaedenPositionsActive(Player* bot)
{
    Unit* kiljaeden = GetSwpBoss(bot, SwpBosses::DATA_KILJAEDEN);
    if (!kiljaeden && !AreKiljaedenHandsDefeated(bot))
        return false;

    return !HasKiljaedenDragonAura(bot) &&
        !(kiljaeden && IsKiljaedenCastingDarknessOfAThousandSouls(kiljaeden));
}

// Whether a straight line from one point to another passes too close to Kil'jaeden's center. A line
// whose nearest point to him is either end doesn't, so a bot moving away from him, or onto a
// position on the ring, goes straight.
bool IsLineThroughKiljaedenKnockback(Position const& from, Position const& to)
{
    Position const& center = SUNWELL_CENTER_POSITION;
    float const fromX = from.GetPositionX();
    float const fromY = from.GetPositionY();
    float const deltaX = to.GetPositionX() - fromX;
    float const deltaY = to.GetPositionY() - fromY;
    float const lengthSquared = deltaX * deltaX + deltaY * deltaY;
    if (lengthSquared <= 0.0f)
        return false;

    float const ratio = ((center.GetPositionX() - fromX) * deltaX +
        (center.GetPositionY() - fromY) * deltaY) / lengthSquared;
    if (ratio <= 0.0f || ratio >= 1.0f)
        return false;

    return center.GetExactDist2d(fromX + deltaX * ratio, fromY + deltaY * ratio) <
        KILJAEDEN_ROUTE_LINE_CLEARANCE;
}

// Whether meleeing a unit means entering Kil'jaeden's Knockback: the unit stands within
// KILJAEDEN_ROUTE_LINE_CLEARANCE of his center, or the straight line to it crosses the Knockback.
bool IsMeleeBlockedByKiljaedenKnockback(Position const& from, Position const& target)
{
    return SUNWELL_CENTER_POSITION.GetExactDist2d(target) < KILJAEDEN_ROUTE_LINE_CLEARANCE ||
        IsLineThroughKiljaedenKnockback(from, target);
}

// One step toward the destination. Every bot position move once the Hands are down comes through
// here, so it goes around Kil'jaeden's Knockback on the ring when the straight line would cross it.
// Moves from the standard strategies, such as reaching a target or a charge, go straight;
// KiljaedenControlMovementMultiplier handles them. Returns false once the bot is within
// arrivalDist (2D) of the destination.
bool GetKiljaedenStepToPosition(
    Player* bot, Position const& destination, float arrivalDist, float& stepX, float& stepY)
{
    if (bot->GetExactDist2d(destination) <= arrivalDist)
        return false;

    Position detourPoint;
    bool const isDetour = TryGetKiljaedenDetourPoint(bot, destination, detourPoint);
    bool backwards;
    return GetStepToPosition(
        bot, isDetour ? detourPoint : destination, isDetour ? 0.0f : arrivalDist, nullptr, stepX,
        stepY, backwards);
}

// Where a bot with Fire Bloom waits during the first part of Darkness: FIRE_BLOOM_STANDOFF from the
// stack toward the bot, rotated around the stack to just outside the Knockback ring when the
// position would otherwise fall inside it.
Position GetKiljaedenFireBloomWaitPosition(Player* bot)
{
    Position const& stack = KILJAEDEN_TANK_POSITION;
    Position const& center = SUNWELL_CENTER_POSITION;
    float const stackDistance = stack.GetExactDist2d(center);
    float const towardCenter = stack.GetAngle(&center);

    // The angle from the stack-to-center line at which the wait circle meets the ring.
    float const ringAngleCosine = (FIRE_BLOOM_STANDOFF * FIRE_BLOOM_STANDOFF +
        stackDistance * stackDistance -
        KILJAEDEN_KNOCKBACK_CLEARANCE * KILJAEDEN_KNOCKBACK_CLEARANCE) /
        (2.0f * FIRE_BLOOM_STANDOFF * stackDistance);
    float const ringAngle = std::acos(std::clamp(ringAngleCosine, -1.0f, 1.0f));

    float angle = stack.GetAngle(bot);
    float const offset = Position::NormalizeOrientation(angle - towardCenter);
    if (offset < ringAngle)
        angle = towardCenter + ringAngle;
    else if (offset > 2.0f * static_cast<float>(M_PI) - ringAngle)
        angle = towardCenter - ringAngle;

    return Position(
        stack.GetPositionX() + std::cos(angle) * FIRE_BLOOM_STANDOFF,
        stack.GetPositionY() + std::sin(angle) * FIRE_BLOOM_STANDOFF, bot->GetPositionZ());
}

// The global cooldown is left out on purpose. All three immunity spells are on it, and a bot that
// cannot use a spell solely because it is on the GCD should wait until it is off GCD instead of
// starting a move to the Fire Bloom position.
bool CanClearKiljaedenFireBloomWithImmunity(Player* bot, Unit* kiljaeden)
{
    if (PlayerbotAI::IsTank(bot))
        return false;

    uint32 const spellId = GetSelfImmunitySpell(bot);
    if (!spellId || !bot->HasSpell(spellId) || bot->HasSpellCooldown(spellId))
        return false;

    if (bot->getClass() != CLASS_ROGUE &&
        (!kiljaeden || kiljaeden->GetHealthPct() >= KILJAEDEN_PHASE4_HEALTH_PCT))
    {
        return false;
    }

    // Forbearance blocks Divine Shield, and Hypothermia Ice Block.
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
    return spellInfo &&
        !(spellInfo->ExcludeCasterAuraSpell && bot->HasAura(spellInfo->ExcludeCasterAuraSpell));
}

bool HasKiljaedenFireBloomNearSunwell(Player* bot)
{
    return bot->GetExactDist2d(SUNWELL_CENTER_POSITION) <= KILJAEDEN_ROOM_RADIUS &&
        bot->HasAura(Id(SwpSpells::SPELL_FIRE_BLOOM));
}

// The orbs never despawn, so the instance script's records stay valid for the instance.
std::vector<GameObject*> GetKiljaedenDragonOrbs(Player* bot)
{
    std::vector<GameObject*> orbs;
    InstanceScript* instance = bot->GetInstanceScript();
    if (!instance)
        return orbs;

    for (uint32 const data : KILJAEDEN_DRAGON_ORB_DATA)
    {
        if (GameObject* orb = instance->GetGameObject(data))
            orbs.push_back(orb);
    }

    return orbs;
}

// XorWoW: chosen on the first call of the encounter, and again only if the bot dies or leaves.
Player* GetKiljaedenDragonOrbUser(Player* bot)
{
    Group* group = bot->GetGroup();
    if (!group)
        return nullptr;

    KiljaedenEncounterState& state = KiljaedenState(bot->GetInstanceId());
    if (!state.dragonOrbUser.IsEmpty())
    {
        Player* orbUser = ObjectAccessor::GetPlayer(*bot, state.dragonOrbUser);
        if (IsDragonOrbUserCandidate(bot, orbUser))
            return orbUser;
    }

    Player* best = nullptr;
    uint8 bestRank = std::numeric_limits<uint8>::max();
    bool isBestAssistant = false;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!IsDragonOrbUserCandidate(bot, member))
            continue;

        bool const isAssistant = group->IsAssistant(member->GetGUID());
        uint8 const rank = GetDragonOrbUserRank(member, isAssistant);
        if (rank < bestRank)
        {
            best = member;
            bestRank = rank;
            isBestAssistant = isAssistant;
        }
    }

    state.dragonOrbUser = best ? best->GetGUID() : ObjectGuid::Empty;
    state.isDragonOrbUserAssistant = isBestAssistant;
    return best;
}

bool ShouldAnnounceKiljaedenDragonOrbUser(Player* bot)
{
    Player* orbUser = GetKiljaedenDragonOrbUser(bot);
    return orbUser && IsMechanicTrackerBot(bot, SWP_MAP_ID) &&
        KiljaedenState(bot->GetInstanceId()).announcedDragonOrbUser != orbUser->GetGUID();
}

bool AnnounceKiljaedenDragonOrbUser(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Player* orbUser = GetKiljaedenDragonOrbUser(bot);
    if (!orbUser)
        return false;

    KiljaedenEncounterState& state = KiljaedenState(bot->GetInstanceId());
    state.announcedDragonOrbUser = orbUser->GetGUID();

    std::map<std::string, std::string> const placeholders = { { "%bot", orbUser->GetName() } };
    if (state.isDragonOrbUserAssistant)
    {
        return botAI->SayToRaid(PlayerbotTextMgr::instance().GetBotTextOrDefault(
            "kiljaeden_dragon_orb_assistant",
            "%bot controls the blue dragons. Stack on the main tank for the Shield of the Blue.",
            placeholders));
    }

    return botAI->SayToRaid(PlayerbotTextMgr::instance().GetBotTextOrDefault(
        "kiljaeden_dragon_orb_fallback",
        "%bot controls the blue dragons, unless a player clicks the orb first. Stack on the main "
        "tank for the Shield of the Blue. Make a bot assistant to choose which one does it.",
        placeholders));
}

// One dragon at a time: a second one would take another player out of the fight.
bool ShouldUseKiljaedenDragonOrb(Player* bot, Unit* kiljaeden)
{
    if (GetKiljaedenDragonOrbUser(bot) != bot || !kiljaeden ||
        kiljaeden->GetHealthPct() > KILJAEDEN_PHASE3_HEALTH_PCT)
    {
        return false;
    }

    KiljaedenEncounterState& state = KiljaedenState(bot->GetInstanceId());
    if (!std::ranges::any_of(GetKiljaedenDragonOrbs(bot), IsDragonOrbReady))
    {
        state.dragonOrbReadyMs.reset();
        return false;
    }

    EmplaceIfUnset(state.dragonOrbReadyMs, getMSTime());
    for (GroupReference* ref = bot->GetGroup()->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && member->IsAlive() && bot->IsInMap(member) && HasKiljaedenDragonAura(member))
            return false;
    }

    return state.isDragonOrbUserAssistant ||
        IsKiljaedenCastingDarknessOfAThousandSouls(kiljaeden) ||
        getMSTimeDiff(*state.dragonOrbReadyMs, getMSTime()) >= KILJAEDEN_ORB_PLAYER_GRACE_MS;
}

bool HasUsedKiljaedenDragonOrb(Player* bot)
{
    KiljaedenEncounterState const* state = FindKiljaedenState(bot->GetInstanceId());
    return state && state->dragonOrbUsers.contains(bot->GetGUID());
}

bool HasKiljaedenDragonAura(Player* bot)
{
    return bot->HasAura(Id(SwpSpells::SPELL_VENGEANCE_OF_THE_BLUE_FLIGHT));
}

Unit* GetKiljaedenControlledDragon(Player* bot)
{
    Unit* dragon = bot->GetCharm();
    if (!dragon || !dragon->IsAlive() ||
        dragon->GetEntry() != Id(SwpNpcs::NPC_POWER_OF_THE_BLUE_FLIGHT))
    {
        return nullptr;
    }

    return dragon;
}

bool CastKiljaedenDragonSpell(Unit* dragon, uint32 spellId)
{
    if (!dragon || dragon->HasSpellCooldown(spellId))
        return false;

    dragon->CastSpell(dragon, spellId, true);
    dragon->AddSpellCooldown(spellId, 0, GetManualCastCooldown(spellId));

    // The core does not record a global cooldown for a triggered cast, so hold the dragon's other
    // abilities here. Without it, Haste and Revitalize can cast on consecutive ticks.
    if (uint32 const globalCooldownMs = GetManualCastGlobalCooldown(spellId))
    {
        for (uint32 otherSpellId : KILJAEDEN_DRAGON_SPELLS)
        {
            if (otherSpellId != spellId && !dragon->HasSpellCooldown(otherSpellId))
                dragon->AddSpellCooldown(otherSpellId, 0, globalCooldownMs);
        }
    }

    return true;
}

Player* FindBestKiljaedenDragonClusterTarget(Player* bot, Unit* dragon, uint32 spellId)
{
    if (!dragon)
        return nullptr;

    Group* group = bot->GetGroup();
    if (!group)
        return nullptr;

    Player* bestTarget = nullptr;
    uint32 bestClusterSize = 0;
    uint32 bestTotalClusterSize = 0;
    float bestDistanceToDragon = 0.0f;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* candidate = ref->GetSource();
        if (!IsDragonGroupTarget(bot, candidate) || HasAuraFromDragon(candidate, spellId))
            continue;

        uint32 clusterSize = 0;
        uint32 totalClusterSize = 0;
        for (GroupReference* otherRef = group->GetFirstMember();
             otherRef; otherRef = otherRef->next())
        {
            Player* other = otherRef->GetSource();
            if (!IsDragonGroupTarget(bot, other) ||
                candidate->GetExactDist2d(other) > KILJAEDEN_DRAGON_CLUSTER_RADIUS)
            {
                continue;
            }

            ++totalClusterSize;
            if (!HasAuraFromDragon(other, spellId))
                ++clusterSize;
        }

        if (clusterSize < KILJAEDEN_DRAGON_MIN_CLUSTER_SIZE)
            continue;

        float const distanceToDragon = dragon->GetExactDist2d(candidate);

        auto const isBetter = [&]() -> bool
        {
            if (!bestTarget)
                return true;

            if (clusterSize != bestClusterSize)
                return clusterSize > bestClusterSize;

            if (totalClusterSize != bestTotalClusterSize)
                return totalClusterSize > bestTotalClusterSize;

            if (distanceToDragon != bestDistanceToDragon)
                return distanceToDragon < bestDistanceToDragon;

            return candidate->GetGUID() < bestTarget->GetGUID();
        };

        if (isBetter())
        {
            bestTarget = candidate;
            bestClusterSize = clusterSize;
            bestTotalClusterSize = totalClusterSize;
            bestDistanceToDragon = distanceToDragon;
        }
    }

    return bestTarget;
}

Player* FindClosestKiljaedenDragonTarget(Player* bot, Unit* dragon, uint32 spellId)
{
    if (!dragon)
        return nullptr;

    Group* group = bot->GetGroup();
    if (!group)
        return nullptr;

    Player* closestTarget = nullptr;
    float closestDistance = std::numeric_limits<float>::max();

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!IsDragonGroupTarget(bot, member) || HasAuraFromDragon(member, spellId))
            continue;

        float const distance = dragon->GetExactDist2d(member);
        if (distance < closestDistance)
        {
            closestTarget = member;
            closestDistance = distance;
        }
    }

    return closestTarget;
}

// A genuine root (Unit::SetRooted) always comes with one of these unit states, so a root flag
// without them is stale and needs manual clearing.
bool HasStaleRootFlag(Player* bot)
{
    return bot->IsRooted() &&
        !bot->HasUnitState(UNIT_STATE_ROOT | UNIT_STATE_STUNNED | UNIT_STATE_LOGOUT_TIMER);
}

bool ReleaseStaleRootFlag(Player* bot)
{
    if (!HasStaleRootFlag(bot))
        return false;

    bot->m_movementInfo.RemoveMovementFlag(MOVEMENTFLAG_ROOT);
    bot->SendMovementFlagUpdate();
    return true;
}

// Shared encounter state

KiljaedenEncounterState& KiljaedenState(uint32 instanceId)
{
    std::optional<KiljaedenEncounterState>& state = SwpState(instanceId).kiljaeden;
    if (!state)
        state.emplace();

    return *state;
}

KiljaedenEncounterState* FindKiljaedenState(uint32 instanceId)
{
    SwpInstanceState* state = FindSwpState(instanceId);
    return state && state->kiljaeden ? &*state->kiljaeden : nullptr;
}

}
