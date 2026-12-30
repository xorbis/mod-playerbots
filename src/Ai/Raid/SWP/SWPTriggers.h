/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_SWPTRIGGERS_H
#define PLAYERBOTS_SWPTRIGGERS_H

#include "EncounterHelpers.h"
#include "SWPShared.h"
#include "Trigger.h"
#include <optional>
#include <string>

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

// Felmyst

class SunwellEncounterTrigger : public Trigger
{
public:
    SunwellEncounterTrigger(
        PlayerbotAI* botAI, std::string const& name, SwpHelpers::SwpBosses boss,
        int32 checkInterval = 1)
        : Trigger(botAI, name, checkInterval), _boss(boss) {}

    bool IsActive() final
    {
        return EncounterHelpers::IsBossInProgress(
            bot, SwpHelpers::SWP_MAP_ID, SwpHelpers::Id(_boss)) && IsActiveInEncounter();
    }

protected:
    virtual bool IsActiveInEncounter() = 0;
    Unit* GetEncounterBoss() { return SwpHelpers::GetSwpBoss(bot, _boss); }

private:
    SwpHelpers::SwpBosses const _boss;
};

class SunwellNoEncounterInProgressTrigger : public Trigger
{
public:
    SunwellNoEncounterInProgressTrigger(PlayerbotAI* botAI)
        : Trigger(botAI, "sunwell no encounter in progress", 1000) {}
    bool IsActive() override;
};

class FelmystHunterShouldMisdirectTrigger : public SunwellEncounterTrigger
{
public:
    FelmystHunterShouldMisdirectTrigger(PlayerbotAI* botAI)
        : SunwellEncounterTrigger(
            botAI, "felmyst hunter should misdirect", SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    bool IsActiveInEncounter() override;
};

class FelmystGroundPhaseShouldBeTankedTrigger : public SunwellEncounterTrigger
{
public:
    FelmystGroundPhaseShouldBeTankedTrigger(PlayerbotAI* botAI)
        : SunwellEncounterTrigger(
            botAI, "felmyst ground phase should be tanked", SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    bool IsActiveInEncounter() override;
};

class FelmystRangedShouldPositionToDispelAndFleeTrigger : public SunwellEncounterTrigger
{
public:
    FelmystRangedShouldPositionToDispelAndFleeTrigger(PlayerbotAI* botAI)
        : SunwellEncounterTrigger(
            botAI, "felmyst ranged should position to dispel and flee",
            SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    bool IsActiveInEncounter() override;
};

class FelmystMeleeShouldStayTogetherTrigger : public SunwellEncounterTrigger
{
public:
    FelmystMeleeShouldStayTogetherTrigger(PlayerbotAI* botAI)
        : SunwellEncounterTrigger(
            botAI, "felmyst melee should stay together", SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    bool IsActiveInEncounter() override;
};

class FelmystEncapsulateOnMageOrPaladinTrigger : public SunwellEncounterTrigger
{
public:
    FelmystEncapsulateOnMageOrPaladinTrigger(PlayerbotAI* botAI)
        : SunwellEncounterTrigger(
            botAI, "felmyst encapsulate on mage or paladin", SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    bool IsActiveInEncounter() override;
};

class FelmystEncapsulateTargetingRogueTrigger : public SunwellEncounterTrigger
{
public:
    FelmystEncapsulateTargetingRogueTrigger(PlayerbotAI* botAI)
        : SunwellEncounterTrigger(
            botAI, "felmyst encapsulate targeting rogue", SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    bool IsActiveInEncounter() override;
};

class FelmystNearEncapsulatedPlayerTrigger : public SunwellEncounterTrigger
{
public:
    FelmystNearEncapsulatedPlayerTrigger(PlayerbotAI* botAI)
        : SunwellEncounterTrigger(
            botAI, "felmyst near encapsulated player", SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    bool IsActiveInEncounter() override;
};

class FelmystPlayerHasGasNovaTrigger : public SunwellEncounterTrigger
{
public:
    FelmystPlayerHasGasNovaTrigger(PlayerbotAI* botAI)
        : SunwellEncounterTrigger(
            botAI, "felmyst player has gas nova", SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    bool IsActiveInEncounter() override;
};

class FelmystTakeoffIsNearTrigger : public SunwellEncounterTrigger
{
public:
    FelmystTakeoffIsNearTrigger(PlayerbotAI* botAI)
        : SunwellEncounterTrigger(
            botAI, "felmyst takeoff is near", SwpHelpers::SwpBosses::DATA_FELMYST) {}
    bool HasEarlyMoveStarted() const;
    bool ResetEarlyMove()
    {
        return EncounterHelpers::ResetIfSet(_earlyMoveTouchdownMs);
    }

protected:
    bool IsActiveInEncounter() override;

private:
    std::optional<uint32> _earlyMoveTouchdownMs;
};

class FelmystAirPhaseHasStartedTrigger : public SunwellEncounterTrigger
{
public:
    FelmystAirPhaseHasStartedTrigger(PlayerbotAI* botAI)
        : SunwellEncounterTrigger(
            botAI, "felmyst air phase has started", SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    bool IsActiveInEncounter() override;
};

class FelmystShouldAvoidDemonicVaporTrailsTrigger : public SunwellEncounterTrigger
{
public:
    FelmystShouldAvoidDemonicVaporTrailsTrigger(PlayerbotAI* botAI)
        : SunwellEncounterTrigger(
            botAI, "felmyst should avoid demonic vapor trails",
            SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    bool IsActiveInEncounter() override;
};

class FelmystTargetedByDemonicVaporTrigger : public SunwellEncounterTrigger
{
public:
    FelmystTargetedByDemonicVaporTrigger(PlayerbotAI* botAI)
        : SunwellEncounterTrigger(
            botAI, "felmyst targeted by demonic vapor", SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    bool IsActiveInEncounter() override;
};

class FelmystFogOfCorruptionIsActiveTrigger : public SunwellEncounterTrigger
{
public:
    FelmystFogOfCorruptionIsActiveTrigger(PlayerbotAI* botAI)
        : SunwellEncounterTrigger(
            botAI, "felmyst fog of corruption is active", SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    bool IsActiveInEncounter() override;
};

class FelmystMeleeCannotReachFlyingBossTrigger : public SunwellEncounterTrigger
{
public:
    FelmystMeleeCannotReachFlyingBossTrigger(PlayerbotAI* botAI)
        : SunwellEncounterTrigger(
            botAI, "felmyst melee cannot reach flying boss", SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    bool IsActiveInEncounter() override;
};

class FelmystPlayerIsCharmedByFogTrigger : public SunwellEncounterTrigger
{
public:
    FelmystPlayerIsCharmedByFogTrigger(PlayerbotAI* botAI)
        : SunwellEncounterTrigger(
            botAI, "felmyst player is charmed by fog", SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    bool IsActiveInEncounter() override;
};

class FelmystShouldHoldDpsWhileLandingTrigger : public SunwellEncounterTrigger
{
public:
    FelmystShouldHoldDpsWhileLandingTrigger(PlayerbotAI* botAI)
        : SunwellEncounterTrigger(
            botAI, "felmyst should hold dps while landing", SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    bool IsActiveInEncounter() override;
};

class FelmystLandingDpsHoldIsActiveTrigger : public SunwellEncounterTrigger
{
public:
    FelmystLandingDpsHoldIsActiveTrigger(PlayerbotAI* botAI)
        : SunwellEncounterTrigger(
            botAI, "felmyst landing dps hold is active", SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    bool IsActiveInEncounter() override;
};

class FelmystShouldManagePetAggressionTrigger : public SunwellEncounterTrigger
{
public:
    FelmystShouldManagePetAggressionTrigger(PlayerbotAI* botAI)
        : SunwellEncounterTrigger(
            botAI, "felmyst should manage pet aggression", SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    bool IsActiveInEncounter() override;
};

bool HasFelmystEarlyMoveStarted(PlayerbotAI* botAI);

class FelmystImmunityToCancelTrigger : public SunwellEncounterTrigger
{
public:
    FelmystImmunityToCancelTrigger(PlayerbotAI* botAI)
        : SunwellEncounterTrigger(botAI, "felmyst immunity to cancel", SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    bool IsActiveInEncounter() override;
};

class FelmystTankIsCorrodedTrigger : public SunwellEncounterTrigger
{
public:
    FelmystTankIsCorrodedTrigger(PlayerbotAI* botAI)
        : SunwellEncounterTrigger(botAI, "felmyst tank is corroded", SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    bool IsActiveInEncounter() override;
};

class FelmystIsAboutToLandTrigger : public SunwellEncounterTrigger
{
public:
    FelmystIsAboutToLandTrigger(PlayerbotAI* botAI)
        : SunwellEncounterTrigger(botAI, "felmyst is about to land", SwpHelpers::SwpBosses::DATA_FELMYST) {}

protected:
    bool IsActiveInEncounter() override;
};

#endif
