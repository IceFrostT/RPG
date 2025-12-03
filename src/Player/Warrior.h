#ifndef RPG_WARRIOR_H
#define RPG_WARRIOR_H

#include "Player.h"

class Warrior : public Player {
public:
    explicit Warrior(const std::string& n);
    void display() const override;
    void levelUp() override;
    void attack(Enemy& enemy) override;
    int castSpell(Enemy& enemy) override;
};

#endif //RPG_WARRIOR_H