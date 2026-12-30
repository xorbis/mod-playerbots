/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_SWPACTIONS_H
#define PLAYERBOTS_SWPACTIONS_H

#include "AttackAction.h"
#include "MovementActions.h"

class KalecgosEnterSpectralRiftAction : public MovementAction
{
public:
    KalecgosEnterSpectralRiftAction(PlayerbotAI* botAI) : MovementAction(botAI, "kalecgos enter spectral rift") {}
    bool Execute(Event event) override;
};

class KalecgosAttackSathrovarrAction : public AttackAction
{
public:
    KalecgosAttackSathrovarrAction(PlayerbotAI* botAI) : AttackAction(botAI, "kalecgos attack sathrovarr") {}
    bool Execute(Event event) override;
};

#endif
