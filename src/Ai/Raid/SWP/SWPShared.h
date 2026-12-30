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
#include "SWPEncounter_Felmyst.h"
#include "SWPEncounter_Twins.h"
#include <optional>
#include <type_traits>

class Player;
class Unit;

// XorWoW: the Felmyst and Eredar Twins parts of upstream's Sunwell strategy (#3111), with the shared pieces they
// need. Kalecgos is our own (SWPHelpers), the other bosses have no tactics here.
namespace SwpHelpers
{

template <typename T, std::enable_if_t<std::is_enum_v<T>, int> = 0>
constexpr uint32 Id(T value)
{
    return static_cast<uint32>(value);
}

// Boss ids from sunwell_plateau.h; from the twins on, one higher than upstream's core has them
enum class SwpBosses : uint32
{
    DATA_FELMYST      = 2,
    DATA_EREDAR_TWINS = 4,
};

enum class SwpSpells : uint32
{
    SPELL_SUMMON_DEMONIC_VAPOR    = 45391,
    SPELL_FELMYST_SPEED_BURST     = 45495,
    SPELL_ENCAPSULATE             = 45661,
    SPELL_ENCAPSULATE_PULSE       = 45665, // On the same player, deals the damage around it
    SPELL_FOG_OF_CORRUPTION_CHARM = 45717,
    SPELL_GAS_NOVA                = 45855,
    SPELL_CORROSION               = 45866,

    // Eredar Twins
    SPELL_PYROGENICS              = 45230,
    SPELL_SHADOWFURY              = 45270, // Shadow Image; the stun is magic and dispellable
    SPELL_CONFLAGRATION           = 45342,
    SPELL_DARK_TOUCHED            = 45347,
    SPELL_FLAME_TOUCHED           = 45348,
    SPELL_EMPOWER                 = 45366,
    SPELL_FLAME_SEAR              = 46771,

    SPELL_PURGE_RANK_1            = 370,
    SPELL_DISPEL_MAGIC_RANK_1     = 527,
    SPELL_CLEANSE                 = 4987,
    SPELL_TRANQUILIZING_SHOT      = 19801,
    SPELL_SPELLSTEAL              = 30449,
    SPELL_PVP_TRINKET             = 42292,

    SPELL_MASS_DISPEL             = 32375,
    SPELL_VANISH_RANK_1           = 1856, // All ranks share one category cooldown
    SPELL_FADE                    = 586,
    SPELL_SOULSHATTER             = 29858,

    // What a tank is kept alive with through Corrosion
    SPELL_PAIN_SUPPRESSION        = 33206,
    SPELL_GUARDIAN_SPIRIT         = 47788,
    SPELL_HAND_OF_SACRIFICE       = 6940,
    SPELL_SHIELD_WALL             = 871,
    SPELL_DIVINE_PROTECTION       = 498,
    SPELL_ICEBOUND_FORTITUDE      = 48792,
    SPELL_BARKSKIN                = 22812,
};

enum class SwpNpcs : uint32
{
    NPC_FELMYST              = 25038,
    NPC_DEMONIC_VAPOR        = 25265, // The beam targets this trigger NPC as it chases a player
    NPC_DEMONIC_VAPOR_TRAIL  = 25267,
    NPC_UNYIELDING_DEAD      = 25268,

    NPC_GRAND_WARLOCK_ALYTHESS = 25166,

    // Player pets
    NPC_IMP                  = 416,
    NPC_WATER_ELEMENTAL      = 510,
    NPC_WATER_ELEMENTAL_PERM = 37994,
};

enum class SwpObjects : uint32
{
    GO_BLAZE = 187366,
};

inline constexpr uint32 SWP_MAP_ID = 580;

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
};

SwpInstanceState& SwpState(uint32 instanceId);
SwpInstanceState* FindSwpState(uint32 instanceId);
bool SwpResetInstance(uint32 instanceId);

}

#endif
