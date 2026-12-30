/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_SWPSHARED_H
#define PLAYERBOTS_SWPSHARED_H

#include "Common.h"
#include "EncounterHelpers.h"
#include "Position.h"
#include "SWPDefines.h"
#include "SWPEncounter_Felmyst.h"
#include "SWPEncounter_KJ.h"
#include "SWPEncounter_Muru.h"
#include "SWPEncounter_Twins.h"
#include <optional>

class Player;
class Unit;

// XorWoW: upstream's Sunwell strategy (#3111) from Felmyst on, with the shared pieces it needs. Kalecgos is
// our own (SWPHelpers), Brutallus has no tactics here.
namespace SwpHelpers
{

inline constexpr float PATH_STEP_DISTANCE = 3.5f;
inline constexpr float PATH_BACKWARD_STEP_DISTANCE = 2.25f;
inline constexpr float SWP_ARRIVAL_DISTANCE = 2.0f;
// If a non-tank bot is below this health, assume that an immunity move is being used to survive an
// imminent danger and thus do not cancel it.
inline constexpr float KEEP_SELF_IMMUNITY_HEALTH_PCT = 50.0f;

// The location of a large, infamous crate, half-buried in the ground, centrally located in the Dead
// Scar and near Brutallus's starting position. It can interfere with Brutallus positioning and
// Felmyst vapor and fog avoidance, and it is the bane of this strategy and retail players alike.
inline Position const DEAD_SCAR_CRATE_POSITION = { 1482.8f, 591.4f, 23.4f };
// Midway between Felmyst's landing positions.
inline Position const DEAD_SCAR_CENTER = { 1473.350f, 611.052f, 21.637f };

Unit* GetSwpBoss(Player* bot, SwpBosses boss);
uint32 GetCancelableSelfImmunity(Player* bot);
uint32 GetManualCastCooldown(uint32 spellId);
bool GetTankPathStep(
    Player* bot, Position const& position, float arrivalDist, Unit* tankedUnit, float& stepX,
    float& stepY, bool& backwards);
Position ClosestPointOnSegment(
    Position const& position, Position const& start, Position const& end);

struct SwpInstanceState
{
    std::optional<FelmystEncounterState> felmyst;
    EncounterHelpers::InstanceObjectList felmystDemonicVapors;
    std::optional<EredarTwinsEncounterState> eredarTwins;
    EncounterHelpers::InstanceObjectList eredarTwinsBlazes;
    std::optional<MuruEncounterState> muru;
    EncounterHelpers::InstanceObjectList muruUnits;
    std::optional<KiljaedenEncounterState> kiljaeden;
    EncounterHelpers::InstanceObjectList kiljaedenAdds;
};

SwpInstanceState& SwpState(uint32 instanceId);
SwpInstanceState* FindSwpState(uint32 instanceId);
bool SwpResetInstance(uint32 instanceId);

}

#endif
