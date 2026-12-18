#pragma once
#include <vector>
#include "Field.h"
#include "Robot.h"

class Factory;
// Поле: @ игрок, E враг, F завод, # стена,
// , медленная клетка, . пустая видимая клетка,
// (пробел) исследованная пустая, ? неисследованная.
class Renderer{
public:
    Renderer();
    void draw(const Field& field, const Robot& player,
              const std::vector<Robot>& enemies, const Factory* factory);
private:
    char symbolFor(int x, int y, const Field& field,
                   const Robot& player,
                   const std::vector<Robot>& enemies, const Factory* factory);
    void updateVisibility(const Field& field, const Robot& player);
               
    std::vector<std::vector<bool>> visible_;
    std::vector<std::vector<bool>> known_;
};
