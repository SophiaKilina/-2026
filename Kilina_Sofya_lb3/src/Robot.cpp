#include "Robot.h"

static const int HEAL_AMOUNT = 5;
static const int EXP_FOR_KILL = 5;
static const int RANK_EXP_STEP = 10;
static const int RANK_HEALTH = 5;
static const int RANK_ATTACK = 2;
static const int RANK_ENERGY = 5;
static const int RANK_RADIUS = 2;
static const int RANK_SPEED = 2;
static const int MIN_VAL = 5;

Robot::Robot(int x, int y, bool isAlly, int maxHealth, int attack,
             int maxEnergy, int speed, int radius) : x(x),
y(y), health(0), maxHealth(0),
attack(0),energy(0), maxEnergy(0), exp(0),expToRank(RANK_EXP_STEP), 
speed(0), radius(0),isAlly(isAlly), justRanked(false),slowTurns(0), 
slowFresh(false), burnTurns(0), burnDamage(0), shield(0), overloadCount(0) 
{
    setMaxHealth(maxHealth);
    setHealth(maxHealth);
    setAttack(attack);
    setMaxEnergy(maxEnergy);
    setEnergy(maxEnergy);
    setSpeed(speed);
    setRadius(radius);
}
void Robot::setPosition(int newX, int newY)
{
    x = newX;
    y = newY;
}

void Robot::setMaxHealth(int val)
{
    if (val < MIN_VAL)
    {
        maxHealth = MIN_VAL;
    }
    else
    {
        maxHealth = val;
    }
    if (health > maxHealth)
    {
        health = maxHealth;
    }
}

void Robot::setMaxEnergy(int val)
{
    if (val < MIN_VAL)
    {
        maxEnergy = MIN_VAL;
    }
    else
    {
        maxEnergy = val;
    }
    if (energy > maxEnergy)
    {
        energy = maxEnergy;
    }
}

void Robot::setHealth(int val)
{
    if (val > maxHealth)
    {
        health = maxHealth;
    }
    else if (val < 0)
    {
        health = 0;
    }
    else
    {
        health = val;
    }
}

void Robot::setAttack(int val)
{
    if (val < 0)
    {
        attack = 0;
    }
    else
    {
        attack = val;
    }
}

void Robot::setEnergy(int val)
{
    if (val > maxEnergy)
    {
        energy = maxEnergy;
    }
    else if (val < 0)
    {
        energy = 0;
    }
    else
    {
        energy = val;
    }
}

void Robot::gainExp(int val)
{
    if (!isAlly)
    {
        return;
    }
    if (val <= 0)
    {
        return;
    }
    exp += val;
    rankUp();
}

void Robot::setSpeed(int val)
{
    if (val < 0)
    {
        speed = 0;
    }
    else
    {
        speed = val;
    }
}

void Robot::setRadius(int val)
{
    if (val < 0)
    {
        radius = 0;
    }
    else
    {
        radius = val;
    }
}

void Robot::interact(Robot &other)
{
    if (isAlly == other.isAlly)
    {
        other.setHealth(other.getHealth() + HEAL_AMOUNT);
    }
    else
    {
        other.setHealth(other.getHealth() - attack);
        if (!other.isAlive())
        {
            gainExp(EXP_FOR_KILL);
        }
    }
}

void Robot::spendEnergy(int val)
{
    setEnergy(energy - val);
}

void Robot::restoreEnergy(int val)
{
    setEnergy(energy + val);
}

void Robot::takeDamage(int dmg)
{
    if (dmg <= 0) return;

    int rest = dmg;
    if (shield > 0)
    {
        int absorbed = (shield < rest) ? shield : rest;
        shield -= absorbed;
        rest -= absorbed;
    }
    if (rest > 0)
    {
        setHealth(health - rest);
    }
}

void Robot::addStatus(std::unique_ptr<Status> status)
{
    if (status)
    {
        status->apply(*this);
    }
}

void Robot::applySlow(int turns)
{
    if (turns < 1) turns = 1;
    slowTurns += turns;
    slowFresh = true;   
}

void Robot::applyOverload()
{
    overloadCount = 1;
}

void Robot::applyBurn(int damage, int turns)
{
    if (turns < 1) turns = 1;
    if (turns > burnTurns) burnTurns = turns;
    if (damage > burnDamage) burnDamage = damage;
}

void Robot::applyShield(int amount)
{
    if (amount > 0) shield += amount;
}

bool Robot::canMove() const
{
    return slowTurns == 0;
}

bool Robot::hasOverload() const
{
    return overloadCount > 0;
}

void Robot::consumeOverload()
{
    overloadCount = 0;
}

void Robot::tickStatuses()
{
    if (slowTurns > 0)
    {
        if (slowFresh)
        {
            slowFresh = false;  
        }
        else
        {
            slowTurns--;
        }
    }
    if (burnTurns > 0)
    {
        takeDamage(burnDamage); 
        burnTurns--;
    }
}

std::string Robot::getStatusNames() const
{
    std::string res = "";
    if (slowTurns > 0)
    {
        res += "Slowdown";
    }
    if (overloadCount > 0)
    {
        if (!res.empty()) res += ", ";
        res += "Overload";
    }
    if (burnTurns > 0)
    {
        if (!res.empty()) res += ", ";
        res += "Burning";
    }
    if (shield > 0)
    {
        if (!res.empty()) res += ", ";
        res += "Shield";
    }
    return res.empty() ? "no" : res;
}


void Robot::addAbility(std::unique_ptr<Ability> ability)
{
    if (ability && (int)abilities.size() < ABILITY_COUNT)
    {
        abilities.push_back(std::move(ability));
    }
}

bool Robot::hasAbilityType(int type) const
{
    for (int i = 0; i < (int)abilities.size(); i++)
    {
        if (abilities[i]->getType() == type)
        {
            return true;
        }
    }
    return false;
}

std::string Robot::getAbilityNames() const
{
    if (abilities.empty())
    {
        return "no";
    }
    std::string res = "";
    for (int i = 0; i < (int)abilities.size(); i++)
    {
        if (i > 0)
        {
            res += ", ";
        }
        res += abilities[i]->getName();
    }
    return res;
}

void Robot::rankUp()
{
    while (exp >= expToRank)
    {
        justRanked = true;
        setMaxHealth(maxHealth + RANK_HEALTH);
        setHealth(maxHealth);
        setAttack(attack + RANK_ATTACK);
        setMaxEnergy(maxEnergy + RANK_ENERGY);
        setEnergy(maxEnergy);
        exp -= expToRank;
        expToRank += RANK_EXP_STEP;
        setRadius(radius + RANK_RADIUS);
        setSpeed(speed + RANK_SPEED);
    }
}

void Robot::clearStatuses()
{
    slowTurns=0;
    slowFresh=false;
    burnTurns=0;
    burnDamage=0;
    shield=0;
    overloadCount=0;
}
void Robot::applyRankBonus(int levels)
{
    for (int i=0; i<levels; i++)
    {
        setMaxHealth(maxHealth+RANK_HEALTH);
        setHealth(maxHealth);
        setAttack(attack+RANK_ATTACK);
    }
}
void Robot::restoreExp(int e, int eToRank)
{
    exp=e;
    expToRank=eToRank;
}

void Robot::restoreStatuses(int st, bool sf, int bt,int bd, int sh, int ov)
{
    slowTurns=st;
    slowFresh=sf;
    burnTurns=bt;
    burnDamage=bd;
    shield=sh;
    overloadCount=ov;
}