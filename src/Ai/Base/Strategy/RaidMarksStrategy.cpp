/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RaidMarksStrategy.h"
#include "CharmInfo.h"
#include "CreatureAI.h"
#include "Group.h"
#include "ObjectAccessor.h"
#include "Pet.h"
#include "PlayerbotAIConfig.h"
#include "PlayerbotTextMgr.h"
#include "Playerbots.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

#include <algorithm>

namespace
{
    // Reference spells for the cross: the immunity warning only comes when the mob shrugs off both fears and stuns
    constexpr uint32 SPELL_FEAR_RANK_1 = 5782;
    constexpr uint32 SPELL_HAMMER_OF_JUSTICE_RANK_1 = 853;
    // Freezing Trap lays an object; the freeze itself comes from this spell
    constexpr uint32 SPELL_FREEZING_TRAP_EFFECT = 3355;

    constexpr float PSYCHIC_SCREAM_RADIUS = 8.0f;
    constexpr float PSYCHIC_SCREAM_SAFE_RADIUS = 10.0f;  // other crowd controlled marks this close would be broken
    constexpr float TRAP_DISTANCE = 3.0f;                // the trap lands at the hunter's feet
    constexpr float MELEE_STUN_REACH = 25.0f;            // melee stunners do not cross the room for a stun
    constexpr float WARLOCK_NEARBY = 40.0f;

    char const* const iconNames[] = { "star", "circle", "diamond", "triangle", "moon", "square", "cross", "skull" };

    bool IsMeleeSpell(SpellInfo const* spellInfo)
    {
        return spellInfo->RangeEntry && (spellInfo->RangeEntry->Flags & SPELL_RANGE_MELEE);
    }

    Unit* GetJobTarget(PlayerbotAI* botAI, RaidMarkJob const& job)
    {
        if (job.selfCast)
            return botAI->GetBot();

        return job.target ? botAI->GetUnit(job.target) : nullptr;
    }
}

// Encounter strategies and "rti" marking put icons up for their own use (the Maulgar fight crosses Krosh as the ranged
// kill target): only icons a person placed are crowd control orders. An unknown or logged out setter counts as a person.
bool RaidMarks::IsPlacedByBot(Group* group, uint8 icon)
{
    ObjectGuid setter = group->GetTargetIconSetter(icon);
    if (!setter || !setter.IsPlayer())
        return false;

    Player* player = ObjectAccessor::FindConnectedPlayer(setter);
    return player && GET_PLAYERBOT_AI(player);
}

Unit* RaidMarks::GetMarkedUnit(PlayerbotAI* botAI, Group* group, uint8 icon)
{
    ObjectGuid guid = group->GetTargetIcon(icon);
    if (!guid || IsPlacedByBot(group, icon))
        return nullptr;

    Player* bot = botAI->GetBot();
    Unit* unit = botAI->GetUnit(guid);
    if (!unit || !unit->IsAlive() || !unit->IsInMap(bot) || !bot->IsValidAttackTarget(unit))
        return nullptr;

    if (!bot->IsWithinDistInMap(unit, sPlayerbotAIConfig.sightDistance))
        return nullptr;

    return unit;
}

bool RaidMarks::IsCrowdControlled(Unit* unit)
{
    return unit->HasAuraType(SPELL_AURA_MOD_CONFUSE) || unit->HasAuraType(SPELL_AURA_MOD_FEAR) ||
           unit->HasAuraType(SPELL_AURA_MOD_STUN);
}

// A group member (this bot included) is already casting a crowd control spell on the unit, one is enough
bool RaidMarks::IsBeingCrowdControlled(Player* bot, Unit* unit)
{
    Group* group = bot->GetGroup();
    if (!group)
        return false;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !member->IsInMap(bot))
            continue;

        Spell* spell = member->GetCurrentSpell(CURRENT_GENERIC_SPELL);
        if (!spell || spell->m_targets.GetUnitTargetGUID() != unit->GetGUID())
            continue;

        SpellInfo const* spellInfo = spell->m_spellInfo;
        if (spellInfo->HasAura(SPELL_AURA_MOD_CONFUSE) || spellInfo->HasAura(SPELL_AURA_MOD_FEAR) ||
            spellInfo->HasAura(SPELL_AURA_MOD_STUN))
            return true;
    }

    return false;
}

// Wrong creature type (Polymorph on undead, Shackle on a beast...) or immune to the effect. Diminishing returns
// are not immunity: they wear off, so they never raise the warning.
bool RaidMarks::IsImmune(Unit* unit, SpellInfo const* spellInfo)
{
    return spellInfo && (!spellInfo->CheckTargetCreatureType(unit) || unit->IsImmunedToSpell(spellInfo));
}

namespace
{
    // Kept on the group: the bots marking a mob share its map, so they run on the same map thread
    struct RaidMarkWarnings : public DataMap::Base
    {
        ObjectGuid warned[RaidMarks::CC_ICON_COUNT];
    };

    constexpr char const* RAID_MARK_WARNINGS_KEY = "xorwow_raid_mark_warnings";
}

bool RaidMarks::WasWarned(Group* group, uint8 icon, ObjectGuid target)
{
    RaidMarkWarnings const* warnings = group->CustomData.Get<RaidMarkWarnings>(RAID_MARK_WARNINGS_KEY);
    return warnings && icon < CC_ICON_COUNT && warnings->warned[icon] == target;
}

void RaidMarks::SetWarned(Group* group, uint8 icon, ObjectGuid target)
{
    if (icon < CC_ICON_COUNT)
        group->CustomData.GetDefault<RaidMarkWarnings>(RAID_MARK_WARNINGS_KEY)->warned[icon] = target;
}

bool RaidMarks::HasCcMark(Group* group, Unit* unit)
{
    for (uint8 icon = 0; icon < CC_ICON_COUNT; ++icon)
        if (group->GetTargetIcon(icon) == unit->GetGUID() && !IsPlacedByBot(group, icon))
            return true;

    return false;
}

RaidMarkJob RaidMarkJobValue::Calculate()
{
    RaidMarkJob job;
    Group* group = bot->GetGroup();
    if (!group || !bot->IsAlive() || bot->IsMounted())
        return job;

    Unit* marks[RaidMarks::CC_ICON_COUNT] = {};
    bool anyMark = false;
    for (uint8 icon = 0; icon < RaidMarks::CC_ICON_COUNT; ++icon)
    {
        marks[icon] = RaidMarks::GetMarkedUnit(botAI, group, icon);
        anyMark = anyMark || marks[icon];
    }

    // No mark in reach: nothing to crowd control, and the pet cannot be on a marked mob either
    if (!anyMark)
        return job;

    switch (bot->getClass())
    {
        case CLASS_MAGE:
            if (TryCrowdControl(job, marks[RaidMarks::ICON_MOON], RaidMarks::ICON_MOON, "polymorph", false))
                return job;
            break;
        case CLASS_ROGUE:
            if (TryVanish(job, marks[RaidMarks::ICON_DIAMOND]) ||
                TryCrowdControl(job, marks[RaidMarks::ICON_DIAMOND], RaidMarks::ICON_DIAMOND, "sap", true))
                return job;
            break;
        case CLASS_SHAMAN:
            if (TryCrowdControl(job, marks[RaidMarks::ICON_TRIANGLE], RaidMarks::ICON_TRIANGLE, "hex", false))
                return job;
            break;
        case CLASS_HUNTER:
            if (TryCrowdControl(job, marks[RaidMarks::ICON_SQUARE], RaidMarks::ICON_SQUARE, "freezing trap", false,
                                SPELL_FREEZING_TRAP_EFFECT, TRAP_DISTANCE))
                return job;
            break;
        case CLASS_PRIEST:
            if (TryCrowdControl(job, marks[RaidMarks::ICON_STAR], RaidMarks::ICON_STAR, "shackle undead", false))
                return job;
            break;
        default:
            break;
    }

    if (TryCross(job, group, marks[RaidMarks::ICON_CROSS], marks))
        return job;

    TryPet(job, group, marks[RaidMarks::ICON_CIRCLE]);
    return job;
}

bool RaidMarkJobValue::TryCrowdControl(RaidMarkJob& job, Unit* target, uint8 icon, std::string const& spell,
                                       bool beforePull, uint32 immunitySpellId, float trapDistance)
{
    if (!target)
        return false;

    uint32 spellId = AI_VALUE2(uint32, "spell id", spell);
    if (!spellId)
        return false;

    SpellInfo const* immunityInfo = sSpellMgr->GetSpellInfo(immunitySpellId ? immunitySpellId : spellId);
    if (RaidMarks::IsImmune(target, immunityInfo))
    {
        if (RaidMarks::WasWarned(bot->GetGroup(), icon, target->GetGUID()))
            return false;

        job.type = RaidMarkJobType::Warn;
        job.target = target->GetGUID();
        job.spellId = spellId;
        job.icon = icon;
        return true;
    }

    if (RaidMarks::IsCrowdControlled(target) || RaidMarks::IsBeingCrowdControlled(bot, target))
        return false;

    // The sap goes in before the pull, everything else waits for the fight to reach the marked mob
    if (beforePull ? (bot->IsInCombat() || target->IsInCombat()) : (!bot->IsInCombat() || !target->IsInCombat()))
        return false;

    if (bot->HasSpellCooldown(spellId))
        return false;

    if (beforePull && !botAI->HasAura("stealth", bot))
    {
        uint32 stealthId = AI_VALUE2(uint32, "spell id", "stealth");
        if (!stealthId || bot->HasSpellCooldown(stealthId))
            return false;

        job.type = RaidMarkJobType::Cast;
        job.target = bot->GetGUID();
        job.spellId = stealthId;
        job.icon = icon;
        job.selfCast = true;
        return true;
    }

    return SetCastOrReach(job, target, icon, spellId, trapDistance);
}

bool RaidMarkJobValue::SetCastOrReach(RaidMarkJob& job, Unit* target, uint8 icon, uint32 spellId, float trapDistance)
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
    if (!spellInfo)
        return false;

    bool melee = IsMeleeSpell(spellInfo);
    float range = trapDistance > 0.0f ? trapDistance : spellInfo->GetMaxRange(false, bot);
    bool inRange = melee ? bot->IsWithinMeleeRange(target) : bot->IsWithinDistInMap(target, range);

    job.target = target->GetGUID();
    job.spellId = spellId;
    job.icon = icon;
    if (!inRange || !bot->IsWithinLOSInMap(target))
    {
        job.type = RaidMarkJobType::Reach;
        job.distance = melee || trapDistance > 0.0f ? 1.5f : std::max(range - 5.0f, 1.5f);
        return true;
    }

    if (trapDistance <= 0.0f && !botAI->CanCastSpell(spellId, target))
        return false;

    job.type = RaidMarkJobType::Cast;
    job.selfCast = trapDistance > 0.0f;
    return true;
}

// The sap did not hold and the diamond came after the rogue: vanish to drop it
bool RaidMarkJobValue::TryVanish(RaidMarkJob& job, Unit* diamond)
{
    if (!diamond || !bot->IsInCombat() || diamond->GetVictim() != bot || RaidMarks::IsCrowdControlled(diamond))
        return false;

    uint32 vanishId = AI_VALUE2(uint32, "spell id", "vanish");
    if (!vanishId || bot->HasSpellCooldown(vanishId))
        return false;

    job.type = RaidMarkJobType::Cast;
    job.target = bot->GetGUID();
    job.spellId = vanishId;
    job.icon = RaidMarks::ICON_DIAMOND;
    job.selfCast = true;
    return true;
}

bool RaidMarkJobValue::TryCross(RaidMarkJob& job, Group* group, Unit* cross, Unit* const* marks)
{
    if (!cross)
        return false;

    std::vector<std::string> spells;
    switch (bot->getClass())
    {
        case CLASS_WARLOCK:
            spells = { "fear" };
            break;
        case CLASS_PRIEST:
            spells = { "psychic scream" };
            break;
        case CLASS_PALADIN:
            spells = { "hammer of justice" };
            break;
        case CLASS_WARRIOR:
            spells = { "concussion blow" };
            break;
        case CLASS_ROGUE:
            spells = { "gouge" };
            break;
        case CLASS_DRUID:
            if (bot->GetShapeshiftForm() == FORM_BEAR || bot->GetShapeshiftForm() == FORM_DIREBEAR)
                spells = { "bash" };
            break;
        case CLASS_HUNTER:
            spells = { "scatter shot", "intimidation" };
            break;
        default:
            break;
    }

    if (spells.empty())
        return false;

    // Nothing in the group can fear or stun it: warn once, keep the mark, and leave the mob alone
    if (RaidMarks::IsImmune(cross, sSpellMgr->GetSpellInfo(SPELL_FEAR_RANK_1)) &&
        RaidMarks::IsImmune(cross, sSpellMgr->GetSpellInfo(SPELL_HAMMER_OF_JUSTICE_RANK_1)))
    {
        if (RaidMarks::WasWarned(group, RaidMarks::ICON_CROSS, cross->GetGUID()))
            return false;

        job.type = RaidMarkJobType::Warn;
        job.target = cross->GetGUID();
        job.spellId = SPELL_FEAR_RANK_1;
        job.icon = RaidMarks::ICON_CROSS;
        return true;
    }

    if (!bot->IsInCombat() || !cross->IsInCombat() || RaidMarks::IsCrowdControlled(cross) ||
        RaidMarks::IsBeingCrowdControlled(bot, cross))
        return false;

    for (std::string const& spell : spells)
    {
        uint32 spellId = AI_VALUE2(uint32, "spell id", spell);
        if (!spellId || bot->HasSpellCooldown(spellId))
            continue;

        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
        if (!spellInfo || RaidMarks::IsImmune(cross, spellInfo))
            continue;

        if (spell == "psychic scream")
        {
            // Psychic Scream fears everything around the priest: leave the cross to a warlock, wait for the mob
            // to come close, and never scream next to another crowd controlled mark
            if (IsWarlockNearby(group) || !bot->IsWithinDistInMap(cross, PSYCHIC_SCREAM_RADIUS))
                continue;

            bool breaksOtherMark = false;
            for (uint8 icon = 0; icon < RaidMarks::CC_ICON_COUNT && !breaksOtherMark; ++icon)
            {
                Unit* other = marks[icon];
                breaksOtherMark = icon != RaidMarks::ICON_CROSS && other && RaidMarks::IsCrowdControlled(other) &&
                                  bot->IsWithinDistInMap(other, PSYCHIC_SCREAM_SAFE_RADIUS);
            }

            if (breaksOtherMark)
                continue;

            job.type = RaidMarkJobType::Cast;
            job.target = bot->GetGUID();
            job.spellId = spellId;
            job.icon = RaidMarks::ICON_CROSS;
            job.selfCast = true;
            return true;
        }

        if (spell == "intimidation")
        {
            // The stun lands on the pet's next hit: send the pet at the cross first, unless it holds the circle
            Guardian* pet = bot->GetGuardianPet();
            if (!pet || !pet->IsAlive() || pet->GetReactState() == REACT_PASSIVE || marks[RaidMarks::ICON_CIRCLE])
                continue;

            job.target = cross->GetGUID();
            job.spellId = spellId;
            job.icon = RaidMarks::ICON_CROSS;
            if (pet->GetVictim() != cross)
            {
                job.type = RaidMarkJobType::PetCommand;
                return true;
            }

            job.type = RaidMarkJobType::Cast;
            job.selfCast = true;
            return true;
        }

        if (IsMeleeSpell(spellInfo) && !bot->IsWithinDistInMap(cross, MELEE_STUN_REACH))
            continue;

        if (SetCastOrReach(job, cross, RaidMarks::ICON_CROSS, spellId))
            return true;
    }

    return false;
}

bool RaidMarkJobValue::TryPet(RaidMarkJob& job, Group* group, Unit* circle)
{
    Guardian* pet = bot->GetGuardianPet();
    if (!pet || !pet->IsAlive() || pet->GetReactState() == REACT_PASSIVE)
        return false;

    bool canTank = bot->getClass() == CLASS_HUNTER ||
                   (bot->getClass() == CLASS_WARLOCK && pet->GetEntry() == NPC_VOIDWALKER);
    if (canTank && circle && bot->IsInCombat() && circle->IsInCombat())
    {
        if (pet->GetVictim() == circle)
            return false;

        job.type = RaidMarkJobType::PetCommand;
        job.target = circle->GetGUID();
        job.icon = RaidMarks::ICON_CIRCLE;
        return true;
    }

    // The pet is hitting a mob someone is meant to crowd control: send it to the bot's target or call it back
    Unit* victim = pet->GetVictim();
    if (!victim || victim == circle || !RaidMarks::HasCcMark(group, victim))
        return false;

    Unit* target = AI_VALUE(Unit*, "current target");
    job.type = RaidMarkJobType::PetCommand;
    job.target = target && target != victim && target->IsAlive() && !RaidMarks::HasCcMark(group, target)
                     ? target->GetGUID()
                     : ObjectGuid::Empty;
    return true;
}

bool RaidMarkJobValue::IsWarlockNearby(Group* group)
{
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && member != bot && member->getClass() == CLASS_WARLOCK && member->IsAlive() &&
            member->IsInMap(bot) && bot->IsWithinDistInMap(member, WARLOCK_NEARBY))
            return true;
    }

    return false;
}

void RaidMarksStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(new TriggerNode("raid mark warn", { NextAction("raid mark warn", ACTION_INTERRUPT + 3) }));
    triggers.push_back(new TriggerNode("raid mark cast", { NextAction("raid mark cast", ACTION_INTERRUPT + 2) }));
    triggers.push_back(new TriggerNode("raid mark reach", { NextAction("raid mark reach", ACTION_INTERRUPT + 1) }));
    triggers.push_back(new TriggerNode("raid mark pet", { NextAction("raid mark pet", ACTION_INTERRUPT) }));
}

// Marked mobs are left to their crowd control while an unmarked enemy is still in the fight; once only marked mobs
// remain they are fair game again
void RaidMarksStrategy::AppendTargetExclusions(GuidSet& exclusions, TargetValueExclusionType type)
{
    if (type != TargetValueExclusionType::Dps && type != TargetValueExclusionType::Tank)
        return;

    Group* group = botAI->GetBot()->GetGroup();
    if (!group)
        return;

    GuidSet marked;
    for (uint8 icon = 0; icon < RaidMarks::CC_ICON_COUNT; ++icon)
        if (ObjectGuid guid = group->GetTargetIcon(icon); guid && !RaidMarks::IsPlacedByBot(group, icon))
            marked.insert(guid);

    if (marked.empty())
        return;

    GuidVector attackers = botAI->GetAiObjectContext()->GetValue<GuidVector>("attackers")->Get();
    bool unmarkedLeft = false;
    for (ObjectGuid const guid : attackers)
    {
        if (marked.find(guid) != marked.end())
            continue;

        Unit* unit = botAI->GetUnit(guid);
        if (unit && unit->IsAlive())
        {
            unmarkedLeft = true;
            break;
        }
    }

    if (unmarkedLeft)
        exclusions.insert(marked.begin(), marked.end());
}

bool RaidMarkJobTrigger::IsActive() { return AI_VALUE(RaidMarkJob, "raid mark job").type == _type; }

bool RaidMarkWarnAction::isUseful()
{
    RaidMarkJob job = AI_VALUE(RaidMarkJob, "raid mark job");
    Group* group = bot->GetGroup();
    return job.type == RaidMarkJobType::Warn && group && group->GetTargetIcon(job.icon) == job.target &&
           !RaidMarks::WasWarned(group, job.icon, job.target);
}

bool RaidMarkWarnAction::Execute(Event /*event*/)
{
    RaidMarkJob job = AI_VALUE(RaidMarkJob, "raid mark job");
    Group* group = bot->GetGroup();
    if (!group || group->GetTargetIcon(job.icon) != job.target)
        return false;

    // The mark stays: the warning is said once, and the bots leave this mob alone while it holds the icon
    RaidMarks::SetWarned(group, job.icon, job.target);
    context->GetValue<RaidMarkJob>("raid mark job")->Reset();

    Unit* target = botAI->GetUnit(job.target);
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(job.spellId);
    if (!target || !spellInfo)
        return true;

    std::string const spellName =
        job.icon == RaidMarks::ICON_CROSS ? "fear and stuns" : std::string(spellInfo->SpellName[0]);
    botAI->SayToParty(PlayerbotTextMgr::instance().GetBotTextOrDefault(
        "raid_mark_immune", "Warning: %target (%icon) is immune to %spell.",
        { { "%target", target->GetName() }, { "%spell", spellName }, { "%icon", iconNames[job.icon] } }));

    return true;
}

bool RaidMarkReachAction::isUseful()
{
    RaidMarkJob job = AI_VALUE(RaidMarkJob, "raid mark job");
    return job.type == RaidMarkJobType::Reach && GetJobTarget(botAI, job);
}

bool RaidMarkReachAction::Execute(Event /*event*/)
{
    RaidMarkJob job = AI_VALUE(RaidMarkJob, "raid mark job");
    Unit* target = GetJobTarget(botAI, job);
    if (!target)
        return false;

    MovementPriority priority =
        bot->IsInCombat() ? MovementPriority::MOVEMENT_COMBAT : MovementPriority::MOVEMENT_NORMAL;
    if (!bot->IsWithinLOSInMap(target) && bot->IsWithinDistInMap(target, job.distance + 5.0f))
        return MoveToLOS(target, true);

    return MoveTo(target, job.distance, priority);
}

bool RaidMarkCastAction::isUseful()
{
    RaidMarkJob job = AI_VALUE(RaidMarkJob, "raid mark job");
    return job.type == RaidMarkJobType::Cast && GetJobTarget(botAI, job);
}

bool RaidMarkCastAction::Execute(Event /*event*/)
{
    RaidMarkJob job = AI_VALUE(RaidMarkJob, "raid mark job");
    Unit* target = GetJobTarget(botAI, job);
    if (!target)
        return false;

    if (!botAI->CastSpell(job.spellId, target))
        return false;

    // Recalculate next tick: the crowd control is on, the next job (or none) takes over
    context->GetValue<RaidMarkJob>("raid mark job")->Reset();
    return true;
}

bool RaidMarkPetAction::isUseful()
{
    RaidMarkJob job = AI_VALUE(RaidMarkJob, "raid mark job");
    return job.type == RaidMarkJobType::PetCommand && bot->GetGuardianPet();
}

bool RaidMarkPetAction::Execute(Event /*event*/)
{
    RaidMarkJob job = AI_VALUE(RaidMarkJob, "raid mark job");
    Guardian* pet = bot->GetGuardianPet();
    if (!pet || !pet->IsAlive())
        return false;

    Unit* target = job.target ? botAI->GetUnit(job.target) : nullptr;
    if (!target || !target->IsAlive() || !bot->IsValidAttackTarget(target))
    {
        botAI->PetFollow();
        context->GetValue<RaidMarkJob>("raid mark job")->Reset();
        return true;
    }

    CharmInfo* charmInfo = pet->GetCharmInfo();
    if (!charmInfo || !pet->AI())
        return false;

    pet->ClearUnitState(UNIT_STATE_FOLLOW);
    pet->AttackStop();
    pet->SetTarget(target->GetGUID());
    charmInfo->SetIsCommandAttack(true);
    charmInfo->SetIsAtStay(false);
    charmInfo->SetIsFollowing(false);
    charmInfo->SetIsCommandFollow(false);
    charmInfo->SetIsReturning(false);
    pet->AI()->AttackStart(target);

    context->GetValue<RaidMarkJob>("raid mark job")->Reset();
    return true;
}
