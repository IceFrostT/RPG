#ifndef RPG_ASSASSIN_H
#define RPG_ASSASSIN_H

#include "Player.h"

class Assassin : public Player {
public:
    explicit Assassin(const std::string& n);
    void display() const override;
    void levelUp() override;
    int castSpell(Enemy& enemy) override;
};

#endif //RPG_ASSASSIN_H
