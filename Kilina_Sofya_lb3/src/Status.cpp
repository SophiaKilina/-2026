#include "Status.h"
#include "Robot.h"   

static const int BURN_DAMAGE = 3;
static const int BURN_TURNS_CELL = 2;
static const int SHIELD_AMOUNT_CELL = 4;

SlowStatus::SlowStatus(int turns) : turns(turns < 1 ? 1 : turns) 
{
}

std::string SlowStatus::getName() const
{
    return "Slowdown";
}

void SlowStatus::apply(Robot& owner) const
{
    owner.applySlow(turns);
}

std::string OverloadStatus::getName() const
{
    return "Overload";
}

void OverloadStatus::apply(Robot& owner) const
{
    owner.applyOverload();
}

BurnStatus::BurnStatus(int turns) : turns(turns < 1 ? 1 : turns) 
{
}

std::string BurnStatus::getName() const
{
    return "Burning";
}

void BurnStatus::apply(Robot& owner) const
{
    owner.applyBurn(BURN_DAMAGE, turns);
}

ShieldStatus::ShieldStatus(int val) : amount(val < 0 ? 0 : val) 
{
}

std::string ShieldStatus::getName() const
{
    return "Shield";
}

void ShieldStatus::apply(Robot& owner) const
{
    owner.applyShield(amount);
}

std::unique_ptr<Status> createStatus(int type)
{
    switch (type)          
    {
    case ST_SLOW:
        return std::make_unique<SlowStatus>(1);
    case ST_OVERLOAD:
        return std::make_unique<OverloadStatus>();
    case ST_BURN:
        return std::make_unique<BurnStatus>(BURN_TURNS_CELL);
    case ST_SHIELD:
        return std::make_unique<ShieldStatus>(SHIELD_AMOUNT_CELL);
    }
    return nullptr;
}
