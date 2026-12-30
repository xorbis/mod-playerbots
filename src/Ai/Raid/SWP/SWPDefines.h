/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_SWPDEFINES_H
#define PLAYERBOTS_SWPDEFINES_H

#include "Common.h"
#include <cmath>
#include <type_traits>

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
    DATA_MURU         = 5,
    DATA_KILJAEDEN    = 6,
};

// Object data keys from sunwell_plateau.h, under which the instance script records objects
enum class SwpObjectData : uint32
{
    DATA_DRAGON_ORB_1 = 14,
    DATA_DRAGON_ORB_2 = 15,
    DATA_DRAGON_ORB_3 = 16,
    DATA_DRAGON_ORB_4 = 17,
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

    // M'uru
    SPELL_DARKNESS                = 45996,
    SPELL_DARKNESS_PRE_EFFECT     = 45999,
    SPELL_BLOOD_ELVES_PERIODIC    = 46041, // On M'uru, ticks once a minute for each humanoid wave
    SPELL_SHADOW_BOLT_VOLLEY      = 46082,
    SPELL_FEL_FIREBALL            = 46101,
    SPELL_SPELL_FURY              = 46102,
    SPELL_FLURRY                  = 46160,
    SPELL_VOID_BLAST              = 46161,
    SPELL_VOID_ZONE_VISUAL        = 46265,

    // Kil'jaeden
    SPELL_FIRE_BLOOM                    = 45641,
    SPELL_VENGEANCE_OF_THE_BLUE_FLIGHT  = 45839,
    SPELL_SHIELD_OF_THE_BLUE            = 45848,
    SPELL_DRAGON_BREATH_HASTE           = 45856,
    SPELL_DRAGON_BREATH_REVITALIZE      = 45860,
    SPELL_SHADOW_SPIKE_MISSILE          = 46589,
    SPELL_DARKNESS_OF_A_THOUSAND_SOULS  = 46605,
    SPELL_SHADOW_SPIKE                  = 46680,
    SPELL_SHADOWFURY_RANK_1             = 30283,
    SPELL_METAMORPHOSIS                 = 47241,

    // Interrupts, stuns, and disarms
    SPELL_KICK                    = 1766,
    SPELL_DISMANTLE               = 51722,
    SPELL_SHIELD_BASH             = 72,
    SPELL_DISARM                  = 676,
    SPELL_BERSERKER_STANCE        = 2458,
    SPELL_PUMMEL                  = 6552,
    SPELL_CONCUSSION_BLOW         = 12809,
    SPELL_STRANGULATE             = 47476,
    SPELL_MIND_FREEZE             = 47528,
    SPELL_SILENCING_SHOT          = 34490,
    SPELL_COUNTERSPELL            = 2139,
    SPELL_SILENCE                 = 15487,
    SPELL_WIND_SHEAR              = 57994,
    SPELL_SPELL_LOCK_RANK_1       = 19244,
    SPELL_SPELL_LOCK_RANK_2       = 19647,
    SPELL_WAR_STOMP               = 20549,

    SPELL_SPELL_REFLECTION        = 23920,
    SPELL_GROUNDING_TOTEM         = 8177,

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

    NPC_MURU                  = 25741,
    NPC_DARK_FIEND            = 25744,
    NPC_VOID_SENTINEL         = 25772,
    NPC_SHADOWSWORD_BERSERKER = 25798,
    NPC_SHADOWSWORD_FURY_MAGE = 25799,
    NPC_VOID_SPAWN            = 25824,
    NPC_ENTROPIUS             = 25840,
    NPC_SINGULARITY           = 25855,
    NPC_DARKNESS              = 25879,

    NPC_KILJAEDEN                = 25315,
    NPC_SHIELD_ORB               = 25502,
    NPC_HAND_OF_THE_DECEIVER     = 25588,
    NPC_VOLATILE_FELFIRE_FIEND   = 25598,
    NPC_POWER_OF_THE_BLUE_FLIGHT = 25653,
    NPC_SINISTER_REFLECTION      = 25708,
    NPC_ARMAGEDDON_TARGET        = 25735,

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
inline constexpr float SHOCKWAVE_CONE_ARC = static_cast<float>(M_PI) / 2.0f;

}

#endif
