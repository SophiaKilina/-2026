#include "Factory.h"
static const int INTERVAL = 1;
Factory::Factory(int x, int y, int interval)
    : x(x), y(y), interval(interval < INTERVAL ? INTERVAL : interval),
    timer(interval < INTERVAL ? INTERVAL : interval){
}
int Factory::getX() const{ 
    return x; 
}
int Factory::getY() const{ 
    return y; 
}
int Factory::getInterval() const{ 
    return interval; 
}

bool Factory::tick(){
    timer--;
    if (timer == 0){
        timer = interval;
        return true;
    }
    return false;
}

bool Factory::occupies(int x, int y) const{
    return x >= this->x && x <= this->x + 1 &&
           y >= this->y && y <= this->y + 1;
}