#pragma once
#include <string>
#include <memory>

class Robot;

enum StatusType
{
    ST_NONE = 0,
    ST_SLOW,
    ST_OVERLOAD,
    ST_BURN,
    ST_SHIELD,
    STATUS_COUNT
};

class Status
{
public:
    virtual ~Status() {}                       
    virtual std::string getName() const = 0;   
    virtual void apply(Robot& owner) const = 0; 
};

class SlowStatus : public Status
{
private:
    int turns;                    
public:
    SlowStatus(int turns);                     
    std::string getName() const override;
    void apply(Robot& owner) const override;  
};

class OverloadStatus : public Status
{
public:
    std::string getName() const override;
    void apply(Robot& owner) const override;  
};

class BurnStatus : public Status
{
private:
    int turns;
public:
    BurnStatus(int turns);
    std::string getName() const override;
    void apply(Robot& owner) const override;
};

class ShieldStatus : public Status
{
private:
    int amount;
public:
    ShieldStatus(int val);
    std::string getName() const override;
    void apply(Robot& owner) const override;
};

std::unique_ptr<Status> createStatus(int type); 
