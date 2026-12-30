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
};

#endif
