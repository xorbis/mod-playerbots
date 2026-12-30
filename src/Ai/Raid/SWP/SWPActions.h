/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_SWPACTIONS_H
#define PLAYERBOTS_SWPACTIONS_H

#include "Action.h"
#include "AttackAction.h"
#include "EncounterHelpers.h"
#include "GenericSpellActions.h"
#include "MovementActions.h"
#include "ObjectGuid.h"
#include "Position.h"
#include "SWPShared.h"
#include <optional>
#include <string>
#include <vector>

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

// Felmyst

class SunwellResetEncounterStatesAction : public Action
{
public:
    SunwellResetEncounterStatesAction(PlayerbotAI* botAI)
        : Action(botAI, "sunwell reset encounter states") {}
    bool Execute(Event event) override;
};

class FelmystCancelImmunityAction : public Action
{
public:
    FelmystCancelImmunityAction(PlayerbotAI* botAI) : Action(botAI, "felmyst cancel immunity") {}
    bool Execute(Event event) override;
};

class SunwellRemoveDebuffWithImmunityAction : public Action
{
public:
    SunwellRemoveDebuffWithImmunityAction(PlayerbotAI* botAI, std::string const& name)
        : Action(botAI, name) {}
    bool Execute(Event event) override;
};

class SunwellMisdirectToMainTankAction : public Action
{
public:
    SunwellMisdirectToMainTankAction(
        PlayerbotAI* botAI, std::string const& name, SwpHelpers::SwpBosses boss)
        : Action(botAI, name), _boss(boss) {}
    bool Execute(Event event) override;

private:
    SwpHelpers::SwpBosses const _boss;
};

class FelmystTanksPositionBossOnGroundAction : public AttackAction
{
public:
    FelmystTanksPositionBossOnGroundAction(PlayerbotAI* botAI)
        : AttackAction(botAI, "felmyst tanks position boss on ground") {}
    bool Execute(Event event) override;
};

class FelmystRangedStackInThreeGroupsAction : public MovementAction
{
public:
    FelmystRangedStackInThreeGroupsAction(PlayerbotAI* botAI)
        : MovementAction(botAI, "felmyst ranged stack in three groups") {}
    bool Execute(Event event) override;
};

class FelmystMeleeStackBehindBossAction : public MovementAction
{
public:
    FelmystMeleeStackBehindBossAction(PlayerbotAI* botAI)
        : MovementAction(botAI, "felmyst melee stack behind boss") {}
    bool Execute(Event event) override;
};

class FelmystRunAwayFromEncapsulatedPlayerAction : public MovementAction
{
public:
    FelmystRunAwayFromEncapsulatedPlayerAction(PlayerbotAI* botAI)
        : MovementAction(botAI, "felmyst run away from encapsulated player") {}
    bool Execute(Event event) override;
};

class FelmystMassDispelGasNovaAction : public Action
{
public:
    FelmystMassDispelGasNovaAction(PlayerbotAI* botAI)
        : Action(botAI, "felmyst mass dispel gas nova") {}
    bool Execute(Event event) override;
};

class FelmystMoveIntoMassDispelReachAction : public MovementAction
{
public:
    FelmystMoveIntoMassDispelReachAction(PlayerbotAI* botAI)
        : MovementAction(botAI, "felmyst move into mass dispel reach") {}
    bool Execute(Event event) override;
    bool isUseful() override;
};

class FelmystMoveToAirGroupPositionAction : public MovementAction
{
public:
    FelmystMoveToAirGroupPositionAction(PlayerbotAI* botAI)
        : MovementAction(botAI, "felmyst move to air group position") {}
    bool Execute(Event event) override;
};

class FelmystAvoidDemonicVaporAction : public MovementAction
{
public:
    FelmystAvoidDemonicVaporAction(PlayerbotAI* botAI)
        : MovementAction(botAI, "felmyst avoid demonic vapor") {}
    bool Execute(Event event) override;
    bool isUseful() override;
};

class FelmystKiteDemonicVaporAction : public MovementAction
{
public:
    FelmystKiteDemonicVaporAction(PlayerbotAI* botAI)
        : MovementAction(botAI, "felmyst kite demonic vapor") {}
    bool Execute(Event event) override;
    bool ResetRouteProgress()
    {
        if (_demonicVaporGuid.IsEmpty() && !_route && !_routePointIndex && !_throughPosition)
            return false;
        _demonicVaporGuid = ObjectGuid::Empty;
        _route = nullptr;
        _routePointIndex = 0;
        _throughPosition = nullptr;
        return true;
    }

private:
    void StartRoute(Unit* felmyst, ObjectGuid const& demonicVaporGuid);

    ObjectGuid _demonicVaporGuid;
    std::vector<Position> const* _route = nullptr;
    size_t _routePointIndex = 0;
    // G1, which the first vapor's target passes through if the second vapor picks it again.
    Position const* _throughPosition = nullptr;
};

class FelmystCcUnyieldingDeadAction : public Action
{
public:
    FelmystCcUnyieldingDeadAction(PlayerbotAI* botAI)
        : Action(botAI, "felmyst cc unyielding dead") {}
    bool Execute(Event event) override;
    bool isUseful() override;
};

class FelmystMoveToSafeFogLaneAction : public MovementAction
{
public:
    FelmystMoveToSafeFogLaneAction(PlayerbotAI* botAI)
        : MovementAction(botAI, "felmyst move to safe fog lane") {}
    bool Execute(Event event) override;
};

class FelmystMeleeClearTargetAction : public Action
{
public:
    FelmystMeleeClearTargetAction(PlayerbotAI* botAI)
        : Action(botAI, "felmyst melee clear target") {}
    bool Execute(Event event) override;
};

class FelmystKillCharmedPlayerAction : public AttackAction
{
public:
    FelmystKillCharmedPlayerAction(PlayerbotAI* botAI)
        : AttackAction(botAI, "felmyst kill charmed player") {}
    bool Execute(Event event) override;
};

class FelmystManageLandingDpsTimerAction : public Action
{
public:
    FelmystManageLandingDpsTimerAction(PlayerbotAI* botAI)
        : Action(botAI, "felmyst manage landing dps timer") {}
    bool Execute(Event event) override;
};

class FelmystStopAttackingForLandingAction : public Action
{
public:
    FelmystStopAttackingForLandingAction(PlayerbotAI* botAI)
        : Action(botAI, "felmyst stop attacking for landing") {}
    bool Execute(Event event) override;
};

class FelmystSelectTargetForHoldAction : public Action
{
public:
    FelmystSelectTargetForHoldAction(PlayerbotAI* botAI)
        : Action(botAI, "felmyst select target for hold") {}
    bool Execute(Event event) override;
    bool isUseful() override;
};

class FelmystSetPetStanceAction : public Action
{
public:
    FelmystSetPetStanceAction(PlayerbotAI* botAI)
        : Action(botAI, "felmyst set pet stance") {}
    bool Execute(Event event) override;
    bool ResetPetStance();

private:
    std::vector<EncounterHelpers::SavedMinionStance> _previousReactStates;
};

class FelmystProtectCorrodedTankAction : public Action
{
public:
    FelmystProtectCorrodedTankAction(PlayerbotAI* botAI)
        : Action(botAI, "felmyst protect corroded tank") {}
    bool Execute(Event event) override;
};

class FelmystDropThreatAction : public Action
{
public:
    FelmystDropThreatAction(PlayerbotAI* botAI) : Action(botAI, "felmyst drop threat") {}
    bool Execute(Event event) override;
};

// Eredar Twins

class EredarTwinsJumpFromBalconyAction : public MovementAction
{
public:
    EredarTwinsJumpFromBalconyAction(PlayerbotAI* botAI)
        : MovementAction(botAI, "eredar twins jump from balcony") {}
    bool Execute(Event event) override;
};

class EredarTwinsMisdirectToTanksAction : public Action
{
public:
    EredarTwinsMisdirectToTanksAction(PlayerbotAI* botAI)
        : Action(botAI, "eredar twins misdirect to tanks") {}
    bool Execute(Event event) override;
};

class EredarTwinsPositionSacrolashTanksAction : public AttackAction
{
public:
    EredarTwinsPositionSacrolashTanksAction(PlayerbotAI* botAI)
        : AttackAction(botAI, "eredar twins position sacrolash tanks") {}
    bool Execute(Event event) override;
};

class EredarTwinsAlythessTankMoveOutOfBlazeAction : public AttackAction
{
public:
    EredarTwinsAlythessTankMoveOutOfBlazeAction(PlayerbotAI* botAI)
        : AttackAction(botAI, "eredar twins alythess tank move out of blaze") {}
    bool Execute(Event event) override;
    bool ResetAlythessTankStep()
    {
        return EncounterHelpers::ResetIfSet(_alythessTankStep);
    }

private:
    std::optional<uint8> _alythessTankStep;
};

class EredarTwinsRangedStackAtBalconyEdgeAction : public MovementAction
{
public:
    EredarTwinsRangedStackAtBalconyEdgeAction(PlayerbotAI* botAI)
        : MovementAction(botAI, "eredar twins ranged stack at balcony edge") {}
    bool Execute(Event event) override;
    bool isUseful() override;
};

class EredarTwinsStackBehindAlythessAction : public MovementAction
{
public:
    EredarTwinsStackBehindAlythessAction(PlayerbotAI* botAI)
        : MovementAction(botAI, "eredar twins stack behind alythess") {}
    bool Execute(Event event) override;
};

class EredarTwinsStepAsideFromStackAction : public MovementAction
{
public:
    EredarTwinsStepAsideFromStackAction(PlayerbotAI* botAI)
        : MovementAction(botAI, "eredar twins step aside from stack") {}
    bool Execute(Event event) override;
};

class EredarTwinsStartDpsHoldTimerAction : public Action
{
public:
    EredarTwinsStartDpsHoldTimerAction(PlayerbotAI* botAI)
        : Action(botAI, "eredar twins start dps hold timer") {}
    bool Execute(Event event) override;
};

class EredarTwinsDpsPrioritizeSacrolashAction : public AttackAction
{
public:
    EredarTwinsDpsPrioritizeSacrolashAction(PlayerbotAI* botAI)
        : AttackAction(botAI, "eredar twins dps prioritize sacrolash") {}
    bool Execute(Event event) override;
};

class EredarTwinsSetPetStanceAction : public Action
{
public:
    EredarTwinsSetPetStanceAction(PlayerbotAI* botAI)
        : Action(botAI, "eredar twins set pet stance") {}
    bool Execute(Event event) override;
    bool ResetPetStance();

private:
    std::vector<EncounterHelpers::SavedMinionStance> _previousReactStates;
};

class EredarTwinsConflagrationTargetMoveFromGroupAction : public MovementAction
{
public:
    EredarTwinsConflagrationTargetMoveFromGroupAction(PlayerbotAI* botAI)
        : MovementAction(botAI, "eredar twins conflagration target move from group") {}
    bool Execute(Event event) override;
};

class EredarTwinsDispelConflagrationTargetAction : public Action
{
public:
    EredarTwinsDispelConflagrationTargetAction(PlayerbotAI* botAI)
        : Action(botAI, "eredar twins dispel conflagration target") {}
    bool Execute(Event event) override;
};

class EredarTwinsRemovePyrogenicsAction : public Action
{
public:
    EredarTwinsRemovePyrogenicsAction(PlayerbotAI* botAI)
        : Action(botAI, "eredar twins remove pyrogenics") {}
    bool Execute(Event event) override;
};

class EredarTwinsClearDarkTouchedAction : public MovementAction
{
public:
    EredarTwinsClearDarkTouchedAction(PlayerbotAI* botAI)
        : MovementAction(botAI, "eredar twins clear dark touched") {}
    bool Execute(Event event) override;
};

class EredarTwinsUsePvpTrinketAction : public UseTrinketAction
{
public:
    EredarTwinsUsePvpTrinketAction(PlayerbotAI* botAI)
        : UseTrinketAction(botAI) {}
    bool Execute(Event event) override;
};

#endif
