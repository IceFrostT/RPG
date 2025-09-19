//
// Created by lspic on 2025/9/10.
//

//==================== Enemy.h ====================
#ifndef RPG_ENEMY_H
#define RPG_ENEMY_H

#include <string>
#include <vector>
#include "Item.h"

class Enemy {
private:
    std::string name;
    int hp;
    int damage;
    int defense;
    int goldDrop;
    std::vector<Item> deathDrop;

public:
    Enemy();
    Enemy(std::string n, int h, int d, int def, int gold, const std::vector<Item>& drops = {});

    int getHP() const;
    int getDamage() const;
    int getDefense() const;
    int getGoldDrop() const;
    const std::vector<Item>& getDeathDrop() const;

    void display() const;
    void takeDamage(int damage_amount);
    bool isDead() const;
};

#endif //RPG_ENEMY_H
