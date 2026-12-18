#include "Cell.h"
#include "Status.h"
#include <cstdlib>


Cell::Cell(bool passable, int stepCost) : passable(passable),
visible(false), explored(false), stepCost(1)
{
    setStepCost(stepCost);
}

bool Cell::isPassable() const
{
    return passable;
}

bool Cell::isVisible() const
{
    return visible;
}

bool Cell::isExplored() const
{
    return explored;
}

int Cell::getStepCost() const
{
    return stepCost;
}

void Cell::setPassable(bool fl)
{
    passable = fl;
}

void Cell::setVisible(bool fl)
{
    visible = fl;
}

void Cell::setExplored(bool fl)
{
    explored = fl;
}

void Cell::setStepCost(int val)
{
    if (val < 1)
    {
        stepCost = 1;
    }
    else
    {
        stepCost = val;
    }
}

void Cell::addStatusType(int type)
{
    if (type != ST_NONE && (int)statusTypes.size() < 2)
    {
        statusTypes.push_back(type);
    }
}

std::vector<int> Cell::getStatusTypes() const
{
    return statusTypes;
}

int Cell::takeRandomStatus()
{
    if (statusTypes.empty())
    {
        return ST_NONE;
    }
    int i = rand() % (int)statusTypes.size();
    int type = statusTypes[i];
    statusTypes.erase(statusTypes.begin() + i);
    return type;
}