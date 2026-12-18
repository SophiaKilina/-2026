#pragma once
#include <iostream>
#include <vector>
#include <memory>
#include "Field.h"
#include "Robot.h"
#include "Factory.h"
#include "Reading.h"
#include "Renderer.h"
#include "Command.h"
#include "IWorld.h"
#include "LevelSpec.h"
#include "SaveData.h"
static const int FIELD_SIZE = 12;
static const int OBSTACLE_COUNT = 10;
static const int FACTORY_INTERVAL = 4;
static const int SPAWN_ATTEMPTS = 200;
static const int ENEMY_COUNT = 1;
static const int ENEMY_SPAWN_MIN = 6;
static const int ENEMY_SPAWN_RANGE = 6;
static const int ENEMY_MAX_HEALTH = 15;
static const int ENEMY_ATTACK = 3;
static const int ENEMY_MAX_ENERGY = 8;
static const int ENEMY_SPEED = 2;
static const int ENEMY_RADIUS = 1;
static const int PLAYER_MAX_HEALTH = 30;
static const int PLAYER_ATTACK = 5;
static const int PLAYER_MAX_ENERGY = 10;
static const int PLAYER_SPEED = 3;
static const int PLAYER_RADIUS = 2;
enum class GameState
{
    PLAYING,
    WIN,
    LOSE,
    WAITING_RANK_CHOICE,
    QUIT
};
template <class LevelGen,class LoggerT>
class Game:public IWorld
{
private:
    std::unique_ptr<Field> field;
    std::unique_ptr<Robot> player;
    std::unique_ptr<Factory> factory;
    std::vector<Robot> enemies;
    LevelGen generator;
    LoggerT& logger;
    LevelSpec currentSpec;
    int levelNumber;
    bool running;
    bool win;
    bool lose;
    bool waitingRankChoice;
    void startNewGame();
    void buildLevel();
    void nextLevel();
    bool allEnemiesDead() const;
    void deleteLevel();
    Command playerTurn();
    void enemyTurn();
    void factoryTick();
    void giveEnergy();
    void removeDead();
public:
    explicit Game(LevelGen gen, LoggerT& log);
    ~Game();
    void startNewGame(int initialAbility);
    void processCommand(const Command &cmd);
    GameState getState() const;
    const Field &getField() const
    {
        return *field;
    }
    const Robot &getPlayer() const
    {
        return *player;
    }
    const std::vector<Robot> &getEnemies() const
    {
        return enemies;
    }
    const Factory *getFactory() const
    {
        return factory.get();
    }
    int getLevelNumber() const
    {
        return levelNumber;
    }
    std::vector<int> getAvailableAbilityTypes() const;
    Robot *findRobotAt(int x, int y) override;
    bool canPlaceRobotAt(int x, int y) override;
    std::vector<Robot *> findRobotsInRadius(int x, int y, int radius, Robot *except) override;
    SaveData makeSaveData() const;
    bool loadFrom(const SaveData& data);
private:
    bool moveRobot(Robot *robot, int dx, int dy);
    void applyCellStatus(Robot *robot, int x, int y);
    void abilityPhase();
    void enemyAbility(Robot &enemy);
    void chooseStartAbility();
    void rankUpChoice();
    void refreshVisibility();
    bool spawnEnemy(int x, int y, int radius, int rankBonus);
    void handleMove(int dx, int dy);
    void handleUseAbility(int idx, int tx, int ty);
    void handleEndTurn();
    void handleRestart();
    void handleChooseAbility(int idx);
    void handleImproveAbility(int idx);
    void continueEndTurnAfterRank();
};

template <class LevelGen,class LoggerT>
Game<LevelGen,LoggerT>::Game(LevelGen gen,LoggerT&log)
    :generator(gen),logger(log),levelNumber(0),
     running(false),win(false),lose(false),waitingRankChoice(false)
{
}

template <class LevelGen,class LoggerT>
Game<LevelGen,LoggerT>::~Game()
{
    deleteLevel();
}

template <class LevelGen,class LoggerT>
void Game<LevelGen,LoggerT>::deleteLevel()
{
    field.reset();
    factory.reset();
    enemies.clear();
}

template <class LevelGen,class LoggerT>
void Game<LevelGen, LoggerT>::startNewGame()
{
    player = std::make_unique<Robot>(0, 0, true, PLAYER_MAX_HEALTH, PLAYER_ATTACK,
                                     PLAYER_MAX_ENERGY, PLAYER_SPEED, PLAYER_RADIUS);
    chooseStartAbility();
}

template <class LevelGen,class LoggerT>
void Game<LevelGen,LoggerT>::buildLevel()
{
    field = std::make_unique<Field>(currentSpec.height, currentSpec.width);
    field->generate(currentSpec.obstacles, currentSpec.statusChance);
    int x1 = -1;
    int y1 = -1;
    for (int attempt = 0; attempt < SPAWN_ATTEMPTS && x1 < 0; attempt++)
    {
        int x2 = rand() % (field->getWidth() - 1);
        int y2 = rand() % (field->getHeight() - 1);
        bool ok = true;
        for (int y3 = 0; y3 <= 1 && ok; y3++)
        {
            for (int x3 = 0; x3 <= 1 && ok; x3++)
            {
                if (!field->getCell(x2 + x3, y2 + y3).isPassable())
                    ok = false;
                if (x2 + x3 < 3 && y2 + y3 < 3)
                    ok = false;
            }
        }
        if (ok)
        {
            x1 = x2;
            y1 = y2;
        }
    }
    if (x1 < 0)
    {
        x1 = field->getWidth() - 2;
        y1 = field->getHeight() - 2;
    }
    factory = std::make_unique<Factory>(x1, y1, currentSpec.factoryInterval);
    player->setPosition(0, 0);
    player->setEnergy(player->getMaxEnergy());
    player->clearStatuses();
    field->clearVisible();
    field->markVisible(0, 0, player->getRadius());
    enemies.clear();
    int created = 0;
    int attempts = 0;
    while (created < currentSpec.enemyCount && attempts < SPAWN_ATTEMPTS)
    {
        attempts++;
        int e1 = ENEMY_SPAWN_MIN + rand() % ENEMY_SPAWN_RANGE;
        int e2 = ENEMY_SPAWN_MIN + rand() % ENEMY_SPAWN_RANGE;
        if (spawnEnemy(e1, e2, 0, currentSpec.enemyRankBonus))
        {
            created++;
        }
    }
}

template <class LevelGen,class LoggerT>
void Game<LevelGen,LoggerT>::startNewGame(int initialAbility)
{
    logger.programInfo("Starting new game");
    player=std::make_unique<Robot>(0,0,true,PLAYER_MAX_HEALTH,PLAYER_ATTACK,
                                   PLAYER_MAX_ENERGY,PLAYER_SPEED,PLAYER_RADIUS);
    player->addAbility(::createAbilityByType(initialAbility));
    logger.gameInfo("Player created with ability type "+std::to_string(initialAbility));

    if(!generator.hasNext())
    {
        win=true;
        running=false;
        logger.programError("No levels available");
        return;
    }
    currentSpec=generator.next();
    levelNumber=1;
    buildLevel();
    logger.gameInfo("Level 1 started");

    running=true;
    win=false;
    lose=false;
    waitingRankChoice=false;
}

template <class LevelGen,class LoggerT>
void Game<LevelGen, LoggerT>::processCommand(const Command &cmd)
{
    if (win || lose)
        return;
    if (waitingRankChoice)
    {
        if (cmd.type == CommandType::CHOOSE_ABILITY)
            handleChooseAbility(cmd.index);
        else if (cmd.type == CommandType::IMPROVE_ABILITY)
            handleImproveAbility(cmd.index);
        return;
    }

    switch (cmd.type)
    {
    case CommandType::MOVE_UP:
        handleMove(0, -1);
        break;
    case CommandType::MOVE_DOWN:
        handleMove(0, 1);
        break;
    case CommandType::MOVE_LEFT:
        handleMove(-1, 0);
        break;
    case CommandType::MOVE_RIGHT:
        handleMove(1, 0);
        break;
    case CommandType::USE_ABILITY:
        handleUseAbility(cmd.index, cmd.tx, cmd.ty);
        break;
    case CommandType::END_TURN:
        handleEndTurn();
        break;
    case CommandType::RESTART:
        handleRestart();
        break;
    case CommandType::QUIT:
    case CommandType::MENU:
        running = false;
        break;
    default:
        break;
    }
}

template <class LevelGen,class LoggerT>
void Game<LevelGen,LoggerT>::handleMove(int dx,int dy)
{
    bool moved=moveRobot(player.get(),dx,dy);
    if(moved)
        logger.gameInfo("Player moved to ("+std::to_string(player->getX())+","
                        +std::to_string(player->getY())+")");
    else
        logger.gameError("Player movement failed");
    refreshVisibility();
}

template <class LevelGen,class LoggerT>
void Game<LevelGen,LoggerT>::handleUseAbility(int idx,int tx,int ty)
{
    if(idx<0||idx>=player->getAbilityCount())
    {
        logger.gameError("Invalid ability index "+std::to_string(idx));
        std::cout<<"Invalid ability index"<<std::endl;
        return;
    }
    if(player->hasOverload())
    {
        logger.gameError("Ability blocked by overload");
        std::cout<<"Overload! Ability blocked."<<std::endl;
        player->consumeOverload();
        return;
    }
    Ability&ab=player->getAbility(idx);
    if(player->getEnergy()<ab.getEnergyCost())
    {
        logger.gameError("Not enough energy for "+ab.getName());
        std::cout<<"Not enough energy"<<std::endl;
        return;
    }
    if(ab.use(*player,*this,tx,ty))
    {
        logger.gameInfo("Player used "+ab.getName()+" at ("+std::to_string(tx)+","
                        +std::to_string(ty)+")");
        refreshVisibility();
    }
    else
    {
        logger.gameError("Ability "+ab.getName()+" failed at target");
    }
}

template <class LevelGen,class LoggerT>
void Game<LevelGen,LoggerT>::handleEndTurn()
{
    logger.gameInfo("Player ended turn");
    player->tickStatuses();
    if (!player->isAlive())
    {
        lose=true;
        running=false;
        logger.gameInfo("Player died");
        return;
    }
    if (player->isJustRanked())
    {
        waitingRankChoice=true;
        logger.gameInfo("Player ranked up-waiting choice");
        return;
    }
    continueEndTurnAfterRank();
}

template <class LevelGen,class LoggerT>
void Game<LevelGen, LoggerT>::continueEndTurnAfterRank()
{
    enemyTurn();
    factoryTick();
    if (!player->isAlive())
    {
        lose = true;
        running = false;
        return;
    }
    giveEnergy();
    removeDead();
    if (allEnemiesDead())
    {
        nextLevel();
    }
}

template <class LevelGen,class LoggerT>
void Game<LevelGen, LoggerT>::enemyTurn()
{
    for (int i=0;i<(int)enemies.size();i++)
    {
        if (!enemies[i].isAlive()) continue;
        int ex=enemies[i].getX();
        int ey=enemies[i].getY();
        int px=player->getX();
        int py=player->getY();
        int dx=0;
        int dy=0;
        if (std::abs(px-ex)>std::abs(py-ey))
            dx=(px>ex)?1:-1;
        else
            dy=(py>ey)?1:-1;
        moveRobot(&enemies[i],dx,dy);
        if (enemies[i].isAlive())
            enemyAbility(enemies[i]);
        enemies[i].tickStatuses();
    }
}

template <class LevelGen, class LoggerT>
void Game<LevelGen,LoggerT>::handleRestart()
{
    buildLevel();
}

template <class LevelGen,class LoggerT>
void Game<LevelGen,LoggerT>::handleChooseAbility(int idx)
{
    if (idx<0||idx>=ABILITY_COUNT)
    {
        waitingRankChoice=false;
        continueEndTurnAfterRank();
        return;
    }
    if (!player->hasAbilityType(idx))
    {
        player->addAbility(createAbilityByType(idx));
        logger.gameInfo("Player learned new ability type "+std::to_string(idx));
    }
    player->clearJustRanked();
    waitingRankChoice=false;
    continueEndTurnAfterRank();
}

template <class LevelGen,class LoggerT>
void Game<LevelGen,LoggerT>::handleImproveAbility(int idx)
{
    if(idx>=0&&idx<player->getAbilityCount())
    {
        player->getAbility(idx).upgrade();
        logger.gameInfo("Player improved ability "+player->getAbility(idx).getName());
    }
    player->clearJustRanked();
    waitingRankChoice=false;
    continueEndTurnAfterRank();
}

template <class LevelGen,class LoggerT>
std::vector<int> Game<LevelGen,LoggerT>::getAvailableAbilityTypes() const
{
    std::vector<int> avail;
    for (int t = 0; t < ABILITY_COUNT; t++)
    {
        if (!player->hasAbilityType(t))
            avail.push_back(t);
    }
    return avail;
}

template <class LevelGen,class LoggerT>
GameState Game<LevelGen, LoggerT>::getState() const
{
    if (win)
        return GameState::WIN;
    if (lose)
        return GameState::LOSE;
    if (waitingRankChoice)
        return GameState::WAITING_RANK_CHOICE;
    if (!running)
        return GameState::QUIT;
    return GameState::PLAYING;
}

template <class LevelGen,class LoggerT>
bool Game<LevelGen, LoggerT>::allEnemiesDead() const
{
    for (int i = 0; i < (int)enemies.size(); i++)
    {
        if (enemies[i].isAlive())
        {
            return false;
        }
    }
    return true;
}

template <class LevelGen,class LoggerT>
void Game<LevelGen,LoggerT>::enemyAbility(Robot &enemy)
{
    if (!enemy.isAlive())
    {
        return;
    }
    if (enemy.hasOverload())
    {
        enemy.consumeOverload();
        return;
    }
    if (enemy.getAbilityCount() == 0)
    {
        return;
    }
    Ability &ab = enemy.getAbility(0);
    if (enemy.getEnergy() < ab.getEnergyCost())
    {
        return;
    }
    if (ab.getType() == AB_HEAL)
    {
        if (enemy.getHealth() * 2 < enemy.getMaxHealth())
        {
            if (ab.use(enemy, *this, 0, 0))
            {
                std::cout << "enemy was healed!" << std::endl;
            }
        }
    }
    else
    {
        int px = player->getX();
        int py = player->getY();
        int dxNow = std::abs(px - enemy.getX());
        int dyNow = std::abs(py - enemy.getY());
        if (dxNow > 3 || dyNow > 3)
        {
            for (int attempt = 0; attempt < 10; attempt++)
            {
                int tx = enemy.getX() + rand() % 11 - 5;
                int ty = enemy.getY() + rand() % 11 - 5;
                if (std::abs(tx - px) < dxNow || std::abs(ty - py) < dyNow)
                {
                    if (ab.use(enemy, *this, tx, ty))
                    {
                        std::cout << "enemy was teleported!" << std::endl;
                        break;
                    }
                }
            }
        }
    }
}

template <class LevelGen,class LoggerT>
void Game<LevelGen,LoggerT>::nextLevel()
{
    if (!generator.hasNext())
    {
        win=true;
        running=false;
        logger.programInfo("All levels completed-player wins");
        return;
    }
    currentSpec=generator.next();
    levelNumber++;
    logger.gameInfo("Level "+std::to_string(levelNumber)+" started");
    buildLevel();
}

template <class LevelGen,class LoggerT>
void Game<LevelGen,LoggerT>::factoryTick()
{
    if (!factory->tick())
        return;
    spawnEnemy(factory->getX(), factory->getY(), 2, currentSpec.enemyRankBonus);
}

template <class LevelGen,class LoggerT>
bool Game<LevelGen, LoggerT>::canPlaceRobotAt(int x, int y)
{
    if (!field->inside(x, y))
        return false;
    if (!field->getCell(x, y).isPassable())
        return false;
    if (factory->occupies(x, y))
        return false;
    if (findRobotAt(x, y) != nullptr)
        return false;
    return true;
}

template <class LevelGen,class LoggerT>
bool Game<LevelGen, LoggerT>::spawnEnemy(int x, int y, int radius, int rankBonus)
{
    for (int dy = -radius; dy <= radius; dy++)
    {
        for (int dx = -radius; dx <= radius; dx++)
        {
            int nx = x + dx, ny = y + dy;
            if (!canPlaceRobotAt(nx, ny))
                continue;
            enemies.push_back(Robot(nx, ny, false, ENEMY_MAX_HEALTH,
                                    ENEMY_ATTACK, ENEMY_MAX_ENERGY,
                                    ENEMY_SPEED, ENEMY_RADIUS));
            enemies.back().applyRankBonus(rankBonus);
            if (rand() % 2 == 0)
                enemies.back().addAbility(std::make_unique<HealAbility>());
            else
                enemies.back().addAbility(std::make_unique<TeleportAbility>());
            return true;
        }
    }
    return false;
}

template <class LevelGen,class LoggerT>
void Game<LevelGen, LoggerT>::giveEnergy()
{
    player->restoreEnergy(1);
    for (int i = 0; i < (int)enemies.size(); i++)
        if (enemies[i].isAlive())
            enemies[i].restoreEnergy(1);
}

template <class LevelGen,class LoggerT>
void Game<LevelGen, LoggerT>::removeDead()
{
    int i = 0;
    while (i < (int)enemies.size())
    {
        if (!enemies[i].isAlive())
            enemies.erase(enemies.begin() + i);
        else
            i++;
    }
}

template <class LevelGen,class LoggerT>
bool Game<LevelGen, LoggerT>::moveRobot(Robot *robot, int dx, int dy)
{
    if (!robot->canMove())
    {
        std::cout << "The robot is slow and cannot move!" << std::endl;
        return false;
    }
    int stepsLeft = robot->getSpeed();
    int nx = robot->getX(), ny = robot->getY();
    while (stepsLeft > 0)
    {
        nx += dx;
        ny += dy;
        if (!field->inside(nx, ny))
            break;
        if (!field->getCell(nx, ny).isPassable())
            break;
        if (factory->occupies(nx, ny))
            break;
        Robot *occupant = findRobotAt(nx, ny);
        if (occupant != nullptr)
        {
            if (occupant->getIsAlly() != robot->getIsAlly())
                robot->interact(*occupant);
            break;
        }
        stepsLeft -= field->getCell(nx, ny).getStepCost();
        if (stepsLeft < 0)
            break;
        if (robot->getEnergy() <= 0)
            break;
        robot->spendEnergy(1);
        robot->setPosition(nx, ny);
        applyCellStatus(robot, nx, ny);
    }
    return true;
}

template <class LevelGen,class LoggerT>
Robot *Game<LevelGen, LoggerT>::findRobotAt(int x, int y)
{
    if (player->isAlive() && player->getX() == x && player->getY() == y)
    {
        return player.get();
    }
    for (int i = 0; i < (int)enemies.size(); i++)
        if (enemies[i].isAlive() && enemies[i].getX() == x && enemies[i].getY() == y)
        {
            return &enemies[i];
        }
    return nullptr;
}

template <class LevelGen,class LoggerT>
std::vector<Robot *> Game<LevelGen,LoggerT>::findRobotsInRadius(int x, int y, int radius, Robot *except)
{
    std::vector<Robot *> result;
    if (player.get() != except && player->isAlive() &&
        std::abs(player->getX() - x) <= radius && std::abs(player->getY() - y) <= radius)
        result.push_back(player.get());
    for (int i = 0; i < (int)enemies.size(); i++)
    {
        if (&enemies[i] == except || !enemies[i].isAlive())
            continue;
        if (std::abs(enemies[i].getX() - x) <= radius &&
            std::abs(enemies[i].getY() - y) <= radius)
            result.push_back(&enemies[i]);
    }
    return result;
}

template <class LevelGen,class LoggerT>
void Game<LevelGen, LoggerT>::applyCellStatus(Robot *robot, int x, int y)
{
    Cell &cell = field->getCell(x, y);
    std::vector<int> types = cell.getStatusTypes();
    if (types.empty())
        return;
    for (int i = 0; i < (int)types.size(); i++)
    {
        std::unique_ptr<Status> st = createStatus(types[i]);
        if (st)
        {
            std::cout << "Robot gets status: " << st->getName() << std::endl;
            robot->addStatus(std::move(st));
        }
    }
    cell.takeRandomStatus();
}

template <class LevelGen,class LoggerT>
void Game<LevelGen, LoggerT>::refreshVisibility()
{
    field->clearVisible();
    field->markVisible(player->getX(), player->getY(), player->getRadius());
}

template <class LevelGen,class LoggerT>
SaveData Game<LevelGen, LoggerT>::makeSaveData() const
{
    SaveData d;

    d.generatorType=generator.typeId();
    d.totalLevels=generator.totalLevels();
    d.levelNumber=levelNumber;

    d.specWidth=currentSpec.width;
    d.specHeight=currentSpec.height;
    d.specObstacles=currentSpec.obstacles;
    d.specStatusChance=currentSpec.statusChance;
    d.specEnemyCount=currentSpec.enemyCount;
    d.specEnemyRankBonus=currentSpec.enemyRankBonus;
    d.specFactoryInterval=currentSpec.factoryInterval;

    d.factory.x=factory->getX();
    d.factory.y=factory->getY();
    d.factory.interval=factory->getInterval();

    d.player.x=player->getX();
    d.player.y=player->getY();
    d.player.health=player->getHealth();
    d.player.maxHealth=player->getMaxHealth();
    d.player.attack=player->getAttack();
    d.player.energy=player->getEnergy();
    d.player.maxEnergy=player->getMaxEnergy();
    d.player.exp=player->getExp();
    d.player.expToRank=player->getExpToRank();
    d.player.speed=player->getSpeed();
    d.player.radius=player->getRadius();
    d.player.slowTurns=player->getSlowTurns();
    d.player.slowFresh=player->getSlowFresh()?1:0;
    d.player.burnTurns=player->getBurnTurns();
    d.player.burnDamage=player->getBurnDamage();
    d.player.shield=player->getShield();
    d.player.overloadCount=player->getOverload();
    d.player.justRanked=player->isJustRanked()?1:0;
    for(int i=0;i<player->getAbilityCount();i++)
    {
        AbilityData a;
        a.type=player->getAbility(i).getType();
        a.level=player->getAbility(i).getLevel();
        d.player.abilities.push_back(a);
    }

    for(size_t i=0;i<enemies.size();i++)
    {
        const Robot&e=enemies[i];
        RobotData r;
        r.x=e.getX(); r.y=e.getY();
        r.health=e.getHealth(); r.maxHealth=e.getMaxHealth();
        r.attack=e.getAttack();
        r.energy=e.getEnergy(); r.maxEnergy=e.getMaxEnergy();
        r.exp=e.getExp(); r.expToRank=e.getExpToRank();
        r.speed=e.getSpeed(); r.radius=e.getRadius();
        r.slowTurns=e.getSlowTurns();
        r.slowFresh=e.getSlowFresh()?1:0;
        r.burnTurns=e.getBurnTurns();
        r.burnDamage=e.getBurnDamage();
        r.shield=e.getShield();
        r.overloadCount=e.getOverload();
        r.justRanked=0;
        for(int k=0;k<e.getAbilityCount();k++)
        {
            AbilityData a;
            a.type=e.getAbility(k).getType();
            a.level=e.getAbility(k).getLevel();
            r.abilities.push_back(a);
        }
        d.enemies.push_back(r);
    }

    d.fieldWidth=field->getWidth();
    d.fieldHeight=field->getHeight();
    for(int y=0;y<d.fieldHeight;y++)
    {
        for(int x=0;x<d.fieldWidth;x++)
        {
            const Cell&c=field->getCell(x,y);
            CellData cd;
            cd.passable=c.isPassable()?1:0;
            cd.stepCost=c.getStepCost();
            cd.statuses=c.getStatusTypes();
            d.cells.push_back(cd);
        }
    }

    return d;
}

template <class LevelGen,class LoggerT>
bool Game<LevelGen,LoggerT>::loadFrom(const SaveData&data)
{
    auto newField=std::make_unique<Field>(data.fieldHeight,data.fieldWidth);
    for(int y=0;y<data.fieldHeight;y++)
    {
        for(int x=0;x<data.fieldWidth;x++)
        {
            const CellData&c=data.cells[y*data.fieldWidth+x];
            Cell&cell=newField->getCell(x,y);
            cell.setPassable(c.passable==1);
            cell.setStepCost(c.stepCost);
            for(size_t k=0;k<c.statuses.size();k++)
                cell.addStatusType(c.statuses[k]);
        }

    }

    auto newFactory=std::make_unique<Factory>(data.factory.x,data.factory.y,data.factory.interval);

    auto newPlayer=std::make_unique<Robot>(
        data.player.x,data.player.y,true,
        data.player.maxHealth,data.player.attack,
        data.player.maxEnergy,data.player.speed,data.player.radius);
    newPlayer->setHealth(data.player.health);
    newPlayer->setEnergy(data.player.energy);
    newPlayer->restoreExp(data.player.exp,data.player.expToRank);
    newPlayer->restoreStatuses(
        data.player.slowTurns,data.player.slowFresh!=0,
        data.player.burnTurns,data.player.burnDamage,
        data.player.shield,data.player.overloadCount);
    newPlayer->setJustRanked(data.player.justRanked!=0);
    for(size_t i=0;i<data.player.abilities.size();i++)
    {
        auto ab=createAbilityByType(data.player.abilities[i].type,data.player.abilities[i].level);
        if(ab) newPlayer->addAbility(std::move(ab));
    }

    std::vector<Robot> newEnemies;
    for(size_t i=0;i<data.enemies.size();i++)
    {
        const RobotData&e=data.enemies[i];
        newEnemies.emplace_back(e.x,e.y,false,
                                e.maxHealth,e.attack,
                                e.maxEnergy,e.speed,e.radius);
        Robot&r=newEnemies.back();
        r.setHealth(e.health);
        r.setEnergy(e.energy);
        r.restoreExp(e.exp,e.expToRank);
        r.restoreStatuses(e.slowTurns,e.slowFresh!=0,
                          e.burnTurns,e.burnDamage,
                          e.shield,e.overloadCount);
        for(size_t k=0;k<e.abilities.size();k++)
        {
            auto ab=createAbilityByType(e.abilities[k].type,e.abilities[k].level);
            if(ab) r.addAbility(std::move(ab));
        }
    }

    field=std::move(newField);
    factory=std::move(newFactory);
    player=std::move(newPlayer);
    enemies=std::move(newEnemies);

    currentSpec.width=data.specWidth;
    currentSpec.height=data.specHeight;
    currentSpec.obstacles=data.specObstacles;
    currentSpec.statusChance=data.specStatusChance;
    currentSpec.enemyCount=data.specEnemyCount;
    currentSpec.enemyRankBonus=data.specEnemyRankBonus;
    currentSpec.factoryInterval=data.specFactoryInterval;

    levelNumber=data.levelNumber;
    generator.resetTo(data.levelNumber);

    running=true;
    win=false;
    lose=false;
    waitingRankChoice=false;

    refreshVisibility();
    logger.programInfo("Game loaded,level "+std::to_string(data.levelNumber));
    return true;
}