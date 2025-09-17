//
// Created by lspic on 2025/9/17.
//

// warrior.h
#ifndef RPG_WARRIOR_H
#define RPG_WARRIOR_H

#include "../logic/player.h"

class Warrior : public Player {
public:
    Warrior(const std::string& n, int health);

    void display() const override;
    void LevelUp() override;
    void attack(Enemy& enemy) override;
};

#endif //RPG_WARRIOR_H
