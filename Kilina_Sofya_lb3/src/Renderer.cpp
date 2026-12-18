#include "Renderer.h"
#include "Factory.h"
#include <iostream>

Renderer::Renderer(){
}

void Renderer::updateVisibility(const Field& field, const Robot& player)
{
    int w = field.getWidth();
    int h = field.getHeight();

    if ((int)visible_.size() != w) {
        visible_.assign(w, std::vector<bool>(h, false));
        known_.assign(w, std::vector<bool>(h, false));
    }

    for (int x = 0; x < w; x++)
        for (int y = 0; y < h; y++)
            visible_[x][y] = false;

    int r = player.getRadius();
    for (int dx = -r; dx <= r; dx++) {
        for (int dy = -r; dy <= r; dy++) {
            int x = player.getX() + dx;
            int y = player.getY() + dy;
            if (x < 0 || y < 0 || x >= w || y >= h) {
                continue;
            }
            visible_[x][y] = true;
            known_[x][y] = true;
        }
    }
}


void Renderer::draw(const Field& field, const Robot& player,
					const std::vector<Robot>& enemies, const Factory* factory){
	updateVisibility(field, player); 
	std::cout << std::endl;
	for (int y = 0; y<field.getHeight(); y++){
		for (int x = 0; x<field.getWidth(); x++){
			char c = symbolFor(x, y, field, player, enemies, factory);
			std::cout << c << ' ';
		}
		std::cout << std::endl;
	}
	std::cout << std::endl;
	std::cout << "Robot pos: (" << player.getX() << ", " << player.getY() << ")\n";
	std::cout << "HP: " << player.getHealth() << "/" << player.getMaxHealth()
	<< "  Energy: " << player.getEnergy() << "/" << player.getMaxEnergy()
	<< "  Exp: " << player.getExp() << "/" << player.getExpToRank()
	<< "  Speed: " << player.getSpeed()
	<< "  Radius: " << player.getRadius() << std::endl;
	std::cout << "Abilities: " << player.getAbilityNames() << std::endl;
    std::cout << "Statuses: " << player.getStatusNames() << std::endl;
	std::cout << "WASD: move, P: pause, R: restart, Q: quit" << std::endl;
}
char Renderer::symbolFor(int x, int y, const Field& field,const Robot& player,
				const std::vector<Robot>& enemies, const Factory* factory){
	if (visible_[x][y]) {
		if (player.getX() == x && player.getY() == y) {
			return '@';
		}
		for (int i = 0; i < (int)enemies.size(); i++) {
			if (enemies[i].isAlive() && enemies[i].getX() == x && enemies[i].getY() == y) {
				return 'E';
			}
		}
		if (factory != nullptr && factory->occupies(x, y)) {
			return 'F';
		}
		const Cell& cell = field.getCell(x, y);
		if (!cell.isPassable()) {
			return '#';
		}
		if (cell.getStepCost() > 1) {
			return ',';
		}
		if (cell.getStatusTypes().size() == 1) {
			return '*';
		}
		if (cell.getStatusTypes().size() >= 2) {
			return '%';
		}
		return '.';
		}
	if (known_[x][y]) {
		if (factory != nullptr && factory->occupies(x, y)) {
			return 'F';
		}
		if (!field.getCell(x, y).isPassable()) {
		return '#';
		}
	}
	return '?';
}
