#pragma once
#include <vector>
#include <string>

struct AbilityData
{
    int type;
    int level;
};

struct RobotData
{
    int x,y;
    int health,maxHealth,attack;
    int energy,maxEnergy;
    int exp,expToRank;
    int speed,radius;
    int slowTurns;
    int slowFresh;
    int burnTurns,burnDamage;
    int shield,overloadCount;
    int justRanked;
    std::vector<AbilityData> abilities;
};

struct CellData
{
    int passable;
    int stepCost;
    std::vector<int> statuses;
};

struct FactoryData
{
    int x,y,interval;
};

struct SaveData
{
    int generatorType;
    int totalLevels;
    int levelNumber;

    int specWidth,specHeight,specObstacles,specStatusChance;
    int specEnemyCount,specEnemyRankBonus,specFactoryInterval;

    FactoryData factory;
    RobotData player;
    std::vector<RobotData> enemies;

    int fieldWidth,fieldHeight;
    std::vector<CellData> cells;
};