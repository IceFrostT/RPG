//
// Created by lspic on 2025/9/18.
//

#ifndef RPG_ROGUE_H
#define RPG_ROGUE_H

#include "Player.h"

class Rogue : public Player {
public:
    Rogue(const std::string& n);

    void display() const override;
    void LevelUp() override;
    void attack(Enemy& enemy) override;
};

#endif
