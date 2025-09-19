#ifndef RPG_MAGE_H
#define RPG_MAGE_H

#include "Player.h"

class Mage : public Player {
public:
    explicit Mage(const std::string& n);
    void display() const override;
    void levelUp() override;
    int castSpell(Enemy& enemy) override;
};

#endif //RPG_MAGE_H