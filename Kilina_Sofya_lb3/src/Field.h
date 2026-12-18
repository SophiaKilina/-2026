#pragma once
#include <vector>
#include "Cell.h"
class Field
{
private:
    int width;
    int height;
    std::vector<std::vector<Cell>> cells;

public:
    Field(int height, int width);
    int getWidth() const;
    int getHeight() const;
    bool inside(int x, int y) const;
    const Cell &getCell(int x, int y) const;
    Cell &getCell(int x, int y);
    void generate(int obstacles, int statusChance=10);
    void clearVisible();
    void markVisible(int x, int y, int radius);
};