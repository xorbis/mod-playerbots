/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_SWPMULTIPLIERS_H
#define PLAYERBOTS_SWPMULTIPLIERS_H

#include "Multiplier.h"

class KalecgosHoldDpsMultiplier : public Multiplier
{
public:
    KalecgosHoldDpsMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "kalecgos hold dps") {}
    float GetValue(Action* action) override;
};

#endif
