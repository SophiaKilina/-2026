#pragma once
#include <vector>

class Cell
{
private:
    bool passable;
    bool visible;
    bool explored;
    int stepCost;
    std::vector<int> statusTypes;
public:
    Cell(bool passable = true, int stepCost = 1);
    bool isPassable() const;
    bool isVisible() const;
    bool isExplored() const;
    int getStepCost() const;
    void setPassable(bool val);
    void setVisible(bool val);
    void setExplored(bool val);
    void setStepCost(int val);
    void addStatusType(int type);
    std::vector<int> getStatusTypes() const;
    int takeRandomStatus();
};