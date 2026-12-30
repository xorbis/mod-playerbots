/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SWPTriggers.h"
#include "Creature.h"
#include "Playerbots.h"
#include "SWPHelpers.h"

using namespace SWPHelpers;

bool KalecgosSpectralRiftOpenTrigger::IsActive()
{
    KalecgosEncounter encounter;
    if (!GetKalecgosEncounter(bot, encounter) || IsInSpectralRealm(bot))
        return false;

    return FindSpectralRift(bot) && ShouldEnterSpectralRealm(bot, encounter);
}

bool KalecgosInSpectralRealmTrigger::IsActive()
{
    KalecgosEncounter encounter;
    if (!GetKalecgosEncounter(bot, encounter) || !IsInSpectralRealm(bot) || PlayerbotAI::IsHeal(bot))
        return false;

    return !encounter.sathrovarr->HasAura(SPELL_BANISH) &&
        AI_VALUE(Unit*, "current target") != encounter.sathrovarr;
}
