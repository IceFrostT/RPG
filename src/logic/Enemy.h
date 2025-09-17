//
// Created by lspic on 2025/9/10.
//

#ifndef RPG_ENEMY_H
#define RPG_ENEMY_H
#include <string>


class Enemy {
private:

    std::string name;
    int hp;
    int damage;
    int defense;

public:

    Enemy();

    int getHP() const;
    int getDamage() const;
    int getDefense() const;
    void display();

    void takeDamage(int damage_amount);






};


#endif //RPG_ENEMY_H