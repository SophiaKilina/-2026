#include "LevelGenerator.h"
#include <fstream>
#include <sstream>
#include <cstdlib>

FixedLevels::FixedLevels(const std::string& filename)
    :current(0),ok(false)
{
    std::ifstream in(filename);
    if (!in.is_open())
    {
        return;
    }
    std::string line;
    while (std::getline(in,line))
    {
        if (line.empty() || line[0]=='#')
        {
            continue;
        }
        std::istringstream ss(line);
        LevelSpec s;
        if (ss>>s.width>>s.height>>s.obstacles>>s.statusChance
               >>s.enemyCount>>s.enemyRankBonus>>s.factoryInterval)
        {
            specs.push_back(s);
        }
    }
    if (!specs.empty())
    {
        ok=true;
    }
}

LevelSpec RandomLevels::next()
{
    int level=current+1;
    current++;
    LevelSpec s;
    s.width=8+rand()%7;
    s.height=8+rand()%7;
    s.obstacles=8+level*2;
    s.statusChance=8+level*3;
    s.enemyCount= 1+level/2;
    s.enemyRankBonus=level - 1;
    s.factoryInterval=4;
    return s;
}

LevelSpec EndlessLevels::next()
{
    int level=current+1;
    current++;
    LevelSpec s;
    s.width=8+rand()%7;
    s.height=8+rand()%7;
    s.obstacles=8+level*2;
    s.statusChance=8+level*3;
    s.enemyCount= 1+level/2;
    s.enemyRankBonus=level - 1;
    s.factoryInterval=4;
    return s;
}