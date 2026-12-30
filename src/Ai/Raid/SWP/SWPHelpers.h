/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_SWPHELPERS_H
#define PLAYERBOTS_SWPHELPERS_H

#include "Common.h"

class Creature;
class GameObject;
class Player;

// XorWoW: Sunwell Plateau. Kalecgos is fought in two realms at once: the dragon upstairs, and Sathrovarr in the
// spectral realm, reached for 60s at a time by clicking the rift each Spectral Blast leaves behind for 15s.
namespace SWPHelpers
{

enum SunwellIds : uint32
{
    // Object ids of the core's instance_sunwell_plateau
    BOSS_ID_KALECGOS     = 0,
    BOSS_ID_SATHROVARR   = 10,

    GO_SPECTRAL_RIFT     = 187055,

    SPELL_BANISH         = 44836,   // either boss at 1% health, waiting for the other one
    SPELL_SPECTRAL_REALM = 46021
};

struct KalecgosEncounter
{
    Creature* kalecgos = nullptr;
    Creature* sathrovarr = nullptr;
};

// False unless the fight is on and both bosses are there
bool GetKalecgosEncounter(Player* bot, KalecgosEncounter& encounter);
bool IsInSpectralRealm(Player* player);
GameObject* FindSpectralRift(Player* bot);
// Whether it is this bot's turn to take the rift, going by its role and by who is in the spectral realm already
bool ShouldEnterSpectralRealm(Player* bot, KalecgosEncounter const& encounter);
// Whether the raid is about to banish the dragon, which ends the rifts, while Sathrovarr still has health to lose
bool ShouldHoldDpsOnKalecgos(KalecgosEncounter const& encounter);

}

#endif
