/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_RAIDMARKSSTRATEGY_H
#define _PLAYERBOT_RAIDMARKSSTRATEGY_H

#include "MovementActions.h"
#include "Strategy.h"
#include "Trigger.h"
#include "Value.h"

class Group;
class SpellInfo;

// XorWoW: raid target icons drive crowd control, one job per icon:
//   skull    kill target (stock "rti" handling, not touched here)
//   moon     mage Polymorph
//   diamond  rogue Sap from stealth before the pull, Vanish when the mob turns on the rogue
//   triangle shaman Hex
//   square   hunter Freezing Trap, laid under the mob
//   star     priest Shackle Undead
//   cross    fear (warlock Fear, priest Psychic Scream) or chain stuns by whoever has one
//   circle   tanked by a hunter pet or a warlock voidwalker
// Only the sap happens before the pull; every other job waits until the marked mob is in combat. Marks are read
// from the group every evaluation, so moving or replacing a mark redirects the bots at once. DPS and tanks leave
// the marked mobs alone while an unmarked enemy is left to fight. A mark on a mob immune to its crowd control stays
// where it is: the bot that would have cast it warns the party once, then leaves that mob alone. Only icons a person
// placed count; icons put up by bots (encounter strategies, "rti" marking) are ignored.

enum class RaidMarkJobType : uint8
{
    None,
    Warn,       // the marked mob is immune: tell the party once, the icon stays
    Reach,      // walk into range / line of sight of the marked mob
    Cast,       // cast the crowd control (or stealth / vanish / trap on the bot itself)
    PetCommand  // send the pet at a target, or call it back when the target is empty
};

struct RaidMarkJob
{
    RaidMarkJobType type = RaidMarkJobType::None;
    ObjectGuid target;
    uint32 spellId = 0;
    uint8 icon = 0;
    bool selfCast = false;
    float distance = 0.0f;
};

class RaidMarks
{
public:
    static constexpr uint8 ICON_STAR = 0;
    static constexpr uint8 ICON_CIRCLE = 1;
    static constexpr uint8 ICON_DIAMOND = 2;
    static constexpr uint8 ICON_TRIANGLE = 3;
    static constexpr uint8 ICON_MOON = 4;
    static constexpr uint8 ICON_SQUARE = 5;
    static constexpr uint8 ICON_CROSS = 6;
    static constexpr uint8 ICON_SKULL = 7;
    static constexpr uint8 CC_ICON_COUNT = 7;  // every icon but the skull

    static bool IsPlacedByBot(Group* group, uint8 icon);
    static Unit* GetMarkedUnit(PlayerbotAI* botAI, Group* group, uint8 icon);
    static bool IsCrowdControlled(Unit* unit);
    static bool IsBeingCrowdControlled(Player* bot, Unit* unit);
    static bool IsImmune(Unit* unit, SpellInfo const* spellInfo);
    static bool HasCcMark(Group* group, Unit* unit);
    // The immunity warning goes out once per icon and mob, whichever bot sees it first
    static bool WasWarned(Group* group, uint8 icon, ObjectGuid target);
    static void SetWarned(Group* group, uint8 icon, ObjectGuid target);
};

class RaidMarkJobValue : public CalculatedValue<RaidMarkJob>
{
public:
    explicit RaidMarkJobValue(PlayerbotAI* botAI) : CalculatedValue<RaidMarkJob>(botAI, "raid mark job", 300) {}

    RaidMarkJob Calculate() override;

private:
    bool TryCrowdControl(RaidMarkJob& job, Unit* target, uint8 icon, std::string const& spell, bool beforePull,
                         uint32 immunitySpellId = 0, float trapDistance = 0.0f);
    bool TryVanish(RaidMarkJob& job, Unit* diamond);
    bool TryCross(RaidMarkJob& job, Group* group, Unit* cross, Unit* const* marks);
    bool TryPet(RaidMarkJob& job, Group* group, Unit* circle);
    bool SetCastOrReach(RaidMarkJob& job, Unit* target, uint8 icon, uint32 spellId, float trapDistance = 0.0f);
    bool IsWarlockNearby(Group* group);
};

class RaidMarksStrategy : public Strategy
{
public:
    explicit RaidMarksStrategy(PlayerbotAI* botAI) : Strategy(botAI) {}

    std::string const getName() override { return "raid marks"; }
    void InitTriggers(std::vector<TriggerNode*>& triggers) override;
    bool HasTargetExclusions() const override { return true; }
    void AppendTargetExclusions(GuidSet& exclusions, TargetValueExclusionType type) override;
};

class RaidMarkJobTrigger : public Trigger
{
public:
    RaidMarkJobTrigger(PlayerbotAI* botAI, std::string const name, RaidMarkJobType type)
        : Trigger(botAI, name), _type(type)
    {
    }

    bool IsActive() override;

private:
    RaidMarkJobType _type;
};

class RaidMarkWarnAction : public Action
{
public:
    explicit RaidMarkWarnAction(PlayerbotAI* botAI) : Action(botAI, "raid mark warn") {}

    bool Execute(Event event) override;
    bool isUseful() override;
};

class RaidMarkReachAction : public MovementAction
{
public:
    explicit RaidMarkReachAction(PlayerbotAI* botAI) : MovementAction(botAI, "raid mark reach") {}

    bool Execute(Event event) override;
    bool isUseful() override;
};

class RaidMarkCastAction : public Action
{
public:
    explicit RaidMarkCastAction(PlayerbotAI* botAI) : Action(botAI, "raid mark cast") {}

    bool Execute(Event event) override;
    bool isUseful() override;
};

class RaidMarkPetAction : public Action
{
public:
    explicit RaidMarkPetAction(PlayerbotAI* botAI) : Action(botAI, "raid mark pet") {}

    bool Execute(Event event) override;
    bool isUseful() override;
};

#endif
