#include "SaveManager.h"
#include <fstream>

void SaveManager::writeRobot(std::ostream&out,const RobotData&r)
{
    out<<r.x<<' '<<r.y<<' '
       <<r.health<<' '<<r.maxHealth<<' '<<r.attack<<' '
       <<r.energy<<' '<<r.maxEnergy<<' '
       <<r.exp<<' '<<r.expToRank<<' '
       <<r.speed<<' '<<r.radius<<' '
       <<r.slowTurns<<' '<<r.slowFresh<<' '
       <<r.burnTurns<<' '<<r.burnDamage<<' '
       <<r.shield<<' '<<r.overloadCount<<' '
       <<r.justRanked<<'\n';
    out<<r.abilities.size()<<'\n';
    for(size_t i=0;i<r.abilities.size();i++)
        out<<r.abilities[i].type<<' '<<r.abilities[i].level<<'\n';
}

bool SaveManager::readRobot(std::istream&in,RobotData&r)
{
    int n;
    if(!(in>>r.x>>r.y
           >>r.health>>r.maxHealth>>r.attack
           >>r.energy>>r.maxEnergy
           >>r.exp>>r.expToRank
           >>r.speed>>r.radius
           >>r.slowTurns>>r.slowFresh
           >>r.burnTurns>>r.burnDamage
           >>r.shield>>r.overloadCount
           >>r.justRanked>>n))
        return false;

    r.abilities.clear();
    for(int i=0;i<n;i++)
    {
        AbilityData a;
        if(!(in>>a.type>>a.level)) return false;
        r.abilities.push_back(a);
    }
    return true;
}

bool SaveManager::save(const SaveData&data,const std::string&filename)
{
    std::ofstream out(filename);
    if(!out.is_open()) return false;

    out<<"SAVE1\n";
    out<<data.generatorType<<' '<<data.totalLevels<<' '<<data.levelNumber<<'\n';
    out<<data.specWidth<<' '<<data.specHeight<<' '<<data.specObstacles<<' '
       <<data.specStatusChance<<' '<<data.specEnemyCount<<' '
       <<data.specEnemyRankBonus<<' '<<data.specFactoryInterval<<'\n';
    out<<data.factory.x<<' '<<data.factory.y<<' '<<data.factory.interval<<'\n';
    writeRobot(out,data.player);
    out<<data.enemies.size()<<'\n';
    for(size_t i=0;i<data.enemies.size();i++)
        writeRobot(out,data.enemies[i]);
    out<<data.fieldWidth<<' '<<data.fieldHeight<<'\n';
    for(size_t i=0;i<data.cells.size();i++)
    {
        const CellData&c=data.cells[i];
        out<<c.passable<<' '<<c.stepCost<<' '<<c.statuses.size();
        for(size_t j=0;j<c.statuses.size();j++) out<<' '<<c.statuses[j];
        out<<'\n';
    }
    out<<"END\n";
    return true;
}

bool SaveManager::load(const std::string&filename,SaveData&out)
{
    std::ifstream in(filename);
    if(!in.is_open()) return false;

    std::string head;
    if(!(in>>head)||head!="SAVE1") return false;

    SaveData tmp;

    if(!(in>>tmp.generatorType>>tmp.totalLevels>>tmp.levelNumber)) return false;

    if(!(in>>tmp.specWidth>>tmp.specHeight>>tmp.specObstacles
           >>tmp.specStatusChance>>tmp.specEnemyCount
           >>tmp.specEnemyRankBonus>>tmp.specFactoryInterval)) return false;

    if(!(in>>tmp.factory.x>>tmp.factory.y>>tmp.factory.interval)) return false;

    if(!readRobot(in,tmp.player)) return false;

    int enemyCount;
    if(!(in>>enemyCount)) return false;
    if(enemyCount<0) return false;
    tmp.enemies.clear();
    for(int i=0;i<enemyCount;i++)
    {
        RobotData e;
        if(!readRobot(in,e)) return false;
        tmp.enemies.push_back(e);
    }

    if(!(in>>tmp.fieldWidth>>tmp.fieldHeight)) return false;

    int totalCells=tmp.fieldWidth*tmp.fieldHeight;
    tmp.cells.resize(totalCells);
    for(int i=0;i<totalCells;i++)
    {
        CellData c;
        int sc;
        if(!(in>>c.passable>>c.stepCost>>sc)) return false;
        for(int j=0;j<sc;j++)
        {
            int st;
            if(!(in>>st)) return false;
            c.statuses.push_back(st);
        }
        tmp.cells[i]=c;
    }

    std::string end;
    if(!(in>>end)||end!="END") return false;

    out=std::move(tmp);
    return true;
}