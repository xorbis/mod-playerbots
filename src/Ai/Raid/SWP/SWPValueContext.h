/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_SWPVALUECONTEXT_H
#define PLAYERBOTS_SWPVALUECONTEXT_H

#include "NamedObjectContext.h"
#include "SWPShared.h"
#include "Value.h"

class EredarTwinsThreatHoldsValue : public CalculatedValue<SwpHelpers::EredarTwinsThreatHolds>
{
public:
    EredarTwinsThreatHoldsValue(PlayerbotAI* botAI)
        : CalculatedValue<SwpHelpers::EredarTwinsThreatHolds>(
              botAI, "eredar twins threat holds",
              SwpHelpers::EREDAR_TWINS_THREAT_HOLDS_CACHE_INTERVAL_MS) {}

protected:
    SwpHelpers::EredarTwinsThreatHolds Calculate() override
    {
        return SwpHelpers::FindEredarTwinsThreatHolds(bot);
    }
};

class RaidSunwellValueContext : public NamedObjectContext<UntypedValue>
{
public:
    RaidSunwellValueContext()
    {
        creators["eredar twins threat holds"] = &RaidSunwellValueContext::eredar_twins_threat_holds;
    }

private:
    static UntypedValue* eredar_twins_threat_holds(PlayerbotAI* botAI)
    {
        return new EredarTwinsThreatHoldsValue(botAI);
    }
};

#endif
