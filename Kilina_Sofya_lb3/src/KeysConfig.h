#pragma once
#include <map>
#include <string>
#include <vector>
#include "Command.h"

class KeysConfig
{
private:
    std::map<CommandType,char> keys;
    static std::string commandName(CommandType t);
    static CommandType commandFromName(const std::string&name);

public:
    KeysConfig();
    bool loadFromFile(const std::string&filename);
    char keyFor(CommandType t) const;
    bool commandFor(char key,CommandType&out) const;
    static const std::vector<CommandType>&mappedCommands();
};