#include "Field.h"
#include "Status.h"
#include <stdexcept>
#include <cstdlib>

Field::Field(int height, int width) : width(width),
height(height){
	if (width<6 || width>100 || height<6 || height>100){
		throw std::invalid_argument("Field size must be between 6 and 100");
	}
	cells.resize(height, std::vector<Cell>(width));
}

int Field::getWidth() const{
	return width;
}

int Field::getHeight() const{
	return height;
}

bool Field::inside(int x, int y) const{
	return x>=0 && y>=0 && x<width && y<height;
}

const Cell &Field::getCell(int x, int y) const{
	if (!inside(x, y)){
        throw std::out_of_range("Cell coordinates are out of field bounds");
    }
	return cells[y][x];
}

Cell& Field::getCell(int x, int y) {
    return cells[y][x];
}

void Field::generate(int val,int statusChance){
    for (int i=0; i < val; i++){
        int x=rand()%width;
        int y=rand()%height;
        if (x<3 && y<3){
            continue;
        }
        cells[y][x].setPassable(false);
    }
    for (int i=0; i<val/2; i++){
        int x=rand()%width;
        int y=rand()%height;
        if (x<3 && y<3){
            continue;
        }
        if (!cells[y][x].isPassable()){
            continue;
        }
        cells[y][x].setStepCost(2);
    }
    for (int y=0; y<height; y++){
        for (int x=0; x<width; x++){
            if (x<3 && y<3){
                continue; 
            }
            if (rand()%100<statusChance){
                cells[y][x].addStatusType(ST_SLOW+rand() % (STATUS_COUNT-1));
                if (rand()%100<statusChance/2){
                    cells[y][x].addStatusType(ST_SLOW+rand() % (STATUS_COUNT-1));
                }
            }
        }
    }
}

void Field::clearVisible(){
	for (int y=0; y<height; y++)
{
		for (int x=0; x<width; x++)
		{
			cells[y][x].setVisible(false);
		}
	}
}

void Field::markVisible(int x, int y, int radius)
{
	for (int dy=-radius; dy<=radius; dy++)
	{
		for (int dx=-radius; dx<=radius; dx++)
		{
			int nx=x + dx;
			int ny=y + dy;
			if (inside (nx, ny))
			{
				cells[ny][nx].setVisible(true);
				cells[ny][nx].setExplored(true);
			}
		}
	}
}

