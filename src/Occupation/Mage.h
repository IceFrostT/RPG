//
// Created by lspic on 2025/9/18.
//

#ifndef RPG_MAGE_H
#define RPG_MAGE_H

#include "Player.h"

class Mage : public Player {
public:
    Mage(const std::string& n);

    void display() const override;
    void LevelUp() override;
    void attack(Enemy& enemy) override;
    int castSpell(Enemy& enemy) override; // 强化法术伤害
};

#endif
