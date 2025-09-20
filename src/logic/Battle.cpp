#include "Battle.h"
#include "Player.h"
#include <iostream>
#include <limits>
#include <algorithm>


Battle::Battle(Player& p, std::vector<std::unique_ptr<Enemy>> initialEnemies)
    : player(p), enemies(std::move(initialEnemies)), turn(1) {}

Battle::Battle(Player& p, Enemy& e)
    : player(p), turn(1) {
    enemies.push_back(std::make_unique<Enemy>(e));
}

bool Battle::isOver() const {
    if (player.getHP() <= 0) return true;
    bool allDead = true;
    for (const auto& e : enemies) {
        if (!e->isDead()) {
            allDead = false;
            break;
        }
    }
    return allDead;
}

void Battle::start() {
    std::cout << "战斗开始！" << std::endl;
    while (!isOver()) {
        std::cout << "\n--- 第 " << turn << " 回合 ---\n";
        playerTurn();
        if (isOver()) break;
        enemyTurn();
        turn++;
    }

    if (player.getHP() <= 0) {
        std::cout << "玩家阵亡，战斗失败！" << std::endl;
    } else {
        std::cout << "所有敌人被击败，战斗胜利！" << std::endl;
        player.gainExp(200 * enemies.size()); // 奖励经验可按敌人数量计算
    }
}

void Battle::playerTurn() {
    std::cout << "\n===== 玩家回合 =====\n";
    player.display();

    std::cout << "敌人列表:\n";
    for (size_t i = 0; i < enemies.size(); ++i) {
        std::cout << i + 1 << ". ";
        enemies[i]->display();
    }

    std::cout << "选择操作:\n1. 攻击\n2. 治疗(+20HP)\n> ";
    int choice;
    std::cin >> choice;

    if (!std::cin) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        choice = 1;
    }

    if (choice == 1) {
        std::cout << "选择攻击目标编号: ";
        int targetIndex;
        std::cin >> targetIndex;
        if (targetIndex < 1 || targetIndex > enemies.size()) targetIndex = 1;
        player.attack(*enemies[targetIndex-1]);
        if (enemies[targetIndex-1]->isDead()) {
            std::cout << enemies[targetIndex-1]->getName() << " 被击败！\n";
        }
    } else if (choice == 2) {
        player.changeHeal(20);
        std::cout << player.getName() << " 恢复了 20 点 HP！" << std::endl;
    } else {
        std::cout << "输入无效，默认攻击第一个敌人！" << std::endl;
        player.attack(*enemies[0]);
    }
}

void Battle::enemyTurn() {
    std::cout << "\n===== 敌人回合 =====\n";

    for (size_t i = 0; i < enemies.size(); ++i) {
        auto& enemy = enemies[i];
        if (enemy->isDead()) continue;

        std::cout << enemy->getName() << " 的行动:\n";
        enemy->takeAction(player, enemies);

        std::cout << "玩家剩余 HP: " << player.getHP() << "\n";
    }

    // 移除死亡敌人
    enemies.erase(std::remove_if(enemies.begin(), enemies.end(),
        [](const std::unique_ptr<Enemy>& e){ return e->isDead(); }),
        enemies.end());
}

