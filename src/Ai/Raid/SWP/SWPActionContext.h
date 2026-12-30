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
};

#endif
