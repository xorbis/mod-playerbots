/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_SWPTRIGGERS_H
#define PLAYERBOTS_SWPTRIGGERS_H

#include "Trigger.h"

class KalecgosSpectralRiftOpenTrigger : public Trigger
{
public:
    KalecgosSpectralRiftOpenTrigger(PlayerbotAI* botAI) : Trigger(botAI, "kalecgos spectral rift open") {}
    bool IsActive() override;
};

class KalecgosInSpectralRealmTrigger : public Trigger
{
public:
    KalecgosInSpectralRealmTrigger(PlayerbotAI* botAI) : Trigger(botAI, "kalecgos in spectral realm") {}
    bool IsActive() override;
};

#endif
