#pragma once
#include <vector>

class Robot;

class IWorld
{
public:
    virtual ~IWorld(){}
    virtual Robot* findRobotAt(int x,int y)=0;
    virtual bool canPlaceRobotAt(int x,int y)=0;
    virtual std::vector<Robot*> findRobotsInRadius(int x,int y,int radius,Robot* except)=0;
};