#include "KeysConfig.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <set>

std::string KeysConfig::commandName(CommandType t)
{
    switch(t)
    {
    case CommandType::MOVE_UP:    return "MOVE_UP";
    case CommandType::MOVE_DOWN:  return "MOVE_DOWN";
    case CommandType::MOVE_LEFT:  return "MOVE_LEFT";
    case CommandType::MOVE_RIGHT: return "MOVE_RIGHT";
    case CommandType::USE_ABILITY:return "USE_ABILITY";
    case CommandType::END_TURN:   return "END_TURN";
    case CommandType::SAVE: return "SAVE";
    case CommandType::LOAD: return "LOAD";
    case CommandType::RESTART:    return "RESTART";
    case CommandType::MENU:       return "MENU";
    case CommandType::QUIT:       return "QUIT";
    default:return "";
    }
}

CommandType KeysConfig::commandFromName(const std::string&name)
{
    if(name=="MOVE_UP")    return CommandType::MOVE_UP;
    if(name=="MOVE_DOWN")  return CommandType::MOVE_DOWN;
    if(name=="MOVE_LEFT")  return CommandType::MOVE_LEFT;
    if(name=="MOVE_RIGHT") return CommandType::MOVE_RIGHT;
    if(name=="USE_ABILITY")return CommandType::USE_ABILITY;
    if(name=="END_TURN")   return CommandType::END_TURN;
    if(name=="SAVE") return CommandType::SAVE;
    if(name=="LOAD") return CommandType::LOAD;
    if(name=="RESTART")    return CommandType::RESTART;
    if(name=="MENU")       return CommandType::MENU;
    if(name=="QUIT")       return CommandType::QUIT;
    return CommandType::NONE;
}

const std::vector<CommandType>&KeysConfig::mappedCommands()
{
    static const std::vector<CommandType> cmds={
        CommandType::MOVE_UP,CommandType::MOVE_DOWN,
        CommandType::MOVE_LEFT,CommandType::MOVE_RIGHT,
        CommandType::USE_ABILITY,CommandType::END_TURN,
        CommandType::RESTART,CommandType::MENU,CommandType::QUIT
    };
    return cmds;
}

KeysConfig::KeysConfig()
{
    keys[CommandType::MOVE_UP]    ='w';
    keys[CommandType::MOVE_DOWN]  ='s';
    keys[CommandType::MOVE_LEFT]  ='a';
    keys[CommandType::MOVE_RIGHT] ='d';
    keys[CommandType::USE_ABILITY]='1';
    keys[CommandType::END_TURN]   ='3';
    keys[CommandType::SAVE]       ='v';
    keys[CommandType::LOAD]       ='l';
    keys[CommandType::RESTART]    ='r';
    keys[CommandType::MENU]       ='m';
    keys[CommandType::QUIT]       ='q';
}

bool KeysConfig::loadFromFile(const std::string&filename)
{
    std::ifstream in(filename);
    if(!in.is_open())
    {
        std::cerr<<"keys file not found,default keys used"<<std::endl;
        return false;
    }

    std::map<CommandType,char> tempKeys;
    std::set<char> usedKeys;       
    std::set<CommandType> seen;  

    std::string line;
    while(std::getline(in,line))
    {
        if(line.empty() || line[0] == '#') 
            continue;

        std::istringstream ss(line);
        std::string name,keyStr;
        if(!(ss >> name >> keyStr)||keyStr.size()!=1)
        {
            std::cerr<<"bad line in keys file,default keys used"<<std::endl;
            return false;
        }

        CommandType cmd=commandFromName(name);
        if(cmd==CommandType::NONE)
        {
            std::cerr<<"unknown command '" << name <<"',default keys used"<<std::endl;
            return false;
        }
        if(seen.count(cmd))
        {
            std::cerr <<"command '"<< name <<"' mapped twice,default keys used"<<std::endl;
            return false;
        }
        seen.insert(cmd);

        char key = keyStr[0];
        if(usedKeys.count(key))
        {
            std::cerr<<"key '"<<key<<"' assigned twice,default keys used"<<std::endl;
            return false;
        }
        usedKeys.insert(key);
        tempKeys[cmd]=key;
    }

    for(CommandType cmd:mappedCommands())
    {
        if(!tempKeys.count(cmd))
        {
            std::cerr<<"command '"<<commandName(cmd)
                     <<"' not assigned,default keys used"<<std::endl;
            return false;
        }
    }

    keys=tempKeys;
    return true;
}

char KeysConfig::keyFor(CommandType t) const
{
    auto it=keys.find(t);
    return it !=keys.end()?it->second:0;
}

bool KeysConfig::commandFor(char key,CommandType&out) const
{
    for(const auto&p:keys)
    {
        if(p.second == key)
        {
            out=p.first;
            return true;
        }
    }
    return false;
}