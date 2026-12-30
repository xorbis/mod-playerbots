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
        creators["sunwell reset encounter states"] =
            &RaidSunwellActionContext::sunwell_reset_encounter_states;
        creators["felmyst misdirect to main tank"] =
            &RaidSunwellActionContext::felmyst_misdirect_to_main_tank;
        creators["felmyst tanks position boss on ground"] =
            &RaidSunwellActionContext::felmyst_tanks_position_boss_on_ground;
        creators["felmyst ranged stack in three groups"] =
            &RaidSunwellActionContext::felmyst_ranged_stack_in_three_groups;
        creators["felmyst melee stack behind boss"] =
            &RaidSunwellActionContext::felmyst_melee_stack_behind_boss;
        creators["felmyst remove encapsulate"] =
            &RaidSunwellActionContext::felmyst_remove_encapsulate;
        creators["felmyst run away from encapsulated player"] =
            &RaidSunwellActionContext::felmyst_run_away_from_encapsulated_player;
        creators["felmyst mass dispel gas nova"] =
            &RaidSunwellActionContext::felmyst_mass_dispel_gas_nova;
        creators["felmyst move into mass dispel reach"] =
            &RaidSunwellActionContext::felmyst_move_into_mass_dispel_reach;
        creators["felmyst move to air group position"] =
            &RaidSunwellActionContext::felmyst_move_to_air_group_position;
        creators["felmyst avoid demonic vapor"] =
            &RaidSunwellActionContext::felmyst_avoid_demonic_vapor;
        creators["felmyst kite demonic vapor"] =
            &RaidSunwellActionContext::felmyst_kite_demonic_vapor;
        creators["felmyst cc unyielding dead"] =
            &RaidSunwellActionContext::felmyst_cc_unyielding_dead;
        creators["felmyst move to safe fog lane"] =
            &RaidSunwellActionContext::felmyst_move_to_safe_fog_lane;
        creators["felmyst melee clear target"] =
            &RaidSunwellActionContext::felmyst_melee_clear_target;
        creators["felmyst kill charmed player"] =
            &RaidSunwellActionContext::felmyst_kill_charmed_player;
        creators["felmyst manage landing dps timer"] =
            &RaidSunwellActionContext::felmyst_manage_landing_dps_timer;
        creators["felmyst stop attacking for landing"] =
            &RaidSunwellActionContext::felmyst_stop_attacking_for_landing;
        creators["felmyst select target for hold"] =
            &RaidSunwellActionContext::felmyst_select_target_for_hold;
        creators["felmyst set pet stance"] =
            &RaidSunwellActionContext::felmyst_set_pet_stance;
        creators["felmyst cancel immunity"] =
            &RaidSunwellActionContext::felmyst_cancel_immunity;
        creators["felmyst protect corroded tank"] =
            &RaidSunwellActionContext::felmyst_protect_corroded_tank;
        creators["felmyst drop threat"] =
            &RaidSunwellActionContext::felmyst_drop_threat;
        creators["eredar twins jump from balcony"] =
            &RaidSunwellActionContext::eredar_twins_jump_from_balcony;
        creators["eredar twins misdirect to tanks"] =
            &RaidSunwellActionContext::eredar_twins_misdirect_to_tanks;
        creators["eredar twins position sacrolash tanks"] =
            &RaidSunwellActionContext::eredar_twins_position_sacrolash_tanks;
        creators["eredar twins alythess tank move out of blaze"] =
            &RaidSunwellActionContext::eredar_twins_alythess_tank_move_out_of_blaze;
        creators["eredar twins ranged stack at balcony edge"] =
            &RaidSunwellActionContext::eredar_twins_ranged_stack_at_balcony_edge;
        creators["eredar twins stack behind alythess"] =
            &RaidSunwellActionContext::eredar_twins_stack_behind_alythess;
        creators["eredar twins step aside from stack"] =
            &RaidSunwellActionContext::eredar_twins_step_aside_from_stack;
        creators["eredar twins remove flame sear"] =
            &RaidSunwellActionContext::eredar_twins_remove_flame_sear;
        creators["eredar twins start dps hold timer"] =
            &RaidSunwellActionContext::eredar_twins_start_dps_hold_timer;
        creators["eredar twins dps prioritize sacrolash"] =
            &RaidSunwellActionContext::eredar_twins_dps_prioritize_sacrolash;
        creators["eredar twins set pet stance"] =
            &RaidSunwellActionContext::eredar_twins_set_pet_stance;
        creators["eredar twins conflagration target move from group"] =
            &RaidSunwellActionContext::eredar_twins_conflagration_target_move_from_group;
        creators["eredar twins dispel conflagration target"] =
            &RaidSunwellActionContext::eredar_twins_dispel_conflagration_target;
        creators["eredar twins remove pyrogenics"] =
            &RaidSunwellActionContext::eredar_twins_remove_pyrogenics;
        creators["eredar twins clear dark touched"] =
            &RaidSunwellActionContext::eredar_twins_clear_dark_touched;
        creators["eredar twins use pvp trinket"] =
            &RaidSunwellActionContext::eredar_twins_use_pvp_trinket;
        creators["m'uru misdirect enemy to tank"] =
            &RaidSunwellActionContext::muru_misdirect_enemy_to_tank;
        creators["m'uru main tank pick up entropius"] =
            &RaidSunwellActionContext::muru_main_tank_pick_up_entropius;
        creators["m'uru tank stop attacking m'uru"] =
            &RaidSunwellActionContext::muru_tank_stop_attacking_muru;
        creators["m'uru tank select m'uru"] =
            &RaidSunwellActionContext::muru_tank_select_muru;
        creators["m'uru position ranged by phase"] =
            &RaidSunwellActionContext::muru_position_ranged_by_phase;
        creators["m'uru start entropius dps hold timer"] =
            &RaidSunwellActionContext::muru_start_entropius_dps_hold_timer;
        creators["m'uru assign dps priority"] =
            &RaidSunwellActionContext::muru_assign_dps_priority;
        creators["m'uru tanks move sentinel to safe position"] =
            &RaidSunwellActionContext::muru_tanks_move_sentinel_to_safe_position;
        creators["m'uru second assist tank guard ranged"] =
            &RaidSunwellActionContext::muru_second_assist_tank_guard_ranged;
        creators["m'uru kill dark fiends with dispel"] =
            &RaidSunwellActionContext::muru_kill_dark_fiends_with_dispel;
        creators["m'uru melee flee the darkness"] =
            &RaidSunwellActionContext::muru_melee_flee_the_darkness;
        creators["m'uru cast stun on berserker"] =
            &RaidSunwellActionContext::muru_cast_stun_on_berserker;
        creators["m'uru disarm berserker"] =
            &RaidSunwellActionContext::muru_disarm_berserker;
        creators["m'uru interrupt fel fireball"] =
            &RaidSunwellActionContext::muru_interrupt_fel_fireball;
        creators["m'uru cast spellsteal on spell fury"] =
            &RaidSunwellActionContext::muru_cast_spellsteal_on_spell_fury;
        creators["m'uru warlock enslave void spawn"] =
            &RaidSunwellActionContext::muru_warlock_enslave_void_spawn;
        creators["m'uru void spawn cast shadow bolt volley"] =
            &RaidSunwellActionContext::muru_void_spawn_cast_shadow_bolt_volley;
        creators["m'uru move clear of void zones and fiends"] =
            &RaidSunwellActionContext::muru_move_clear_of_void_zones_and_fiends;
        creators["m'uru escape the singularity"] =
            &RaidSunwellActionContext::muru_escape_the_singularity;
        creators["m'uru set pet stance"] =
            &RaidSunwellActionContext::muru_set_pet_stance;
        creators["m'uru command pet target"] =
            &RaidSunwellActionContext::muru_command_pet_target;
        creators["m'uru tank bring berserker to m'uru"] =
            &RaidSunwellActionContext::muru_tank_bring_berserker_to_muru;
        creators["m'uru counter void blast"] =
            &RaidSunwellActionContext::muru_counter_void_blast;
        creators["kil'jaeden announce dragon orb user"] =
            &RaidSunwellActionContext::kiljaeden_announce_dragon_orb_user;
        creators["kil'jaeden control hands of the deceiver"] =
            &RaidSunwellActionContext::kiljaeden_control_hands_of_the_deceiver;
        creators["kil'jaeden mark hand of the deceiver"] =
            &RaidSunwellActionContext::kiljaeden_mark_hand_of_the_deceiver;
        creators["kil'jaeden move holy paladin into stun range"] =
            &RaidSunwellActionContext::kiljaeden_move_holy_paladin_into_stun_range;
        creators["kil'jaeden tank assigned hand"] =
            &RaidSunwellActionContext::kiljaeden_tank_assigned_hand;
        creators["kil'jaeden misdirect hand to tank"] =
            &RaidSunwellActionContext::kiljaeden_misdirect_hand_to_tank;
        creators["kil'jaeden start dps hold timer"] =
            &RaidSunwellActionContext::kiljaeden_start_dps_hold_timer;
        creators["kil'jaeden select target for hold"] =
            &RaidSunwellActionContext::kiljaeden_select_target_for_hold;
        creators["kil'jaeden pick up sinister reflection"] =
            &RaidSunwellActionContext::kiljaeden_pick_up_sinister_reflection;
        creators["kil'jaeden position and move tanks"] =
            &RaidSunwellActionContext::kiljaeden_position_and_move_tanks;
        creators["kil'jaeden position melee and avoid armageddons"] =
            &RaidSunwellActionContext::kiljaeden_position_melee_and_avoid_armageddons;
        creators["kil'jaeden position ranged and avoid armageddons"] =
            &RaidSunwellActionContext::kiljaeden_position_ranged_and_avoid_armageddons;
        creators["kil'jaeden stack for shield of the blue"] =
            &RaidSunwellActionContext::kiljaeden_stack_for_shield_of_the_blue;
        creators["kil'jaeden use dragon orb"] =
            &RaidSunwellActionContext::kiljaeden_use_dragon_orb;
        creators["kil'jaeden dragon buff and protect raid"] =
            &RaidSunwellActionContext::kiljaeden_dragon_buff_and_protect_raid;
        creators["kil'jaeden release stale root"] =
            &RaidSunwellActionContext::kiljaeden_release_stale_root;
        creators["kil'jaeden separate hand"] =
            &RaidSunwellActionContext::kiljaeden_separate_hand;
        creators["kil'jaeden attack priority target"] =
            &RaidSunwellActionContext::kiljaeden_attack_priority_target;
        creators["kil'jaeden remove fire bloom"] =
            &RaidSunwellActionContext::kiljaeden_remove_fire_bloom;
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
    static Action* sunwell_reset_encounter_states(PlayerbotAI* botAI)
    {
        return new SunwellResetEncounterStatesAction(botAI);
    }
    static Action* felmyst_misdirect_to_main_tank(PlayerbotAI* botAI)
    {
        return new SunwellMisdirectToMainTankAction(
            botAI, "felmyst misdirect to main tank", SwpHelpers::SwpBosses::DATA_FELMYST);
    }
    static Action* felmyst_tanks_position_boss_on_ground(PlayerbotAI* botAI)
    {
        return new FelmystTanksPositionBossOnGroundAction(botAI);
    }
    static Action* felmyst_ranged_stack_in_three_groups(PlayerbotAI* botAI)
    {
        return new FelmystRangedStackInThreeGroupsAction(botAI);
    }
    static Action* felmyst_melee_stack_behind_boss(PlayerbotAI* botAI)
    {
        return new FelmystMeleeStackBehindBossAction(botAI);
    }
    static Action* felmyst_remove_encapsulate(PlayerbotAI* botAI)
    {
        return new SunwellRemoveDebuffWithImmunityAction(botAI, "felmyst remove encapsulate");
    }
    static Action* felmyst_run_away_from_encapsulated_player(PlayerbotAI* botAI)
    {
        return new FelmystRunAwayFromEncapsulatedPlayerAction(botAI);
    }
    static Action* felmyst_mass_dispel_gas_nova(PlayerbotAI* botAI)
    {
        return new FelmystMassDispelGasNovaAction(botAI);
    }
    static Action* felmyst_move_into_mass_dispel_reach(PlayerbotAI* botAI)
    {
        return new FelmystMoveIntoMassDispelReachAction(botAI);
    }
    static Action* felmyst_move_to_air_group_position(PlayerbotAI* botAI)
    {
        return new FelmystMoveToAirGroupPositionAction(botAI);
    }
    static Action* felmyst_avoid_demonic_vapor(PlayerbotAI* botAI)
    {
        return new FelmystAvoidDemonicVaporAction(botAI);
    }
    static Action* felmyst_kite_demonic_vapor(PlayerbotAI* botAI)
    {
        return new FelmystKiteDemonicVaporAction(botAI);
    }
    static Action* felmyst_cc_unyielding_dead(PlayerbotAI* botAI)
    {
        return new FelmystCcUnyieldingDeadAction(botAI);
    }
    static Action* felmyst_move_to_safe_fog_lane(PlayerbotAI* botAI)
    {
        return new FelmystMoveToSafeFogLaneAction(botAI);
    }
    static Action* felmyst_melee_clear_target(PlayerbotAI* botAI)
    {
        return new FelmystMeleeClearTargetAction(botAI);
    }
    static Action* felmyst_kill_charmed_player(PlayerbotAI* botAI)
    {
        return new FelmystKillCharmedPlayerAction(botAI);
    }
    static Action* felmyst_manage_landing_dps_timer(PlayerbotAI* botAI)
    {
        return new FelmystManageLandingDpsTimerAction(botAI);
    }
    static Action* felmyst_stop_attacking_for_landing(PlayerbotAI* botAI)
    {
        return new FelmystStopAttackingForLandingAction(botAI);
    }
    static Action* felmyst_select_target_for_hold(PlayerbotAI* botAI)
    {
        return new FelmystSelectTargetForHoldAction(botAI);
    }
    static Action* felmyst_set_pet_stance(PlayerbotAI* botAI)
    {
        return new FelmystSetPetStanceAction(botAI);
    }
    static Action* felmyst_cancel_immunity(PlayerbotAI* botAI)
    {
        return new FelmystCancelImmunityAction(botAI);
    }
    static Action* felmyst_protect_corroded_tank(PlayerbotAI* botAI)
    {
        return new FelmystProtectCorrodedTankAction(botAI);
    }
    static Action* felmyst_drop_threat(PlayerbotAI* botAI)
    {
        return new FelmystDropThreatAction(botAI);
    }
    static Action* eredar_twins_jump_from_balcony(PlayerbotAI* botAI)
    {
        return new EredarTwinsJumpFromBalconyAction(botAI);
    }
    static Action* eredar_twins_misdirect_to_tanks(PlayerbotAI* botAI)
    {
        return new EredarTwinsMisdirectToTanksAction(botAI);
    }
    static Action* eredar_twins_position_sacrolash_tanks(PlayerbotAI* botAI)
    {
        return new EredarTwinsPositionSacrolashTanksAction(botAI);
    }
    static Action* eredar_twins_alythess_tank_move_out_of_blaze(PlayerbotAI* botAI)
    {
        return new EredarTwinsAlythessTankMoveOutOfBlazeAction(botAI);
    }
    static Action* eredar_twins_ranged_stack_at_balcony_edge(PlayerbotAI* botAI)
    {
        return new EredarTwinsRangedStackAtBalconyEdgeAction(botAI);
    }
    static Action* eredar_twins_stack_behind_alythess(PlayerbotAI* botAI)
    {
        return new EredarTwinsStackBehindAlythessAction(botAI);
    }
    static Action* eredar_twins_step_aside_from_stack(PlayerbotAI* botAI)
    {
        return new EredarTwinsStepAsideFromStackAction(botAI);
    }
    static Action* eredar_twins_remove_flame_sear(PlayerbotAI* botAI)
    {
        return new SunwellRemoveDebuffWithImmunityAction(
            botAI, "eredar twins remove flame sear");
    }
    static Action* eredar_twins_start_dps_hold_timer(PlayerbotAI* botAI)
    {
        return new EredarTwinsStartDpsHoldTimerAction(botAI);
    }
    static Action* eredar_twins_dps_prioritize_sacrolash(PlayerbotAI* botAI)
    {
        return new EredarTwinsDpsPrioritizeSacrolashAction(botAI);
    }
    static Action* eredar_twins_set_pet_stance(PlayerbotAI* botAI)
    {
        return new EredarTwinsSetPetStanceAction(botAI);
    }
    static Action* eredar_twins_conflagration_target_move_from_group(PlayerbotAI* botAI)
    {
        return new EredarTwinsConflagrationTargetMoveFromGroupAction(botAI);
    }
    static Action* eredar_twins_dispel_conflagration_target(PlayerbotAI* botAI)
    {
        return new EredarTwinsDispelConflagrationTargetAction(botAI);
    }
    static Action* eredar_twins_remove_pyrogenics(PlayerbotAI* botAI)
    {
        return new EredarTwinsRemovePyrogenicsAction(botAI);
    }
    static Action* eredar_twins_clear_dark_touched(PlayerbotAI* botAI)
    {
        return new EredarTwinsClearDarkTouchedAction(botAI);
    }
    static Action* eredar_twins_use_pvp_trinket(PlayerbotAI* botAI)
    {
        return new EredarTwinsUsePvpTrinketAction(botAI);
    }
    static Action* muru_misdirect_enemy_to_tank(PlayerbotAI* botAI)
    {
        return new MuruMisdirectEnemyToTankAction(botAI);
    }
    static Action* muru_main_tank_pick_up_entropius(PlayerbotAI* botAI)
    {
        return new MuruMainTankPickUpEntropiusAction(botAI);
    }
    static Action* muru_tank_stop_attacking_muru(PlayerbotAI* botAI)
    {
        return new MuruTankStopAttackingMuruAction(botAI);
    }
    static Action* muru_tank_select_muru(PlayerbotAI* botAI)
    {
        return new MuruTankSelectMuruAction(botAI);
    }
    static Action* muru_position_ranged_by_phase(PlayerbotAI* botAI)
    {
        return new MuruPositionRangedByPhaseAction(botAI);
    }
    static Action* muru_start_entropius_dps_hold_timer(PlayerbotAI* botAI)
    {
        return new MuruStartEntropiusDpsHoldTimerAction(botAI);
    }
    static Action* muru_assign_dps_priority(PlayerbotAI* botAI)
    {
        return new MuruAssignDpsPriorityAction(botAI);
    }
    static Action* muru_tanks_move_sentinel_to_safe_position(PlayerbotAI* botAI)
    {
        return new MuruTanksMoveSentinelToSafePositionAction(botAI);
    }
    static Action* muru_second_assist_tank_guard_ranged(PlayerbotAI* botAI)
    {
        return new MuruSecondAssistTankGuardRangedAction(botAI);
    }
    static Action* muru_kill_dark_fiends_with_dispel(PlayerbotAI* botAI)
    {
        return new MuruKillDarkFiendsWithDispelAction(botAI);
    }
    static Action* muru_melee_flee_the_darkness(PlayerbotAI* botAI)
    {
        return new MuruMeleeFleeTheDarknessAction(botAI);
    }
    static Action* muru_cast_stun_on_berserker(PlayerbotAI* botAI)
    {
        return new MuruCastStunOnBerserkerAction(botAI);
    }
    static Action* muru_disarm_berserker(PlayerbotAI* botAI)
    {
        return new MuruDisarmBerserkerAction(botAI);
    }
    static Action* muru_interrupt_fel_fireball(PlayerbotAI* botAI)
    {
        return new MuruInterruptFelFireballAction(botAI);
    }
    static Action* muru_cast_spellsteal_on_spell_fury(PlayerbotAI* botAI)
    {
        return new MuruCastSpellstealOnSpellFuryAction(botAI);
    }
    static Action* muru_warlock_enslave_void_spawn(PlayerbotAI* botAI)
    {
        return new MuruWarlockEnslaveVoidSpawnAction(botAI);
    }
    static Action* muru_void_spawn_cast_shadow_bolt_volley(PlayerbotAI* botAI)
    {
        return new MuruVoidSpawnCastShadowBoltVolleyAction(botAI);
    }
    static Action* muru_move_clear_of_void_zones_and_fiends(PlayerbotAI* botAI)
    {
        return new MuruMoveClearOfVoidZonesAndFiendsAction(botAI);
    }
    static Action* muru_escape_the_singularity(PlayerbotAI* botAI)
    {
        return new MuruEscapeTheSingularityAction(botAI);
    }
    static Action* muru_set_pet_stance(PlayerbotAI* botAI)
    {
        return new MuruSetPetStanceAction(botAI);
    }
    static Action* muru_command_pet_target(PlayerbotAI* botAI)
    {
        return new MuruCommandPetTargetAction(botAI);
    }
    static Action* muru_tank_bring_berserker_to_muru(PlayerbotAI* botAI)
    {
        return new MuruTankBringBerserkerToBossAction(botAI);
    }
    static Action* muru_counter_void_blast(PlayerbotAI* botAI)
    {
        return new MuruCounterVoidBlastAction(botAI);
    }
    static Action* kiljaeden_announce_dragon_orb_user(PlayerbotAI* botAI)
    {
        return new KiljaedenAnnounceDragonOrbUserAction(botAI);
    }
    static Action* kiljaeden_control_hands_of_the_deceiver(PlayerbotAI* botAI)
    {
        return new KiljaedenControlHandsOfTheDeceiverAction(botAI);
    }
    static Action* kiljaeden_mark_hand_of_the_deceiver(PlayerbotAI* botAI)
    {
        return new KiljaedenMarkHandOfTheDeceiverAction(botAI);
    }
    static Action* kiljaeden_move_holy_paladin_into_stun_range(PlayerbotAI* botAI)
    {
        return new KiljaedenMoveHolyPaladinIntoStunRangeAction(botAI);
    }
    static Action* kiljaeden_tank_assigned_hand(PlayerbotAI* botAI)
    {
        return new KiljaedenTankAssignedHandAction(botAI);
    }
    static Action* kiljaeden_misdirect_hand_to_tank(PlayerbotAI* botAI)
    {
        return new KiljaedenMisdirectHandToTankAction(botAI);
    }
    static Action* kiljaeden_start_dps_hold_timer(PlayerbotAI* botAI)
    {
        return new KiljaedenStartDpsHoldTimerAction(botAI);
    }
    static Action* kiljaeden_select_target_for_hold(PlayerbotAI* botAI)
    {
        return new KiljaedenSelectTargetForHoldAction(botAI);
    }
    static Action* kiljaeden_pick_up_sinister_reflection(PlayerbotAI* botAI)
    {
        return new KiljaedenPickUpSinisterReflectionAction(botAI);
    }
    static Action* kiljaeden_position_and_move_tanks(PlayerbotAI* botAI)
    {
        return new KiljaedenPositionAndMoveTanksAction(botAI);
    }
    static Action* kiljaeden_position_melee_and_avoid_armageddons(PlayerbotAI* botAI)
    {
        return new KiljaedenPositionMeleeAndAvoidArmageddonsAction(botAI);
    }
    static Action* kiljaeden_position_ranged_and_avoid_armageddons(PlayerbotAI* botAI)
    {
        return new KiljaedenPositionRangedAndAvoidArmageddonsAction(botAI);
    }
    static Action* kiljaeden_stack_for_shield_of_the_blue(PlayerbotAI* botAI)
    {
        return new KiljaedenStackForShieldOfTheBlueAction(botAI);
    }
    static Action* kiljaeden_use_dragon_orb(PlayerbotAI* botAI)
    {
        return new KiljaedenUseDragonOrbAction(botAI);
    }
    static Action* kiljaeden_dragon_buff_and_protect_raid(PlayerbotAI* botAI)
    {
        return new KiljaedenDragonBuffAndProtectRaidAction(botAI);
    }
    static Action* kiljaeden_release_stale_root(PlayerbotAI* botAI)
    {
        return new KiljaedenReleaseStaleRootAction(botAI);
    }
    static Action* kiljaeden_separate_hand(PlayerbotAI* botAI)
    {
        return new KiljaedenSeparateHandAction(botAI);
    }
    static Action* kiljaeden_attack_priority_target(PlayerbotAI* botAI)
    {
        return new KiljaedenAttackPriorityTargetAction(botAI);
    }
    static Action* kiljaeden_remove_fire_bloom(PlayerbotAI* botAI)
    {
        return new KiljaedenRemoveFireBloomAction(botAI);
    }
};

#endif
