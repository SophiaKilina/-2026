#pragma once
#include "Command.h"

class Reading
{
public:
    virtual ~Reading(){}
    virtual Command getCommand() = 0;
};