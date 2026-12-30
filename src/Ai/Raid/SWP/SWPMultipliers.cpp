/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SWPMultipliers.h"
#include "Creature.h"
#include "GenericSpellActions.h"
#include "Playerbots.h"
#include "SWPHelpers.h"

using namespace SWPHelpers;

float KalecgosHoldDpsMultiplier::GetValue(Action* action)
{
    KalecgosEncounter encounter;
    if (!GetKalecgosEncounter(bot, encounter) || !ShouldHoldDpsOnKalecgos(encounter))
        return 1.0f;

    if (PlayerbotAI::IsTank(bot) || !dynamic_cast<CastSpellAction*>(action) ||
        dynamic_cast<CastHealingSpellAction*>(action))
    {
        return 1.0f;
    }

    return action->GetTarget() == encounter.kalecgos ? 0.0f : 1.0f;
}
