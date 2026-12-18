#pragma once

class Factory{
public:
    Factory(int x, int y, int interval);
    int getX() const;
    int getY() const;
    int getInterval() const;
    bool tick();
    bool occupies(int x, int y) const;
private:
    int x;
    int y;
    int interval;
    int timer;
};