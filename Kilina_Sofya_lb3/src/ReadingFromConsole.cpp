#include "ReadingFromConsole.h"
#include <iostream>
#include <limits>

ReadingFromConsole::ReadingFromConsole(const KeysConfig &config, std::istream &input)
    : cfg(config), in(input)
{
}

Command ReadingFromConsole::getCommand()
{
    char c;
    if (!(in >> c))
    {
        Command cmd;
        cmd.type = CommandType::QUIT;
        return cmd;
    }

    CommandType type = CommandType::NONE;
    if (!cfg.commandFor(c, type))
    {
        std::cout << "Unknown key: '" << c << "'" << std::endl;
        return Command();
    }

    Command cmd;
    cmd.type = type;

    if (type == CommandType::USE_ABILITY)
    {
        std::cout << "Ability index (0-based): ";
        if (!(in >> cmd.index))
        {
            if (in.eof())
            {
                cmd.type = CommandType::QUIT;
                return cmd;
            }
            in.clear();
            in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid ability index" << std::endl;
            cmd.type = CommandType::NONE;
            return cmd;
        }
        std::cout << "Target x y: ";
        if (!(in >> cmd.tx >> cmd.ty))
        {
            if (in.eof())
            {
                cmd.type = CommandType::QUIT;
                return cmd;
            }
            in.clear();
            in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid target coords" << std::endl;
            cmd.type = CommandType::NONE;
            return cmd;
        }
    }

    return cmd;
}