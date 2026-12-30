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
        creators["sunwell no encounter in progress"] =
            &RaidSunwellTriggerContext::sunwell_no_encounter_in_progress;
        creators["felmyst hunter should misdirect"] =
            &RaidSunwellTriggerContext::felmyst_hunter_should_misdirect;
        creators["felmyst ground phase should be tanked"] =
            &RaidSunwellTriggerContext::felmyst_ground_phase_should_be_tanked;
        creators["felmyst ranged should position to dispel and flee"] =
            &RaidSunwellTriggerContext::felmyst_ranged_should_position_to_dispel_and_flee;
        creators["felmyst melee should stay together"] =
            &RaidSunwellTriggerContext::felmyst_melee_should_stay_together;
        creators["felmyst encapsulate on mage or paladin"] =
            &RaidSunwellTriggerContext::felmyst_encapsulate_on_mage_or_paladin;
        creators["felmyst encapsulate targeting rogue"] =
            &RaidSunwellTriggerContext::felmyst_encapsulate_targeting_rogue;
        creators["felmyst near encapsulated player"] =
            &RaidSunwellTriggerContext::felmyst_near_encapsulated_player;
        creators["felmyst player has gas nova"] =
            &RaidSunwellTriggerContext::felmyst_player_has_gas_nova;
        creators["felmyst takeoff is near"] =
            &RaidSunwellTriggerContext::felmyst_takeoff_is_near;
        creators["felmyst air phase has started"] =
            &RaidSunwellTriggerContext::felmyst_air_phase_has_started;
        creators["felmyst should avoid demonic vapor trails"] =
            &RaidSunwellTriggerContext::felmyst_should_avoid_demonic_vapor_trails;
        creators["felmyst targeted by demonic vapor"] =
            &RaidSunwellTriggerContext::felmyst_targeted_by_demonic_vapor;
        creators["felmyst fog of corruption is active"] =
            &RaidSunwellTriggerContext::felmyst_fog_of_corruption_is_active;
        creators["felmyst melee cannot reach flying boss"] =
            &RaidSunwellTriggerContext::felmyst_melee_cannot_reach_flying_boss;
        creators["felmyst player is charmed by fog"] =
            &RaidSunwellTriggerContext::felmyst_player_is_charmed_by_fog;
        creators["felmyst should hold dps while landing"] =
            &RaidSunwellTriggerContext::felmyst_should_hold_dps_while_landing;
        creators["felmyst landing dps hold is active"] =
            &RaidSunwellTriggerContext::felmyst_landing_dps_hold_is_active;
        creators["felmyst should manage pet aggression"] =
            &RaidSunwellTriggerContext::felmyst_should_manage_pet_aggression;
        creators["felmyst immunity to cancel"] =
            &RaidSunwellTriggerContext::felmyst_immunity_to_cancel;
        creators["felmyst tank is corroded"] =
            &RaidSunwellTriggerContext::felmyst_tank_is_corroded;
        creators["felmyst is about to land"] =
            &RaidSunwellTriggerContext::felmyst_is_about_to_land;
        creators["eredar twins should leave balcony"] =
            &RaidSunwellTriggerContext::eredar_twins_should_leave_balcony;
        creators["eredar twins hunter should misdirect"] =
            &RaidSunwellTriggerContext::eredar_twins_hunter_should_misdirect;
        creators["eredar twins sacrolash should be tanked"] =
            &RaidSunwellTriggerContext::eredar_twins_sacrolash_should_be_tanked;
        creators["eredar twins alythess should be tanked"] =
            &RaidSunwellTriggerContext::eredar_twins_alythess_should_be_tanked;
        creators["eredar twins ranged should stack on balcony"] =
            &RaidSunwellTriggerContext::eredar_twins_ranged_should_stack_on_balcony;
        creators["eredar twins only alythess remains"] =
            &RaidSunwellTriggerContext::eredar_twins_only_alythess_remains;
        creators["eredar twins alythess targets non-tank"] =
            &RaidSunwellTriggerContext::eredar_twins_alythess_targets_non_tank;
        creators["eredar twins too many flame touched stacks"] =
            &RaidSunwellTriggerContext::eredar_twins_too_many_flame_touched_stacks;
        creators["eredar twins should hold dps at start"] =
            &RaidSunwellTriggerContext::eredar_twins_should_hold_dps_at_start;
        creators["eredar twins should focus attacks"] =
            &RaidSunwellTriggerContext::eredar_twins_should_focus_attacks;
        creators["eredar twins should manage pet aggression"] =
            &RaidSunwellTriggerContext::eredar_twins_should_manage_pet_aggression;
        creators["eredar twins conflagration targeting rogue"] =
            &RaidSunwellTriggerContext::eredar_twins_conflagration_targeting_rogue;
        creators["eredar twins active conflagration target"] =
            &RaidSunwellTriggerContext::eredar_twins_active_conflagration_target;
        creators["eredar twins conflagration target is stunned"] =
            &RaidSunwellTriggerContext::eredar_twins_conflagration_target_is_stunned;
        creators["eredar twins alythess has pyrogenics"] =
            &RaidSunwellTriggerContext::eredar_twins_alythess_has_pyrogenics;
        creators["eredar twins too many dark touched stacks"] =
            &RaidSunwellTriggerContext::eredar_twins_too_many_dark_touched_stacks;
        creators["eredar twins should use pvp trinket"] =
            &RaidSunwellTriggerContext::eredar_twins_should_use_pvp_trinket;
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
    static Trigger* sunwell_no_encounter_in_progress(PlayerbotAI* botAI)
    {
        return new SunwellNoEncounterInProgressTrigger(botAI);
    }
    static Trigger* felmyst_hunter_should_misdirect(PlayerbotAI* botAI)
    {
        return new FelmystHunterShouldMisdirectTrigger(botAI);
    }
    static Trigger* felmyst_ground_phase_should_be_tanked(PlayerbotAI* botAI)
    {
        return new FelmystGroundPhaseShouldBeTankedTrigger(botAI);
    }
    static Trigger* felmyst_ranged_should_position_to_dispel_and_flee(PlayerbotAI* botAI)
    {
        return new FelmystRangedShouldPositionToDispelAndFleeTrigger(botAI);
    }
    static Trigger* felmyst_melee_should_stay_together(PlayerbotAI* botAI)
    {
        return new FelmystMeleeShouldStayTogetherTrigger(botAI);
    }
    static Trigger* felmyst_encapsulate_on_mage_or_paladin(PlayerbotAI* botAI)
    {
        return new FelmystEncapsulateOnMageOrPaladinTrigger(botAI);
    }
    static Trigger* felmyst_encapsulate_targeting_rogue(PlayerbotAI* botAI)
    {
        return new FelmystEncapsulateTargetingRogueTrigger(botAI);
    }
    static Trigger* felmyst_near_encapsulated_player(PlayerbotAI* botAI)
    {
        return new FelmystNearEncapsulatedPlayerTrigger(botAI);
    }
    static Trigger* felmyst_player_has_gas_nova(PlayerbotAI* botAI)
    {
        return new FelmystPlayerHasGasNovaTrigger(botAI);
    }
    static Trigger* felmyst_takeoff_is_near(PlayerbotAI* botAI)
    {
        return new FelmystTakeoffIsNearTrigger(botAI);
    }
    static Trigger* felmyst_air_phase_has_started(PlayerbotAI* botAI)
    {
        return new FelmystAirPhaseHasStartedTrigger(botAI);
    }
    static Trigger* felmyst_should_avoid_demonic_vapor_trails(PlayerbotAI* botAI)
    {
        return new FelmystShouldAvoidDemonicVaporTrailsTrigger(botAI);
    }
    static Trigger* felmyst_targeted_by_demonic_vapor(PlayerbotAI* botAI)
    {
        return new FelmystTargetedByDemonicVaporTrigger(botAI);
    }
    static Trigger* felmyst_fog_of_corruption_is_active(PlayerbotAI* botAI)
    {
        return new FelmystFogOfCorruptionIsActiveTrigger(botAI);
    }
    static Trigger* felmyst_melee_cannot_reach_flying_boss(PlayerbotAI* botAI)
    {
        return new FelmystMeleeCannotReachFlyingBossTrigger(botAI);
    }
    static Trigger* felmyst_player_is_charmed_by_fog(PlayerbotAI* botAI)
    {
        return new FelmystPlayerIsCharmedByFogTrigger(botAI);
    }
    static Trigger* felmyst_should_hold_dps_while_landing(PlayerbotAI* botAI)
    {
        return new FelmystShouldHoldDpsWhileLandingTrigger(botAI);
    }
    static Trigger* felmyst_landing_dps_hold_is_active(PlayerbotAI* botAI)
    {
        return new FelmystLandingDpsHoldIsActiveTrigger(botAI);
    }
    static Trigger* felmyst_should_manage_pet_aggression(PlayerbotAI* botAI)
    {
        return new FelmystShouldManagePetAggressionTrigger(botAI);
    }
    static Trigger* felmyst_immunity_to_cancel(PlayerbotAI* botAI)
    {
        return new FelmystImmunityToCancelTrigger(botAI);
    }
    static Trigger* felmyst_tank_is_corroded(PlayerbotAI* botAI)
    {
        return new FelmystTankIsCorrodedTrigger(botAI);
    }
    static Trigger* felmyst_is_about_to_land(PlayerbotAI* botAI)
    {
        return new FelmystIsAboutToLandTrigger(botAI);
    }
    static Trigger* eredar_twins_should_leave_balcony(PlayerbotAI* botAI)
    {
        return new EredarTwinsShouldLeaveBalconyTrigger(botAI);
    }
    static Trigger* eredar_twins_hunter_should_misdirect(PlayerbotAI* botAI)
    {
        return new EredarTwinsHunterShouldMisdirectTrigger(botAI);
    }
    static Trigger* eredar_twins_sacrolash_should_be_tanked(PlayerbotAI* botAI)
    {
        return new EredarTwinsSacrolashShouldBeTankedTrigger(botAI);
    }
    static Trigger* eredar_twins_alythess_should_be_tanked(PlayerbotAI* botAI)
    {
        return new EredarTwinsAlythessShouldBeTankedTrigger(botAI);
    }
    static Trigger* eredar_twins_ranged_should_stack_on_balcony(PlayerbotAI* botAI)
    {
        return new EredarTwinsRangedShouldStackOnBalconyTrigger(botAI);
    }
    static Trigger* eredar_twins_only_alythess_remains(PlayerbotAI* botAI)
    {
        return new EredarTwinsOnlyAlythessRemainsTrigger(botAI);
    }
    static Trigger* eredar_twins_alythess_targets_non_tank(PlayerbotAI* botAI)
    {
        return new EredarTwinsAlythessTargetsNonTankTrigger(botAI);
    }
    static Trigger* eredar_twins_too_many_flame_touched_stacks(PlayerbotAI* botAI)
    {
        return new EredarTwinsTooManyFlameTouchedStacksTrigger(botAI);
    }
    static Trigger* eredar_twins_should_hold_dps_at_start(PlayerbotAI* botAI)
    {
        return new EredarTwinsShouldHoldDpsAtStartTrigger(botAI);
    }
    static Trigger* eredar_twins_should_focus_attacks(PlayerbotAI* botAI)
    {
        return new EredarTwinsShouldFocusAttacksTrigger(botAI);
    }
    static Trigger* eredar_twins_should_manage_pet_aggression(PlayerbotAI* botAI)
    {
        return new EredarTwinsShouldManagePetAggressionTrigger(botAI);
    }
    static Trigger* eredar_twins_conflagration_targeting_rogue(PlayerbotAI* botAI)
    {
        return new EredarTwinsConflagrationTargetingRogueTrigger(botAI);
    }
    static Trigger* eredar_twins_active_conflagration_target(PlayerbotAI* botAI)
    {
        return new EredarTwinsActiveConflagrationTargetTrigger(botAI);
    }
    static Trigger* eredar_twins_conflagration_target_is_stunned(PlayerbotAI* botAI)
    {
        return new EredarTwinsConflagrationTargetIsStunnedTrigger(botAI);
    }
    static Trigger* eredar_twins_alythess_has_pyrogenics(PlayerbotAI* botAI)
    {
        return new EredarTwinsAlythessHasPyrogenicsTrigger(botAI);
    }
    static Trigger* eredar_twins_too_many_dark_touched_stacks(PlayerbotAI* botAI)
    {
        return new EredarTwinsTooManyDarkTouchedStacksTrigger(botAI);
    }
    static Trigger* eredar_twins_should_use_pvp_trinket(PlayerbotAI* botAI)
    {
        return new EredarTwinsShouldUsePvpTrinketTrigger(botAI);
    }
};

#endif
