#pragma once
#include <string>
#include <vector>
#include "LevelSpec.h"

class FixedLevels
{
private:
    std::vector<LevelSpec> specs;
    int current;
    bool ok;
public:
    explicit FixedLevels(const std::string& filename);
    bool hasNext() const{ 
        return ok && current<(int)specs.size(); 
    }
    LevelSpec next(){ 
        return specs[current++]; 
    }
    bool fileOk() const{ 
        return ok; 
    }
    int typeId() const{
        return 0; 
    }
    int totalLevels() const{
        return (int)specs.size(); 
    }
    void resetTo(int level){ 
        current=level;
    }
};

class RandomLevels
{
private:
    int total;
    int current;
public:
    explicit RandomLevels(int count):total(count<1?1:count), current(0) {}
    bool hasNext() const { return current < total; }
    LevelSpec next();
    int typeId() const{ 
        return 1; 
    }
    int totalLevels() const{ 
        return total; 
    }
    void resetTo(int level){ 
        current=level; 
    }
};

class EndlessLevels
{
private:
    int current;
public:
    EndlessLevels():current(0) {}
    bool hasNext() const{ 
        return true; 
    }
    LevelSpec next();
    int typeId() const{ 
        return 2; 
    }
    int totalLevels() const{ 
        return 0; 
    }
    void resetTo(int level){ 
        current=level; 
    }
};