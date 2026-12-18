#pragma once
#include <vector>
#include <memory>
#include <string>
#include "Status.h"
#include "Ability.h"

class Robot
{
private:
    int x;
    int y;
    int health;
    int maxHealth;
    int attack;
    int energy;
    int maxEnergy;
    int exp;
    int expToRank;
    int speed;
    int radius;
    bool isAlly;
    bool justRanked;
    int slowTurns;
    bool slowFresh;
    int burnTurns;
    int burnDamage;
    int shield;
    int overloadCount;
    std::vector<std::unique_ptr<Ability>> abilities;
    void rankUp();

public:
    Robot(int x, int y, bool isAlly, int maxHealth, int attack, int maxEnergy,
          int speed, int radius);

    int getX() const{ return x; }
    int getY() const{ return y; }
    int getHealth() const{ return health; }
    int getMaxHealth() const{ return maxHealth; }
    int getAttack() const{ return attack; }
    int getEnergy() const{ return energy; }
    int getMaxEnergy() const{ return maxEnergy; }
    int getExp() const{ return exp; }
    int getExpToRank() const{ return expToRank; }
    int getSpeed() const{ return speed; }
    int getRadius() const{ return radius; }
    bool getIsAlly() const{ return isAlly; }
    bool isAlive() const{ return health > 0; }
    void restoreExp(int e,int eToRank);
    void restoreStatuses(int st,bool sf,int bt,int bd,int sh,int ov);
    void setJustRanked(bool v){justRanked=v;}
    int getSlowTurns() const { return slowTurns; }
    bool getSlowFresh() const { return slowFresh; }
    int getBurnTurns() const { return burnTurns; }
    int getBurnDamage() const { return burnDamage; }
    int getShield() const { return shield; }
    int getOverload() const { return overloadCount; }
    void setHealth(int val);
    void setMaxHealth(int val);
    void setAttack(int val);
    void setEnergy(int val);
    void setMaxEnergy(int val);
    void setSpeed(int val);
    void setRadius(int val);
    void interact(Robot &other);
    void gainExp(int val);
    void spendEnergy(int val);
    void restoreEnergy(int val);
    void setPosition(int newX, int newY);

    void addStatus(std::unique_ptr<Status> status);
    void applySlow(int turns);
    void applyOverload();
    void applyBurn(int damage, int turns);
    void applyShield(int amount);
    bool canMove() const;
    bool hasOverload() const;
    void consumeOverload();
    void tickStatuses();
    void takeDamage(int dmg);
    std::string getStatusNames() const;
    void clearStatuses();
    void applyRankBonus(int levels);
    void addAbility(std::unique_ptr<Ability> ability);
    bool hasAbilityType(int type) const;
    bool canLearnNewAbility() const
    {
        return (int)abilities.size() < ABILITY_COUNT;
    }
    int getAbilityCount() const
    {
        return (int)abilities.size();
    }
    Ability& getAbility(int index)
    {
        return *abilities[index];
    }
    const Ability& getAbility(int index) const{ 
        return *abilities[index]; 
    }
    std::string getAbilityNames() const;

    bool isJustRanked() const
    {
        return justRanked;
    }
    void clearJustRanked()
    {
        justRanked = false;
    }
};
