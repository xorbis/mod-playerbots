/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SWPHelpers.h"
#include "AreaDefines.h"
#include "Creature.h"
#include "GameObject.h"
#include "Group.h"
#include "InstanceScript.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "SpellAuras.h"
#include <algorithm>
#include <cmath>

namespace SWPHelpers
{

namespace
{

enum class RaidRole : uint8
{
    Tank,
    Healer,
    Dps
};

RaidRole GetRaidRole(Player* player)
{
    if (PlayerbotAI::IsTank(player))
        return RaidRole::Tank;

    return PlayerbotAI::IsHeal(player) ? RaidRole::Healer : RaidRole::Dps;
}

// Someone about to be sent back is not counted as inside, so that the replacement takes the rift that is open now
bool IsStayingInSpectralRealm(Player* player)
{
    constexpr int32 leavingSoonMs = 15000;
    Aura* realm = player->GetAura(SPELL_SPECTRAL_REALM);
    return realm && realm->GetDuration() > leavingSoonMs;
}

// Both bosses have the same health and have to reach 1% together, so whichever is behind gets more of the raid
float GetSpectralDpsShare(KalecgosEncounter const& encounter)
{
    float const lead = encounter.sathrovarr->GetHealthPct() - encounter.kalecgos->GetHealthPct();
    if (lead > 15.0f)
        return 1.0f;

    if (lead > 5.0f)
        return 0.75f;

    if (lead >= -5.0f)
        return 0.5f;

    return lead >= -15.0f ? 0.25f : 0.0f;
}

}

bool GetKalecgosEncounter(Player* bot, KalecgosEncounter& encounter)
{
    if (bot->GetMapId() != MAP_THE_SUNWELL)
        return false;

    InstanceScript* instance = bot->GetInstanceScript();
    if (!instance || instance->GetBossState(BOSS_ID_KALECGOS) != IN_PROGRESS)
        return false;

    encounter.kalecgos = instance->GetCreature(BOSS_ID_KALECGOS);
    encounter.sathrovarr = instance->GetCreature(BOSS_ID_SATHROVARR);

    return encounter.kalecgos && encounter.sathrovarr && encounter.kalecgos->IsAlive() &&
        encounter.sathrovarr->IsAlive();
}

bool IsInSpectralRealm(Player* player) { return player->HasAura(SPELL_SPECTRAL_REALM); }

GameObject* FindSpectralRift(Player* bot)
{
    constexpr float searchRange = 100.0f;
    return bot->FindNearestGameObject(GO_SPECTRAL_RIFT, searchRange, true);
}

bool ShouldEnterSpectralRealm(Player* bot, KalecgosEncounter const& encounter)
{
    if (encounter.sathrovarr->HasAura(SPELL_BANISH))
        return false;

    // Nothing left to do upstairs
    if (encounter.kalecgos->HasAura(SPELL_BANISH))
        return true;

    if (encounter.kalecgos->GetVictim() == bot || PlayerbotAI::IsMainTank(bot))
        return false;

    Group* group = bot->GetGroup();
    if (!group)
        return false;

    RaidRole const role = GetRaidRole(bot);
    uint32 total = 0;       // living members of this role
    uint32 staying = 0;     // of which in the spectral realm for a while yet
    uint32 upstairs = 0;    // of which with the dragon
    uint32 aheadOfBot = 0;  // bots upstairs that take the rift before this one

    bool botFound = false;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !member->IsAlive() || !member->IsInMap(bot) || GetRaidRole(member) != role)
            continue;

        ++total;
        if (IsInSpectralRealm(member))
        {
            if (IsStayingInSpectralRealm(member))
                ++staying;

            continue;
        }

        ++upstairs;
        if (member == bot)
            botFound = true;
        else if (!botFound && GET_PLAYERBOT_AI(member) && !PlayerbotAI::IsMainTank(member) &&
            encounter.kalecgos->GetVictim() != member)
        {
            ++aheadOfBot;
        }
    }

    uint32 wanted = 0;
    switch (role)
    {
        case RaidRole::Tank:
            // One for Sathrovarr, as long as another one stays with the dragon
            wanted = upstairs > 1 ? 1 : 0;
            break;
        case RaidRole::Healer:
            wanted = total > 1 ? std::max<uint32>(1, total / 3) : 0;
            break;
        case RaidRole::Dps:
            wanted = static_cast<uint32>(std::ceil(total * GetSpectralDpsShare(encounter)));
            break;
    }

    return staying + aheadOfBot < wanted;
}

bool ShouldHoldDpsOnKalecgos(KalecgosEncounter const& encounter)
{
    constexpr float holdBelowPct = 12.0f;
    constexpr float allowedGapPct = 3.0f;

    if (encounter.sathrovarr->HasAura(SPELL_BANISH))
        return false;

    float const kalecgosPct = encounter.kalecgos->GetHealthPct();
    return kalecgosPct <= holdBelowPct && encounter.sathrovarr->GetHealthPct() > kalecgosPct + allowedGapPct;
}

}
