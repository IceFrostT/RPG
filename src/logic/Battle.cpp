#include "Battle.h"
#include "Player.h"
#include <iostream>
#include <limits>
#include <algorithm>
#include "Inventory.h"

Battle::Battle(Player& p, std::vector<std::unique_ptr<Enemy>> initialEnemies)
    : player(p), enemies(std::move(initialEnemies)), turn(1) {}

Battle::Battle(Player& p, Enemy& e)
    : player(p), turn(1) {
    enemies.push_back(std::make_unique<Enemy>(e));
}

int defeatedCount = 0;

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
        player.gainExp(200 * defeatedCount);  // ✅ 经验基于击杀数量
    }
}

void Battle::playerTurn() {
    std::cout << "\n===== 玩家回合 =====\n";
    std::cout << "[战士] " << player.getName() << " | 等级: " << player.getLevel()
              << " | 血量: " << player.getHP() << "/" << player.getMaxHP()
              << " | 力量: " << player.getSTR() << " 敏捷: " << player.getDEX() << " 智力: " << player.getINT()
              << " | 伤害: " << player.getDamage() << " | 防御: " << player.getDefense()
              << std::endl;

    std::cout << "敌人列表:\n";
    for (size_t i = 0; i < enemies.size(); ++i) {
        std::cout << i + 1 << ". ";
        enemies[i]->display();
    }

    int choice;
    while (true) {
        std::cout << "请选择操作:" << std::endl << "1. 攻击" << std::endl << "2. 治疗: ";
        std::cin >> choice;

        // 检查输入是否为有效整数
        if (!std::cin) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "输入无效！请重新输入！\n";
            continue;
        }

        // 检查 choice 是否在合法范围内
        if (choice == 1 || choice == 2) {
            break; // 输入有效，跳出循环
        } else {
            std::cout << "输入无效，请重新输入！\n";
            // 继续循环
        }
    }

    // 此时 choice 一定是 1 或 2，安全执行后续逻辑
    if (choice == 1) {
        std::cout << "选择攻击目标编号: ";
        int targetIndex;
        std::cin >> targetIndex;
        if (targetIndex < 1 || targetIndex > (int)enemies.size()) {
            targetIndex = 1; // 默认第一个
        }

        player.attack(*enemies[targetIndex-1]);
        if (enemies[targetIndex-1]->isDead()) {
            std::cout << enemies[targetIndex-1]->getName() << " 被击败！\n";

            for (auto& item : enemies[targetIndex-1]->getDeathDrop()) {
                player.getInventory().addItem(item);
                std::cout << "掉落了 " << item.getName() << "！\n";
            }
            defeatedCount++;
        }
    } else if (choice == 2) {
        player.changeHeal(20);
        std::cout << player.getName() << " 恢复了 20 点 HP！" << std::endl;
    }

/*        std::cout << "输入无效，默认攻击第一个敌人！" << std::endl;
        player.attack(*enemies[0]);
        if (enemies[0]->isDead()) {
            std::cout << enemies[0]->getName() << " 被击败！\n";
            for (auto& item : enemies[0]->getDeathDrop()) {
                player.getInventory().addItem(item);
                std::cout << "掉落了 " << item.getName() << "！\n";
            }
            defeatedCount++;
        }
    }
*/
    // ✅ 攻击回合结束后清理死亡敌人
    enemies.erase(std::remove_if(enemies.begin(), enemies.end(),
        [](const std::unique_ptr<Enemy>& e){ return e->isDead(); }),
        enemies.end());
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

    // ✅ 敌人回合结束后清理死亡敌人（以防技能自杀等情况）
    enemies.erase(std::remove_if(enemies.begin(), enemies.end(),
        [](const std::unique_ptr<Enemy>& e){ return e->isDead(); }),
        enemies.end());
}
