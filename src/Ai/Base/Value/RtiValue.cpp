/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RtiValue.h"
#include "Playerbots.h"

RtiValue::RtiValue(PlayerbotAI* botAI) : ManualSetValue<std::string>(botAI, "skull", "rti") {}

std::string const RtiValue::Save() { return value; }

bool RtiValue::Load(std::string const text)
{
    value = text;
    return true;
}

// XorWoW: the "raid marks" strategy gives every icon its own crowd control, so the per-bot CC icon of the class
// "cc" strategies is off unless set with "rti cc <icon>". "moon" was the old default, saved for every bot.
RtiCcValue::RtiCcValue(PlayerbotAI* botAI) : ManualSetValue<std::string>(botAI, "none", "rti cc") {}

std::string const RtiCcValue::Save() { return value == "none" ? "?" : value; }

bool RtiCcValue::Load(std::string const text)
{
    value = text == "moon" ? "none" : text;
    return true;
}
