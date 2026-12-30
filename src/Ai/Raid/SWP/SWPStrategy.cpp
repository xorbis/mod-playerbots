/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SWPStrategy.h"
#include "SWPMultipliers.h"

void RaidSunwellStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(new TriggerNode("kalecgos spectral rift open", {
        NextAction("kalecgos enter spectral rift", ACTION_RAID + 2) }));

    triggers.push_back(new TriggerNode("kalecgos in spectral realm", {
        NextAction("kalecgos attack sathrovarr", ACTION_RAID + 1) }));
}

void RaidSunwellStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    multipliers.push_back(new KalecgosHoldDpsMultiplier(botAI));
}
