#pragma once
#include <string>
#include <istream>
#include <ostream>
#include "SaveData.h"

class SaveManager
{
public:
    static bool save(const SaveData&data,const std::string&filename);
    static bool load(const std::string&filename,SaveData&out);

private:
    static void writeRobot(std::ostream&out,const RobotData&r);
    static bool readRobot(std::istream&in,RobotData&r);
};