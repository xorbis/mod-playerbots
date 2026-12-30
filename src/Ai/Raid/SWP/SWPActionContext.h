/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_SWPACTIONCONTEXT_H
#define PLAYERBOTS_SWPACTIONCONTEXT_H

#include "NamedObjectContext.h"
#include "SWPActions.h"

class RaidSunwellActionContext : public NamedObjectContext<Action>
{
public:
    RaidSunwellActionContext()
    {
        creators["kalecgos enter spectral rift"] = &RaidSunwellActionContext::kalecgos_enter_spectral_rift;
        creators["kalecgos attack sathrovarr"] = &RaidSunwellActionContext::kalecgos_attack_sathrovarr;
    }

private:
    static Action* kalecgos_enter_spectral_rift(PlayerbotAI* botAI)
    {
        return new KalecgosEnterSpectralRiftAction(botAI);
    }
    static Action* kalecgos_attack_sathrovarr(PlayerbotAI* botAI)
    {
        return new KalecgosAttackSathrovarrAction(botAI);
    }
};

#endif
