/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_BTFLAMEPLANNER_H
#define PLAYERBOTS_BTFLAMEPLANNER_H

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <vector>

// XorWoW: where the two Flames of Azzinoth are tanked (Illidan, phase 2). Plain geometry without game types.
//
// The raid stands on the grates in the middle, one flame is tanked east of it (low y), the other west.
// Flame Blast is a 90 degree cone, 15 yd long, and leaves a Blaze (8 yd, 60 s) under the tank. Both tanks
// stand north (+x) of their flame, so both flames face north, along the raid: a flame that is 11 yd or more
// to the side of a player cannot reach that player with the cone.
namespace BlackTempleFlamePlanner
{
struct Point
{
    float x = 0.0f;
    float y = 0.0f;
};

inline float Distance(Point const& a, Point const& b)
{
    return std::hypot(a.x - b.x, a.y - b.y);
}

// What is still to be burnt by the Eye Blast: from its current position to the end of its path
struct Beam
{
    Point start;
    Point end;
    bool active = false;
};

inline float DistanceToSegment(Point const& p, Point const& a, Point const& b)
{
    const float dx = b.x - a.x;
    const float dy = b.y - a.y;
    const float lengthSq = dx * dx + dy * dy;
    if (lengthSq < 0.01f)
        return Distance(p, a);

    const float t = std::clamp(((p.x - a.x) * dx + (p.y - a.y) * dy) / lengthSq, 0.0f, 1.0f);
    return Distance(p, { a.x + t * dx, a.y + t * dy });
}

constexpr float FIRE_RADIUS = 8.0f;             // Blaze and Demon Fire
constexpr float FIRE_CLEARANCE = 9.0f;          // closest a bot stands to the middle of a fire
constexpr float STAND_DISTANCE = 8.0f;          // from the middle of the flame to its tank
constexpr float CHASE_DISTANCE = 10.0f;         // a flame that follows its tank stops about here
constexpr float FLAME_MELEE_RANGE = 10.8f;      // a flame closer than this to its tank does not move
constexpr float FACING_TOLERANCE = 0.35f;       // 20 degrees off north
constexpr float FLAME_SIDE_OFFSET = 18.0f;      // flame to the middle of the room, east or west
constexpr float RAID_CLEARANCE = 11.0f;         // tank (so the Blaze) to a grate
constexpr float BLADE_RANGE = 24.0f;            // farther than 25 yd from both blades draws a Charge
constexpr float BLADE_RANGE_FALLBACK = 36.0f;   // a Charge at the tank is better than a tank on fire
constexpr Point ROOM_CENTER = { 676.0f, 305.2f };
constexpr std::array<Point, 2> BLADES = {{ { 678.06f, 285.22f }, { 676.23f, 325.23f } }};
constexpr std::array<Point, 3> GRATES = {{ { 682.1f, 306.0f }, { 673.5f, 298.5f }, { 672.4f, 312.5f } }};

inline bool IsBurning(Point const& p, std::vector<Point> const& fires, Beam const& beam,
                      float clearance = FIRE_CLEARANCE)
{
    for (Point const& fire : fires)
        if (Distance(p, fire) < clearance)
            return true;

    return beam.active && DistanceToSegment(p, beam.start, beam.end) < clearance;
}

inline bool IsGoodTankSpot(Point const& p, std::vector<Point> const& fires, Beam const& beam, float margin,
                           float bladeRange = BLADE_RANGE_FALLBACK)
{
    if (IsBurning(p, fires, beam, FIRE_CLEARANCE + margin))
        return false;

    for (Point const& grate : GRATES)
        if (Distance(p, grate) < RAID_CLEARANCE)
            return false;

    return std::min(Distance(p, BLADES[0]), Distance(p, BLADES[1])) < bladeRange;
}

// The spot north of the flame
inline Point StandNorthOf(Point const& flame)
{
    return { flame.x + STAND_DISTANCE, flame.y };
}

inline bool FacesNorth(Point const& flame, Point const& tank)
{
    return std::fabs(std::atan2(tank.y - flame.y, tank.x - flame.x)) < FACING_TOLERANCE;
}

inline float BurningLength(Point const& a, Point const& b, std::vector<Point> const& fires, Beam const& beam)
{
    const int steps = std::max(1, static_cast<int>(Distance(a, b)));
    int burning = 0;
    for (int i = 1; i <= steps; ++i)
    {
        const float t = static_cast<float>(i) / steps;
        if (IsBurning({ a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t }, fires, beam, FIRE_RADIUS))
            ++burning;
    }

    return static_cast<float>(burning);
}

// Finds where the tank has to walk so that the flame follows it to a place where the spot north of the
// flame is free of fire. False when there is no such place.
inline bool FindLeadPointWithin(float bladeRange, Point const& tank, Point const& flame, bool east,
                                std::vector<Point> const& fires, Beam const& beam, Point& lead)
{
    const float side = east ? -1.0f : 1.0f;
    float bestCost = std::numeric_limits<float>::max();

    for (float x = 650.0f; x <= 712.0f; x += 2.0f)
    {
        for (float offset = 11.0f; offset <= 43.0f; offset += 2.0f)
        {
            const Point p = { x, ROOM_CENTER.y + side * offset };
            const float flameDistance = Distance(p, flame);
            if (IsBurning(p, fires, beam))
                continue;

            Point flameEnd = flame;
            if (flameDistance > FLAME_MELEE_RANGE)
            {
                const float t = (flameDistance - CHASE_DISTANCE) / flameDistance;
                flameEnd = { flame.x + (p.x - flame.x) * t, flame.y + (p.y - flame.y) * t };
            }
            if ((flameEnd.y - ROOM_CENTER.y) * side < FLAME_SIDE_OFFSET)
                continue;

            const Point stand = StandNorthOf(flameEnd);
            if (!IsGoodTankSpot(stand, fires, beam, 1.0f, bladeRange))
                continue;

            const float cost = Distance(tank, p) + Distance(p, stand) +
                4.0f * (BurningLength(tank, p, fires, beam) + BurningLength(p, stand, fires, beam)) +
                0.5f * Distance(stand, ROOM_CENTER);
            if (cost < bestCost)
            {
                bestCost = cost;
                lead = p;
            }
        }
    }

    return bestCost < std::numeric_limits<float>::max();
}

inline bool FindLeadPoint(Point const& tank, Point const& flame, bool east, std::vector<Point> const& fires,
                          Beam const& beam, Point& lead)
{
    return FindLeadPointWithin(BLADE_RANGE, tank, flame, east, fires, beam, lead) ||
        FindLeadPointWithin(BLADE_RANGE_FALLBACK, tank, flame, east, fires, beam, lead);
}

// The free point closest to the one wanted; the wanted one itself when nothing around it is free
inline Point FindClearPoint(Point const& wanted, std::vector<Point> const& fires, Beam const& beam,
                            float clearance = FIRE_CLEARANCE, float maxDistance = 24.0f)
{
    if (!IsBurning(wanted, fires, beam, clearance))
        return wanted;

    for (float distance = 1.0f; distance <= maxDistance; distance += 1.0f)
    {
        for (int i = 0; i < 24; ++i)
        {
            const float angle = static_cast<float>(i) * 2.0f * static_cast<float>(M_PI) / 24.0f;
            const Point p = { wanted.x + distance * std::cos(angle), wanted.y + distance * std::sin(angle) };
            if (!IsBurning(p, fires, beam, clearance))
                return p;
        }
    }

    return wanted;
}

// Flame Crash (7 yd, 2 min) in the phases on the ground. The generic "avoid aoe" steps away at 9.5 yd, so
// places closer than that would have the bots walk to and fro.
constexpr float CRASH_CLEARANCE = 10.5f;
constexpr float CRASH_BOSS_CLEARANCE = 14.0f;   // room for the melee around Illidan
constexpr float BOSS_CHASE_DISTANCE = 9.5f;

// The closest place for the main tank that is clear of the crashes and has Illidan end up clear of them too
inline bool FindBossTankSpot(Point const& tank, Point const& boss, std::vector<Point> const& fires, Point& spot)
{
    float bestCost = std::numeric_limits<float>::max();
    for (float distance = 0.0f; distance <= 40.0f; distance += 2.0f)
    {
        for (int i = 0; i < 24; ++i)
        {
            const float angle = static_cast<float>(i) * 2.0f * static_cast<float>(M_PI) / 24.0f;
            const Point p = { tank.x + distance * std::cos(angle), tank.y + distance * std::sin(angle) };
            if (p.x < 650.0f || p.x > 716.0f || p.y < 262.0f || p.y > 348.0f ||
                IsBurning(p, fires, {}, CRASH_CLEARANCE))
            {
                continue;
            }

            Point bossEnd = boss;
            const float bossDistance = Distance(p, boss);
            if (bossDistance > BOSS_CHASE_DISTANCE)
            {
                const float t = (bossDistance - BOSS_CHASE_DISTANCE) / bossDistance;
                bossEnd = { boss.x + (p.x - boss.x) * t, boss.y + (p.y - boss.y) * t };
            }
            if (IsBurning(bossEnd, fires, {}, CRASH_BOSS_CLEARANCE))
                continue;

            const float cost = distance + 2.0f * BurningLength(tank, p, fires, {});
            if (cost < bestCost)
            {
                bestCost = cost;
                spot = p;
            }
        }
    }

    return bestCost < std::numeric_limits<float>::max();
}
}

#endif
