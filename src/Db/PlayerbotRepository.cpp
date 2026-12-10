/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PlayerbotRepository.h"
#include "PlayerbotsDatabase.h"
#include "AiObjectContext.h"

void PlayerbotRepository::Load(PlayerbotAI* botAI)
{
    ObjectGuid::LowType guid = botAI->GetBot()->GetGUID().GetCounter();

    PlayerbotsDatabasePreparedStatement* stmt = PlayerbotsDatabase.GetPreparedStatement(PLAYERBOTS_SEL_DB_STORE);
    stmt->SetData(0, guid);
    if (PreparedQueryResult result = PlayerbotsDatabase.Query(stmt))
    {
        std::vector<std::string> values;
        std::string fullLists[BOT_STATE_MAX];
        bool hasFullList[BOT_STATE_MAX] = {};
        std::string commands[BOT_STATE_MAX];
        bool hasCommands = false;
        do
        {
            Field* fields = result->Fetch();
            std::string const key = fields[0].Get<std::string>();
            std::string const value = fields[1].Get<std::string>();

            if (key == "value")
                values.push_back(value);
            else if (key == "co" || key == "nc" || key == "dead")
            {
                BotState const state = StateForKey(key);
                fullLists[state] = value;
                hasFullList[state] = true;
            }
            else if (key == COMMANDS_PREFIX + "co" || key == COMMANDS_PREFIX + "nc" || key == COMMANDS_PREFIX + "dead")
            {
                commands[StateForKey(key.substr(COMMANDS_PREFIX.size()))] = value;
                hasCommands = true;
            }
        } while (result->NextRow());

        // XorWoW: an altbot saved by this version gets its defaults (already set by ResetStrategies) plus the
        // recorded commands, so a spec change or a new default is not undone by an old full list
        if (hasCommands && botAI->KeepsStrategyCommands())
        {
            for (uint8 i = 0; i < BOT_STATE_MAX; i++)
            {
                botAI->LoadStrategyCommands(BotState(i), commands[i]);
                botAI->ApplyStrategyCommands(BotState(i));
            }
        }
        else
        {
            for (BotState const state : {BOT_STATE_COMBAT, BOT_STATE_NON_COMBAT})
            {
                if (!hasFullList[state])
                    continue;

                std::vector<std::string> const defaults = botAI->GetStrategies(state);
                botAI->ClearStrategies(state);
                botAI->ChangeStrategy("+chat", state);
                botAI->ChangeStrategy(fullLists[state], state);
                // XorWoW: first load of an old save, turn the full list into commands
                botAI->RecordStrategyDiff(state, defaults);
            }

            if (hasFullList[BOT_STATE_DEAD])
                botAI->ChangeStrategy(fullLists[BOT_STATE_DEAD], BOT_STATE_DEAD);
        }

        botAI->GetAiObjectContext()->GetUntypedValue("outfit list");

        botAI->GetAiObjectContext()->Load(values);
    }
}

void PlayerbotRepository::Save(PlayerbotAI* botAI)
{
    ObjectGuid::LowType guid = botAI->GetBot()->GetGUID().GetCounter();

    Reset(botAI);

    PlayerbotsDatabasePreparedStatement* deleteStatement =
        PlayerbotsDatabase.GetPreparedStatement(PLAYERBOTS_DEL_DB_STORE);
    deleteStatement->SetData(0, guid);
    PlayerbotsDatabase.Execute(deleteStatement);

    std::vector<std::string> data = botAI->GetAiObjectContext()->Save();
    for (std::vector<std::string>::iterator i = data.begin(); i != data.end(); ++i)
    {
        SaveValue(guid, "value", *i);
    }

    SaveValue(guid, "co", FormatStrategies("co", botAI->GetStrategies(BOT_STATE_COMBAT)));
    SaveValue(guid, "nc", FormatStrategies("nc", botAI->GetStrategies(BOT_STATE_NON_COMBAT)));
    SaveValue(guid, "dead", FormatStrategies("dead", botAI->GetStrategies(BOT_STATE_DEAD)));

    // XorWoW: always written for altbots, even empty, so Load knows the full lists above are not to be used
    if (botAI->KeepsStrategyCommands())
    {
        SaveValue(guid, COMMANDS_PREFIX + "co", botAI->FormatStrategyCommands(BOT_STATE_COMBAT));
        SaveValue(guid, COMMANDS_PREFIX + "nc", botAI->FormatStrategyCommands(BOT_STATE_NON_COMBAT));
        SaveValue(guid, COMMANDS_PREFIX + "dead", botAI->FormatStrategyCommands(BOT_STATE_DEAD));
    }
}

BotState PlayerbotRepository::StateForKey(std::string const& key)
{
    if (key == "co")
        return BOT_STATE_COMBAT;

    if (key == "nc")
        return BOT_STATE_NON_COMBAT;

    return BOT_STATE_DEAD;
}

std::string const PlayerbotRepository::FormatStrategies(std::string const /*type*/, std::vector<std::string> strategies)
{
    std::ostringstream out;
    for (std::vector<std::string>::iterator i = strategies.begin(); i != strategies.end(); ++i)
        out << "+" << (*i).c_str() << ",";

    std::string const res = out.str();
    return res.substr(0, res.size() - 1);
}

void PlayerbotRepository::Reset(PlayerbotAI* botAI)
{
    ObjectGuid::LowType guid = botAI->GetBot()->GetGUID().GetCounter();

    PlayerbotsDatabasePreparedStatement* stmt = PlayerbotsDatabase.GetPreparedStatement(PLAYERBOTS_DEL_DB_STORE);
    stmt->SetData(0, guid);
    PlayerbotsDatabase.Execute(stmt);
}

void PlayerbotRepository::SaveValue(uint32 guid, std::string const key, std::string const value)
{
    PlayerbotsDatabasePreparedStatement* stmt = PlayerbotsDatabase.GetPreparedStatement(PLAYERBOTS_INS_DB_STORE);
    stmt->SetData(0, guid);
    stmt->SetData(1, key);
    stmt->SetData(2, value);
    PlayerbotsDatabase.Execute(stmt);
}
