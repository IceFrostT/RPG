#include "Warrior.h"
#include "Enemy.h"
#include "Utils.h"
#include <iostream>

Warrior::Warrior(const std::string& n) : Player(n, 100) {
    STR += 5;
    DEX += 2;
    INT += 1;
    calculateDerivedStats();
}

void Warrior::display() const {
    std::cout << "[Warrior] " << name << " | Level: " << level
              << " | HP: " << hp << "/" << maxHP
              << " | STR: " << STR << " DEX: " << DEX << " INT: " << INT
              << " | Damage: " << damage << " | Defense: " << defense
              << " | Gold: " << gold << std::endl;
}

void Warrior::levelUp() {
    level++;
    STR += 3;
    DEX += 1;
    INT += 1;
    calculateDerivedStats();
    std::cout << name << " leveled up to Warrior Level " << level << "!\n";
}

void Warrior::attack(Enemy& enemy) {
    int critRoll = Utils::randInt(0, 100);
    int dmg = damage + STR;
    if (critRoll < hitRate) {
        dmg += hitDamage;
        std::cout << "Critical hit! ";
    }
    std::cout << name << " attacks with great sword for " << dmg << " damage\n";
    enemy.takeDamage(dmg);
}