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
        creators["m'uru hunter should misdirect"] =
            &RaidSunwellTriggerContext::muru_hunter_should_misdirect;
        creators["m'uru entropius should be tanked"] =
            &RaidSunwellTriggerContext::muru_entropius_should_be_tanked;
        creators["m'uru tank is attacking held m'uru"] =
            &RaidSunwellTriggerContext::muru_tank_is_attacking_held_muru;
        creators["m'uru tank has nothing to tank while m'uru is held"] =
            &RaidSunwellTriggerContext::muru_tank_has_nothing_to_tank_while_muru_is_held;
        creators["m'uru ranged should stack or spread"] =
            &RaidSunwellTriggerContext::muru_ranged_should_stack_or_spread;
        creators["m'uru should hold dps on entropius"] =
            &RaidSunwellTriggerContext::muru_should_hold_dps_on_entropius;
        creators["m'uru should assign dps priority"] =
            &RaidSunwellTriggerContext::muru_should_assign_dps_priority;
        creators["m'uru void sentinel should be tanked"] =
            &RaidSunwellTriggerContext::muru_void_sentinel_should_be_tanked;
        creators["m'uru entrance should be guarded"] =
            &RaidSunwellTriggerContext::muru_entrance_should_be_guarded;
        creators["m'uru dark fiends spawned"] =
            &RaidSunwellTriggerContext::muru_dark_fiends_spawned;
        creators["m'uru darkness is active"] =
            &RaidSunwellTriggerContext::muru_darkness_is_active;
        creators["m'uru berserker has flurry"] =
            &RaidSunwellTriggerContext::muru_berserker_has_flurry;
        creators["m'uru berserker can be disarmed"] =
            &RaidSunwellTriggerContext::muru_berserker_can_be_disarmed;
        creators["m'uru fury mage casting fel fireball"] =
            &RaidSunwellTriggerContext::muru_fury_mage_casting_fel_fireball;
        creators["m'uru fury mage has spell fury"] =
            &RaidSunwellTriggerContext::muru_fury_mage_has_spell_fury;
        creators["m'uru void spawn available for enslave"] =
            &RaidSunwellTriggerContext::muru_void_spawn_available_for_enslave;
        creators["m'uru warlock has enslaved void spawn"] =
            &RaidSunwellTriggerContext::muru_warlock_has_enslaved_void_spawn;
        creators["m'uru void zone is near"] =
            &RaidSunwellTriggerContext::muru_void_zone_is_near;
        creators["m'uru dark fiend is near"] =
            &RaidSunwellTriggerContext::muru_dark_fiend_is_near;
        creators["m'uru the singularity is near"] =
            &RaidSunwellTriggerContext::muru_the_singularity_is_near;
        creators["m'uru should manage pet aggression"] =
            &RaidSunwellTriggerContext::muru_should_manage_pet_aggression;
        creators["m'uru pet should switch target"] =
            &RaidSunwellTriggerContext::muru_pet_should_switch_target;
        creators["m'uru tank has berserker for m'uru"] =
            &RaidSunwellTriggerContext::muru_tank_has_berserker_for_muru;
        creators["m'uru void sentinel casting void blast"] =
            &RaidSunwellTriggerContext::muru_void_sentinel_casting_void_blast;
        creators["kil'jaeden hands of the deceiver are active"] =
            &RaidSunwellTriggerContext::kiljaeden_hands_of_the_deceiver_are_active;
        creators["kil'jaeden hands should be tanked separately"] =
            &RaidSunwellTriggerContext::kiljaeden_hands_should_be_tanked_separately;
        creators["kil'jaeden hunter should misdirect"] =
            &RaidSunwellTriggerContext::kiljaeden_hunter_should_misdirect;
        creators["kil'jaeden should hold dps at start"] =
            &RaidSunwellTriggerContext::kiljaeden_should_hold_dps_at_start;
        creators["kil'jaeden dps hold is active"] =
            &RaidSunwellTriggerContext::kiljaeden_dps_hold_is_active;
        creators["kil'jaeden should be tanked"] =
            &RaidSunwellTriggerContext::kiljaeden_should_be_tanked;
        creators["kil'jaeden melee should split into two groups"] =
            &RaidSunwellTriggerContext::kiljaeden_melee_should_split_into_two_groups;
        creators["kil'jaeden ranged should keep formation"] =
            &RaidSunwellTriggerContext::kiljaeden_ranged_should_keep_formation;
        creators["kil'jaeden fire bloom on immunity class"] =
            &RaidSunwellTriggerContext::kiljaeden_fire_bloom_on_immunity_class;
        creators["kil'jaeden casting darkness of a thousand souls"] =
            &RaidSunwellTriggerContext::kiljaeden_casting_darkness_of_a_thousand_souls;
        creators["kil'jaeden dragon orb is active"] =
            &RaidSunwellTriggerContext::kiljaeden_dragon_orb_is_active;
        creators["kil'jaeden bot controls dragon"] =
            &RaidSunwellTriggerContext::kiljaeden_bot_controls_dragon;
        creators["kil'jaeden stale root after dragon"] =
            &RaidSunwellTriggerContext::kiljaeden_stale_root_after_dragon;
        creators["kil'jaeden should announce dragon orb user"] =
            &RaidSunwellTriggerContext::kiljaeden_should_announce_dragon_orb_user;
        creators["kil'jaeden hands should be separated"] =
            &RaidSunwellTriggerContext::kiljaeden_hands_should_be_separated;
        creators["kil'jaeden ranged has priority target"] =
            &RaidSunwellTriggerContext::kiljaeden_ranged_has_priority_target;
        creators["kil'jaeden immunity to cancel"] =
            &RaidSunwellTriggerContext::kiljaeden_immunity_to_cancel;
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
    static Trigger* muru_hunter_should_misdirect(PlayerbotAI* botAI)
    {
        return new MuruHunterShouldMisdirectTrigger(botAI);
    }
    static Trigger* muru_entropius_should_be_tanked(PlayerbotAI* botAI)
    {
        return new MuruEntropiusShouldBeTankedTrigger(botAI);
    }
    static Trigger* muru_tank_is_attacking_held_muru(PlayerbotAI* botAI)
    {
        return new MuruTankIsAttackingHeldMuruTrigger(botAI);
    }
    static Trigger* muru_tank_has_nothing_to_tank_while_muru_is_held(PlayerbotAI* botAI)
    {
        return new MuruTankHasNothingToTankWhileMuruIsHeldTrigger(botAI);
    }
    static Trigger* muru_ranged_should_stack_or_spread(PlayerbotAI* botAI)
    {
        return new MuruRangedShouldStackOrSpreadTrigger(botAI);
    }
    static Trigger* muru_should_hold_dps_on_entropius(PlayerbotAI* botAI)
    {
        return new MuruShouldHoldDpsOnEntropiusTrigger(botAI);
    }
    static Trigger* muru_should_assign_dps_priority(PlayerbotAI* botAI)
    {
        return new MuruShouldAssignDpsPriorityTrigger(botAI);
    }
    static Trigger* muru_void_sentinel_should_be_tanked(PlayerbotAI* botAI)
    {
        return new MuruVoidSentinelShouldBeTankedTrigger(botAI);
    }
    static Trigger* muru_entrance_should_be_guarded(PlayerbotAI* botAI)
    {
        return new MuruEntranceShouldBeGuardedTrigger(botAI);
    }
    static Trigger* muru_dark_fiends_spawned(PlayerbotAI* botAI)
    {
        return new MuruDarkFiendsSpawnedTrigger(botAI);
    }
    static Trigger* muru_darkness_is_active(PlayerbotAI* botAI)
    {
        return new MuruDarknessIsActiveTrigger(botAI);
    }
    static Trigger* muru_berserker_has_flurry(PlayerbotAI* botAI)
    {
        return new MuruBerserkerHasFlurryTrigger(botAI);
    }
    static Trigger* muru_berserker_can_be_disarmed(PlayerbotAI* botAI)
    {
        return new MuruBerserkerCanBeDisarmedTrigger(botAI);
    }
    static Trigger* muru_fury_mage_casting_fel_fireball(PlayerbotAI* botAI)
    {
        return new MuruFuryMageCastingFelFireballTrigger(botAI);
    }
    static Trigger* muru_fury_mage_has_spell_fury(PlayerbotAI* botAI)
    {
        return new MuruFuryMageHasSpellFuryTrigger(botAI);
    }
    static Trigger* muru_void_spawn_available_for_enslave(PlayerbotAI* botAI)
    {
        return new MuruVoidSpawnAvailableForEnslaveTrigger(botAI);
    }
    static Trigger* muru_warlock_has_enslaved_void_spawn(PlayerbotAI* botAI)
    {
        return new MuruWarlockHasEnslavedVoidSpawnTrigger(botAI);
    }
    static Trigger* muru_void_zone_is_near(PlayerbotAI* botAI)
    {
        return new MuruVoidZoneIsNearTrigger(botAI);
    }
    static Trigger* muru_dark_fiend_is_near(PlayerbotAI* botAI)
    {
        return new MuruDarkFiendIsNearTrigger(botAI);
    }
    static Trigger* muru_the_singularity_is_near(PlayerbotAI* botAI)
    {
        return new MuruTheSingularityIsNearTrigger(botAI);
    }
    static Trigger* muru_should_manage_pet_aggression(PlayerbotAI* botAI)
    {
        return new MuruShouldManagePetAggressionTrigger(botAI);
    }
    static Trigger* muru_pet_should_switch_target(PlayerbotAI* botAI)
    {
        return new MuruPetShouldSwitchTargetTrigger(botAI);
    }
    static Trigger* muru_tank_has_berserker_for_muru(PlayerbotAI* botAI)
    {
        return new MuruTankHasBerserkerForBossTrigger(botAI);
    }
    static Trigger* muru_void_sentinel_casting_void_blast(PlayerbotAI* botAI)
    {
        return new MuruVoidSentinelCastingVoidBlastTrigger(botAI);
    }
    static Trigger* kiljaeden_hands_of_the_deceiver_are_active(PlayerbotAI* botAI)
    {
        return new KiljaedenHandsOfTheDeceiverAreActiveTrigger(botAI);
    }
    static Trigger* kiljaeden_hands_should_be_tanked_separately(PlayerbotAI* botAI)
    {
        return new KiljaedenHandsShouldBeTankedSeparatelyTrigger(botAI);
    }
    static Trigger* kiljaeden_hunter_should_misdirect(PlayerbotAI* botAI)
    {
        return new KiljaedenHunterShouldMisdirectTrigger(botAI);
    }
    static Trigger* kiljaeden_should_hold_dps_at_start(PlayerbotAI* botAI)
    {
        return new KiljaedenShouldHoldDpsAtStartTrigger(botAI);
    }
    static Trigger* kiljaeden_dps_hold_is_active(PlayerbotAI* botAI)
    {
        return new KiljaedenDpsHoldIsActiveTrigger(botAI);
    }
    static Trigger* kiljaeden_should_be_tanked(PlayerbotAI* botAI)
    {
        return new KiljaedenShouldBeTankedTrigger(botAI);
    }
    static Trigger* kiljaeden_melee_should_split_into_two_groups(PlayerbotAI* botAI)
    {
        return new KiljaedenMeleeShouldSplitIntoTwoGroupsTrigger(botAI);
    }
    static Trigger* kiljaeden_ranged_should_keep_formation(PlayerbotAI* botAI)
    {
        return new KiljaedenRangedShouldKeepFormationTrigger(botAI);
    }
    static Trigger* kiljaeden_fire_bloom_on_immunity_class(PlayerbotAI* botAI)
    {
        return new KiljaedenFireBloomOnImmunityClassTrigger(botAI);
    }
    static Trigger* kiljaeden_casting_darkness_of_a_thousand_souls(PlayerbotAI* botAI)
    {
        return new KiljaedenCastingDarknessOfAThousandSoulsTrigger(botAI);
    }
    static Trigger* kiljaeden_dragon_orb_is_active(PlayerbotAI* botAI)
    {
        return new KiljaedenDragonOrbIsActiveTrigger(botAI);
    }
    static Trigger* kiljaeden_bot_controls_dragon(PlayerbotAI* botAI)
    {
        return new KiljaedenBotControlsDragonTrigger(botAI);
    }
    static Trigger* kiljaeden_stale_root_after_dragon(PlayerbotAI* botAI)
    {
        return new KiljaedenStaleRootAfterDragonTrigger(botAI);
    }
    static Trigger* kiljaeden_should_announce_dragon_orb_user(PlayerbotAI* botAI)
    {
        return new KiljaedenShouldAnnounceDragonOrbUserTrigger(botAI);
    }
    static Trigger* kiljaeden_hands_should_be_separated(PlayerbotAI* botAI)
    {
        return new KiljaedenHandsShouldBeSeparatedTrigger(botAI);
    }
    static Trigger* kiljaeden_ranged_has_priority_target(PlayerbotAI* botAI)
    {
        return new KiljaedenRangedHasPriorityTargetTrigger(botAI);
    }
    static Trigger* kiljaeden_immunity_to_cancel(PlayerbotAI* botAI)
    {
        return new KiljaedenImmunityToCancelTrigger(botAI);
    }
};

#endif
