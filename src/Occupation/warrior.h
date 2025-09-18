//
// Created by lspic on 2025/9/17.
//

#ifndef RPG_WARRIOR_H
#define RPG_WARRIOR_H

#include "Player.h"

class Warrior : public Player {
public:
    Warrior(const std::string& n);

    void display() const override;
    void LevelUp() override;
    void attack(Enemy& enemy) override;
};

#endif //RPG_WARRIOR_H
