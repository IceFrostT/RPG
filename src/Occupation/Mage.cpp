#include "Mage.h"
#include "Enemy.h"
#include "Utils.h"
#include <iostream>

Mage::Mage(const std::string& n) : Player(n, 80) {
    STR += 2;
    DEX += 3;
    INT += 8; // Mages have high intelligence
    calculateDerivedStats();
}

void Mage::display() const {
    std::cout << "[Mage] " << name << " | Level: " << level
              << " | HP: " << hp << "/" << maxHP
              << " | MP: " << MP << "/" << maxMP
              << " | STR: " << STR << " DEX: " << DEX << " INT: " << INT
              << " | Magic Damage: " << MPDamage << " | Defense: " << defense
              << " | Gold: " << gold << std::endl;
}

void Mage::levelUp() {
    level++;
    STR += 1;
    DEX += 2;
    INT += 4; // Mages gain more intelligence per level
    calculateDerivedStats();
    std::cout << name << " leveled up to Mage Level " << level << "!\n";
}

int Mage::castSpell(Enemy& enemy) {
    if (MP <= 0) {
        std::cout << "Not enough MP to cast spell!\n";
        return 0;
    }
    
    int baseDamage = MPDamage + INT / 2; // Mages do more spell damage
    int critRoll = Utils::randInt(0, 100);
    int dmg = baseDamage;
    
    if (critRoll < 15) { // Mages have higher crit chance for spells
        dmg = static_cast<int>(dmg * 1.5);
        std::cout << "Spell critical! ";
    }
    
    MP -= 2; // Mages use more MP but do more damage
    std::cout << name << " casts a powerful spell for " << dmg << " damage\n";
    enemy.takeDamage(dmg);
    return dmg;
}