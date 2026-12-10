/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ChangeStrategyAction.h"
#include "Event.h"
#include "PlayerbotRepository.h"
#include "Playerbots.h"

// Helper function for prefixes used by combat and non-combat strategy commands.
// XorWoW: the change is recorded so an altbot keeps it through strategy resets (deaths, instances, group
// changes, relogs); '!' drops what was recorded before it, then resets to the defaults plus what follows it.
static void HandleStrategyCommon(PlayerbotAI* botAI, std::string const& text, BotState state)
{
    botAI->RecordStrategyCommand(text, state);

    bool changed = false;
    bool reset = false;
    for (std::string const& entry : split(text, ','))
    {
        if (entry.empty())
            continue;

        switch (entry[0])
        {
            case '+':
            case '-':
            case '~':
                changed = true;
                break;
            case '!':
                reset = true;
                break;
        }
    }

    // the dead engine has no defaults to reset to
    if (reset && state != BOT_STATE_DEAD)
        botAI->SelectiveResetStrategies(state);

    if (changed || reset)
        PlayerbotRepository::instance().Save(botAI);
}

bool ChangeCombatStrategyAction::Execute(Event event)
{
    std::string const text = event.getParam();
    botAI->ChangeStrategy(text.empty() ? getName() : text, BOT_STATE_COMBAT);
    if (event.GetSource() == "co")
        HandleStrategyCommon(botAI, text, BOT_STATE_COMBAT);

    return true;
}

bool ChangeNonCombatStrategyAction::Execute(Event event)
{
    std::string const text = event.getParam();

    uint32 account = bot->GetSession()->GetAccountId();
    if (sPlayerbotAIConfig.IsInRandomAccountList(account) && botAI->GetMaster() &&
        !botAI->GetMaster()->CanBeGameMaster())
    {
        if (text.find("loot") != std::string::npos)
        {
            botAI->TellError("You can change any strategy except loot");
            return false;
        }
    }

    botAI->ChangeStrategy(text, BOT_STATE_NON_COMBAT);
    if (event.GetSource() == "nc")
        HandleStrategyCommon(botAI, text, BOT_STATE_NON_COMBAT);

    return true;
}

bool ChangeDeadStrategyAction::Execute(Event event)
{
    std::string const text = event.getParam();
    botAI->ChangeStrategy(text, BOT_STATE_DEAD);
    if (event.GetSource() == "de")
        HandleStrategyCommon(botAI, text, BOT_STATE_DEAD);

    return true;
}
