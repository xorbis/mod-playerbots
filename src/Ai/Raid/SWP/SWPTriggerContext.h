/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_SWPTRIGGERCONTEXT_H
#define PLAYERBOTS_SWPTRIGGERCONTEXT_H

#include "NamedObjectContext.h"
#include "SWPTriggers.h"

class RaidSunwellTriggerContext : public NamedObjectContext<Trigger>
{
public:
    RaidSunwellTriggerContext()
    {
        creators["kalecgos spectral rift open"] = &RaidSunwellTriggerContext::kalecgos_spectral_rift_open;
        creators["kalecgos in spectral realm"] = &RaidSunwellTriggerContext::kalecgos_in_spectral_realm;
    }

private:
    static Trigger* kalecgos_spectral_rift_open(PlayerbotAI* botAI)
    {
        return new KalecgosSpectralRiftOpenTrigger(botAI);
    }
    static Trigger* kalecgos_in_spectral_realm(PlayerbotAI* botAI)
    {
        return new KalecgosInSpectralRealmTrigger(botAI);
    }
};

#endif
