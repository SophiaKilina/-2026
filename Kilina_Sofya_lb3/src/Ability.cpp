#include "Ability.h"
#include "Robot.h"
#include "Status.h"
#include "IWorld.h"
#include <iostream>
#include <cstdlib>

static const int CIRCLE_COST=4;
static const int CIRCLE_RADIUS=1;
static const int RANGED_COST=3;
static const int RANGED_RADIUS=3;
static const int RANGED_DAMAGE_UP=2;
static const int HEAL_COST=5;
static const int HEAL_AMOUNT=10;
static const int HEAL_UP=3;
static const int TELEPORT_COST=6;
static const int TELEPORT_RADIUS=5;
static const int BURN_TURNS=3;
static const int EXP_FOR_KILL=5;

CircleStrikeAbility::CircleStrikeAbility() 
{
}

std::string CircleStrikeAbility::getName() const
{
    return "Strike around";
}

int CircleStrikeAbility::getType() const
{
    return AB_CIRCLE_STRIKE;
}

int CircleStrikeAbility::getEnergyCost() const
{
    return CIRCLE_COST;
}

void CircleStrikeAbility::upgrade()
{
    level++;
}

bool CircleStrikeAbility::use(Robot& user,IWorld& world , int, int)
{
    if (user.getEnergy() < CIRCLE_COST)
    {
        std::cout << "There isn’t enough energy for the strike around" << std::endl;
        return false;
    }
    int radius=CIRCLE_RADIUS+(level-1);
    std::vector<Robot*> targets=world.findRobotsInRadius(user.getX(), user.getY(), radius, &user);
    if (targets.empty())
    {
        std::cout << "There’s no one within striking distance" << std::endl;
        return false;
    }
    user.spendEnergy(CIRCLE_COST);
    int hits=0;
    for (int i=0; i<(int)targets.size(); i++)
    {
        targets[i]->takeDamage(user.getAttack());
        targets[i]->addStatus(std::make_unique<OverloadStatus>());
        hits++;
        if (!targets[i]->isAlive())
        {
            user.gainExp(EXP_FOR_KILL);
        }
    }
    std::cout << "Strike from all sides: robots are affected: " << hits << std::endl;
    return true;
}

RangedStrikeAbility::RangedStrikeAbility()
{
}

std::string RangedStrikeAbility::getName() const
{
    return "Long strike";
}

int RangedStrikeAbility::getType() const
{
    return AB_RANGED_STRIKE;
}

int RangedStrikeAbility::getEnergyCost() const
{
    return RANGED_COST;
}

void RangedStrikeAbility::upgrade()
{
    level++;
}

bool RangedStrikeAbility::use(Robot& user,IWorld& world, int tx, int ty)
{
    if (user.getEnergy()<RANGED_COST)
    {
        std::cout << "Not enough energy for a long-range strike" << std::endl;
        return false;
    }
    Robot* target = world.findRobotAt(tx, ty);
    if (target==nullptr)
    {
        std::cout << "There is no robot in this cell" << std::endl;
        return false;
    }
    if (target == &user || target->getIsAlly()==user.getIsAlly())
    {
        std::cout << "You can't hit an ally" << std::endl;
        return false;
    }
    int dx=tx-user.getX();
    int dy=ty-user.getY();
    if (std::abs(dx)>RANGED_RADIUS || std::abs(dy)>RANGED_RADIUS)
    {
        std::cout << "The goal is too far away" << std::endl;
        return false;
    }
    user.spendEnergy(RANGED_COST);
    int damage=user.getAttack()+RANGED_DAMAGE_UP*(level-1);
    target->takeDamage(damage);
    target->addStatus(std::make_unique<BurnStatus>(BURN_TURNS)); 
    std::cout << "Long strike: damage + burning" << std::endl;
    if (!target->isAlive())
    {
        user.gainExp(EXP_FOR_KILL);
    }
    return true;
}

HealAbility::HealAbility() 
{
}

std::string HealAbility::getName() const
{
    return "Healing";
}

int HealAbility::getType() const
{
    return AB_HEAL;
}

int HealAbility::getEnergyCost() const
{
    return HEAL_COST;
}

void HealAbility::upgrade()
{
    level++;
}

bool HealAbility::use(Robot& user, IWorld&, int, int)
{
    if (user.getEnergy()<HEAL_COST)
    {
        std::cout << "There isn’t enough energy for healing" << std::endl;
        return false;
    }
    user.spendEnergy(HEAL_COST);
    int heal=HEAL_AMOUNT+HEAL_UP*(level-1);
    int newHealth=user.getHealth()+heal;
    if (newHealth>user.getMaxHealth())
    {
        int shield=newHealth-user.getMaxHealth();
        user.addStatus(std::make_unique<ShieldStatus>(shield));
        std::cout << "Healing: health to maximum, shield " << shield << std::endl;
        user.setHealth(user.getMaxHealth());
    }
    else
    {
        user.setHealth(newHealth);
        std::cout << "Healing: +" << heal << " HP" << std::endl;
    }
    return true;
}

TeleportAbility::TeleportAbility() 
{
}

std::string TeleportAbility::getName() const
{
    return "teleportation";
}

int TeleportAbility::getType() const
{
    return AB_TELEPORT;
}

int TeleportAbility::getEnergyCost() const
{
    int cost=TELEPORT_COST-(level-1);
    return cost < 1 ? 1 : cost;
}

void TeleportAbility::upgrade()
{
    level++;
}

bool TeleportAbility::use(Robot& user, IWorld& world, int tx, int ty)
{
    int cost=getEnergyCost();
    if (user.getEnergy()<cost)
    {
        std::cout << "There isn’t enough energy for teleportation" << std::endl;
        return false;
    }
    int dx=tx-user.getX();
    int dy=ty-user.getY();
    if (std::abs(dx)>TELEPORT_RADIUS || std::abs(dy)>TELEPORT_RADIUS)
    {
        std::cout << "It’s too far to teleport" << std::endl;
        return false;
    }
    if (!world.canPlaceRobotAt(tx, ty))
    {
        std::cout << "The cell is occupied or impassable." << std::endl;
        return false;
    }
    user.spendEnergy(cost);
    user.setPosition(tx, ty);
    std::cout << "teleportation in (" << tx << ", " << ty << ")" << std::endl;
    return true;
}
std::unique_ptr<Ability> createAbilityByType(int type,int level)
{
    std::unique_ptr<Ability> ab;
    switch (type)
    {
    case AB_CIRCLE_STRIKE: ab=std::make_unique<CircleStrikeAbility>(); break;
    case AB_RANGED_STRIKE: ab=std::make_unique<RangedStrikeAbility>(); break;
    case AB_HEAL:          ab=std::make_unique<HealAbility>(); break;
    case AB_TELEPORT:      ab=std::make_unique<TeleportAbility>(); break;
    }
    if (!ab) return nullptr;
    for (int i=1;i<level;i++) ab->upgrade();
    return ab;
}