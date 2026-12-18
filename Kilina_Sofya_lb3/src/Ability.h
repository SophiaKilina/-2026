#pragma once
#include <string>
#include <memory>

class Robot;
class IWorld;

enum AbilityType
{
    AB_CIRCLE_STRIKE = 0,
    AB_RANGED_STRIKE,
    AB_HEAL,
    AB_TELEPORT,
    ABILITY_COUNT
};

class Ability
{
public:
    virtual ~Ability() {}
    virtual std::string getName() const = 0;
    virtual int getType() const = 0;
    virtual int getEnergyCost() const = 0;
    virtual bool use(Robot &user, IWorld &world, int tx, int ty) = 0;
    virtual void upgrade() = 0;

    int getLevel() const { return level; }

protected:
    int level = 1;
};

class CircleStrikeAbility : public Ability
{
public:
    CircleStrikeAbility();
    std::string getName() const override;
    int getType() const override;
    int getEnergyCost() const override;
    bool use(Robot &user, IWorld &world, int tx, int ty) override;
    void upgrade() override;
};

class RangedStrikeAbility : public Ability
{
public:
    RangedStrikeAbility();
    std::string getName() const override;
    int getType() const override;
    int getEnergyCost() const override;
    bool use(Robot &user, IWorld &world, int tx, int ty) override;
    void upgrade() override;
};

class HealAbility : public Ability
{
public:
    HealAbility();
    std::string getName() const override;
    int getType() const override;
    int getEnergyCost() const override;
    bool use(Robot &user, IWorld &world, int tx, int ty) override;
    void upgrade() override;
};

class TeleportAbility : public Ability
{
public:
    TeleportAbility();
    std::string getName() const override;
    int getType() const override;
    int getEnergyCost() const override;
    bool use(Robot &user, IWorld &world, int tx, int ty) override;
    void upgrade() override;
};

std::unique_ptr<Ability> createAbilityByType(int type, int level = 1);