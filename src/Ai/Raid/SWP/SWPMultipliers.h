/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_SWPMULTIPLIERS_H
#define PLAYERBOTS_SWPMULTIPLIERS_H

#include "EncounterHelpers.h"
#include "Multiplier.h"
#include "SWPShared.h"
#include <optional>
#include <string>

class KalecgosHoldDpsMultiplier : public Multiplier
{
public:
    KalecgosHoldDpsMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "kalecgos hold dps") {}
    float GetValue(Action* action) override;
};

// Felmyst

class SunwellEncounterMultiplier : public Multiplier
{
public:
    SunwellEncounterMultiplier(PlayerbotAI* botAI, std::string const& name)
        : Multiplier(botAI, name) {}
    SunwellEncounterMultiplier(
        PlayerbotAI* botAI, std::string const& name, SwpHelpers::SwpBosses boss)
        : Multiplier(botAI, name), _boss(boss) {}

    float GetValue(Action* action) final
    {
        bool const inProgress = _boss ?
            EncounterHelpers::IsBossInProgress(
                bot, SwpHelpers::SWP_MAP_ID, SwpHelpers::Id(*_boss)) :
            EncounterHelpers::IsEncounterInProgress(bot, SwpHelpers::SWP_MAP_ID);
        return inProgress ? GetValueInEncounter(action) : 1.0f;
    }

protected:
    virtual float GetValueInEncounter(Action* action) = 0;
    Unit* GetEncounterBoss()
    {
        return _boss ? SwpHelpers::GetSwpBoss(bot, *_boss) : nullptr;
    }

private:
    std::optional<SwpHelpers::SwpBosses> const _boss;
};

class FelmystDelayDpsCooldownsMultiplier : public SunwellEncounterMultiplier
{
public:
    FelmystDelayDpsCooldownsMultiplier(PlayerbotAI* botAI)
        : SunwellEncounterMultiplier(
            botAI, "felmyst delay dps cooldowns", SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    float GetValueInEncounter(Action* action) override;
};

class FelmystControlMovementMultiplier : public SunwellEncounterMultiplier
{
public:
    FelmystControlMovementMultiplier(PlayerbotAI* botAI)
        : SunwellEncounterMultiplier(
            botAI, "felmyst control movement", SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    float GetValueInEncounter(Action* action) override;
};

class FelmystWaitForLandingDpsMultiplier : public SunwellEncounterMultiplier
{
public:
    FelmystWaitForLandingDpsMultiplier(PlayerbotAI* botAI)
        : SunwellEncounterMultiplier(
            botAI, "felmyst wait for landing dps", SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    float GetValueInEncounter(Action* action) override;
};

class FelmystHoldGroundPositionsMultiplier : public SunwellEncounterMultiplier
{
public:
    FelmystHoldGroundPositionsMultiplier(PlayerbotAI* botAI)
        : SunwellEncounterMultiplier(
            botAI, "felmyst hold ground positions", SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    float GetValueInEncounter(Action* action) override;
};

class FelmystPrioritizeDemonicVaporAvoidanceMultiplier : public SunwellEncounterMultiplier
{
public:
    FelmystPrioritizeDemonicVaporAvoidanceMultiplier(PlayerbotAI* botAI)
        : SunwellEncounterMultiplier(
            botAI, "felmyst prioritize demonic vapor avoidance",
            SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    float GetValueInEncounter(Action* action) override;
};

class FelmystPrioritizeFogAvoidanceMultiplier : public SunwellEncounterMultiplier
{
public:
    FelmystPrioritizeFogAvoidanceMultiplier(PlayerbotAI* botAI)
        : SunwellEncounterMultiplier(
            botAI, "felmyst prioritize fog avoidance", SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    float GetValueInEncounter(Action* action) override;
};

class FelmystFocusAttacksOnCharmedPlayerMultiplier : public SunwellEncounterMultiplier
{
public:
    FelmystFocusAttacksOnCharmedPlayerMultiplier(PlayerbotAI* botAI)
        : SunwellEncounterMultiplier(
            botAI, "felmyst focus attacks on charmed player",
            SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    float GetValueInEncounter(Action* action) override;
};

class FelmystDisableDotsOnAddsMultiplier : public SunwellEncounterMultiplier
{
public:
    FelmystDisableDotsOnAddsMultiplier(PlayerbotAI* botAI)
        : SunwellEncounterMultiplier(
            botAI, "felmyst disable dots on adds", SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    float GetValueInEncounter(Action* action) override;
};

// Eredar Twins

class EredarTwinsDelayDpsCooldownsMultiplier : public SunwellEncounterMultiplier
{
public:
    EredarTwinsDelayDpsCooldownsMultiplier(PlayerbotAI* botAI)
        : SunwellEncounterMultiplier(
            botAI, "eredar twins delay dps cooldowns",
            SwpHelpers::SwpBosses::DATA_EREDAR_TWINS) {}

protected:
    float GetValueInEncounter(Action* action) override;
};

class EredarTwinsDisableDefaultTargetingMultiplier : public SunwellEncounterMultiplier
{
public:
    EredarTwinsDisableDefaultTargetingMultiplier(PlayerbotAI* botAI)
        : SunwellEncounterMultiplier(
            botAI, "eredar twins disable default targeting",
            SwpHelpers::SwpBosses::DATA_EREDAR_TWINS) {}

protected:
    float GetValueInEncounter(Action* action) override;
};

class EredarTwinsHoldDpsAtStartMultiplier : public SunwellEncounterMultiplier
{
public:
    EredarTwinsHoldDpsAtStartMultiplier(PlayerbotAI* botAI)
        : SunwellEncounterMultiplier(
            botAI, "eredar twins hold dps at start", SwpHelpers::SwpBosses::DATA_EREDAR_TWINS) {}

protected:
    float GetValueInEncounter(Action* action) override;
};

class EredarTwinsControlThreatMultiplier : public SunwellEncounterMultiplier
{
public:
    EredarTwinsControlThreatMultiplier(PlayerbotAI* botAI)
        : SunwellEncounterMultiplier(
            botAI, "eredar twins control threat", SwpHelpers::SwpBosses::DATA_EREDAR_TWINS) {}

protected:
    float GetValueInEncounter(Action* action) override;
};

class EredarTwinsControlMovementMultiplier : public SunwellEncounterMultiplier
{
public:
    EredarTwinsControlMovementMultiplier(PlayerbotAI* botAI)
        : SunwellEncounterMultiplier(
            botAI, "eredar twins control movement", SwpHelpers::SwpBosses::DATA_EREDAR_TWINS) {}

protected:
    float GetValueInEncounter(Action* action) override;
};

class EredarTwinsIsolateConflagrationMultiplier : public SunwellEncounterMultiplier
{
public:
    EredarTwinsIsolateConflagrationMultiplier(PlayerbotAI* botAI)
        : SunwellEncounterMultiplier(
            botAI, "eredar twins isolate conflagration",
            SwpHelpers::SwpBosses::DATA_EREDAR_TWINS) {}

protected:
    float GetValueInEncounter(Action* action) override;
};

#endif
