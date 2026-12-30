/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SWPActions.h"
#include "Creature.h"
#include "GameObject.h"
#include "Playerbots.h"
#include "SWPHelpers.h"

using namespace SWPHelpers;

bool KalecgosEnterSpectralRiftAction::Execute(Event /*event*/)
{
    GameObject* rift = FindSpectralRift(bot);
    if (!rift)
        return false;

    // Still on the way when no new move is issued: nothing else may turn the bot around
    if (!rift->IsWithinDistInMap(bot))
        return MoveTo(rift, 1.0f, MovementPriority::MOVEMENT_COMBAT) || bot->isMoving();

    // The rift takes one player per second: wait next to it for a turn
    if (rift->HasGameObjectFlag(GO_FLAG_IN_USE))
        return true;

    bot->InterruptNonMeleeSpells(false);

    WorldPacket packet(CMSG_GAMEOBJ_USE);
    packet << rift->GetGUID();
    bot->GetSession()->HandleGameObjectUseOpcode(packet);

    return true;
}

bool KalecgosAttackSathrovarrAction::Execute(Event /*event*/)
{
    KalecgosEncounter encounter;
    return GetKalecgosEncounter(bot, encounter) && Attack(encounter.sathrovarr);
}
