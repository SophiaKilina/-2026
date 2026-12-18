#pragma once
#include "Reading.h"
#include <istream>
#include "KeysConfig.h"

class ReadingFromConsole : public Reading
{
private:
    const KeysConfig &cfg;
    std::istream &in;

public:
    ReadingFromConsole(const KeysConfig &config, std::istream &input);
    Command getCommand() override;
};
