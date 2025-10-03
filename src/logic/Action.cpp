#include "Action.h"
#include "Battle.h"
#include "Utils.h"
#include <iostream>
#include "Relic.h"
#include <algorithm>
#include "Texas.h"
#include <thread>
#include <chrono>

Action::Action(Player& p, Inventory& inv)
    : player(p), inventory(inv),
      weaponShop(weaponPool.getItems()),
      potionShop(potionPool.getItems()),
      miscShop(miscPool.getItems()) {}

void Action::showMenu() {
    int choice;
    do {
        std::cout << "\n=== 冒险菜单 ===\n";
        std::cout << "1. 展示属性\n";
        std::cout << "2. 休息\n";
        std::cout << "3. 遭遇随机敌人\n";
        std::cout << "4. 挑战副本\n";
        std::cout << "5. 装备\n";
        std::cout << "6. 遗物\n";
        std::cout << "7. 商店\n";
        //std::cout << "8. 随机事件\n";
        std::cout << "9. 挑战最终BOSS\n";
        //std::cout << "10. 超级大抽奖\n";
        //std::cout << "11. 小游戏\n";
        std::cout << "0.退出游戏\n";

        std::cout << "输入选项: ";
        std::cin >> choice;

/*        // 确认选项
        int confirm;
        std::cout << "你的输入: " << choice << ".再次输入以确认: ";
        std::cin >> confirm;

        if (confirm != choice) {
            std::cout << "请重新输入.\n";
            continue;
        }
*/

        switch(choice) {
            case 1: viewAttributes(); break;
            case 2: rest(); break;
            case 3: encounterRandomEnemy(); break;
            case 4: challengeDungeon(); break;
            case 5: manageEquipment(); break;
            case 6: manageRelicExchange(player,inventory,relicPool); break;
            case 7: shopInterface(); break;
            //case 8: randomEvent(); break;
            case 9: challengeFinalBoss(); break;
            //case 10: lottery(); break;
            //case 11: smallGame(); break;
            case 0: std::cout << "已退出\n"; break;
            default: std::cout << "错误输入，请重试\n";
        }

    } while (choice != 0);
}

void Action::viewAttributes() {
    player.display();
    inventory.showInventory();
}

void Action::rest() {
    int heal = player.getMaxHP() / 2;
    int restoreMP = player.getMaxMP() / 2;
    player.changeHeal(heal);
    std::cout << "你得到了休息，恢复了 " << heal << "血量和 " << restoreMP << "蓝量\n";
}

void Action::encounterRandomEnemy() {
    Enemy enemy = enemyPool.getRandomNormal();
    std::cout << "你遇到了这位敌人: ";
    enemy.display();
    battleEnemy(enemy);
}

void Action::challengeDungeon() {
    std::cout << "进入副本!\n";
    for(int i = 0; i < 3; i++) {
        Enemy enemy = enemyPool.getRandomElite();
        std::cout << "第 " << i + 1 << " 波敌人: ";
        enemy.display();
        battleEnemy(enemy);
        if(player.getHP() <= 0) {
            std::cout << "你死了!\n";
            return;
        }
    }
    std::cout << "你攻克了副本!\n";
    player.addGold(200); // Bonus reward for completing dungeon
}

void Action::manageEquipment() {
    std::cout << "打开背包...\n";
    inventory.showInventory();

    if (inventory.isEmpty()) {
        std::cout << "你没有物品可以使用\n";
        return;
    }

    std::cout << "输入序号已使用物品(输入0取消): ";
    int choice;
    std::cin >> choice;

    if (choice > 0 && choice <= static_cast<int>(inventory.size())) {
        inventory.useItem(choice - 1, player);
        std::cout << "使用成功!\n";
    }
}

/*void Action::manageSkills() {
    std::cout << "技能列表\n";
    std::cout << "当前技能:\n";
    std::cout << "1. 聚气凝神\n";
    std::cout << "2. 恶魔形态\n";
    std::cout << "请选择技能（按0放弃）: ";

    int choice;
    std::cin >> choice;

    switch(choice) {
        case 1:
            player.changeHeal(0); // This would restore MP if we had that method
            std::cout << "你已回复了魔法值\n";
            break;
        case 2:
            std::cout << "你的力量增强了\n";
            break;
        default:
            std::cout << "你放弃了选择.\n";
            break;
    }
}
*/

void Action::manageRelicExchange(Player& player, Inventory& inventory,const RelicPool& relicPool) {
    // 查找可兑换卷轴
    int scrollIndex = -1;
    for (size_t i = 0; i < inventory.size(); ++i) {
        const Item& it = inventory.getItem(i);
        if (it.canExchange()) {  // 使用 bool 标记判断
            scrollIndex = static_cast<int>(i);
            break;
        }
    }

    if (scrollIndex == -1) {
        std::cout << "你没有可用的卷轴，无法兑换遗物。\n";
        return;
    }

    // 从遗物池随机抽取三件不同的遗物
    std::vector<std::unique_ptr<Relic>> options;
    int poolSize = static_cast<int>(relicPool.size());
    if (poolSize == 0) {
        std::cout << "遗物池为空，无法兑换。\n";
        return;
    }

    std::vector<int> indices;
    while (indices.size() < 3 && indices.size() < poolSize) {
        int idx = Utils::randInt(0, poolSize - 1);
        if (std::find(indices.begin(), indices.end(), idx) == indices.end()) {
            indices.push_back(idx);
        }
    }

    for (int idx : indices) {
        options.push_back(relicPool.getRelicAt(idx)->clone());
    }

    // 显示遗物选项
    std::cout << "请选择你要兑换的遗物:\n";
    for (size_t i = 0; i < options.size(); ++i) {
        std::cout << i + 1 << ". " << options[i]->getName() << ": "
                  << options[i]->getDescription() << "\n";
    }

    int choice = 0;
    while (true) {
        std::cout << "输入数字选择 (0放弃): ";
        std::cin >> choice;
        if (choice >= 0 && choice <= static_cast<int>(options.size())) break;
    }

    if (choice == 0) {
        std::cout << "你放弃了兑换。\n";
        return;
    }

    // 玩家获得遗物
    player.addRelic(std::move(options[choice - 1]));
    // 成功兑换后才消耗卷轴
    inventory.removeItem(scrollIndex);

    std::cout << "你成功兑换了遗物!\n";
}


void Action::shopInterface() {
    int shopChoice;
    do {
        std::cout << "\n=== 商店选择 ===\n";
        std::cout << "1. 武器商店\n";
        std::cout << "2. 药水商店\n";
        std::cout << "3. 其他商店\n";
        std::cout << "0. 退出\n";
        std::cout << "请选择商店: ";
        std::cin >> shopChoice;

        Shop* currentShop = nullptr;
        switch(shopChoice) {
            case 1: currentShop = &weaponShop; break;
            case 2: currentShop = &potionShop; break;
            case 3: currentShop = &miscShop; break;
            case 0: return;
            default: std::cout << "Invalid choice\n"; continue;
        }

        currentShop->enterShop(player, inventory);
    } while (shopChoice != 0);
}

void Action::randomEvent() {
    double r = Utils::randDouble(0.0, 1.0);
    if(r < 0.3) {
        int goldFound = Utils::randInt(20, 100);
        std::cout << "随机事件：你获得了 " << goldFound << " 块钱!\n";
        player.addGold(goldFound);
    } else if(r < 0.6) {
        std::cout << "随机事件: 找到了治疗水晶!回满了血量\n";
        player.changeHeal(player.getMaxHP());
    } else {
        int damage = Utils::randInt(10, 30);
        std::cout << "随机事件：掉入了陷阱 " << damage << " HP\n";
        player.changeHeal(-damage);
    }
}

void Action::challengeFinalBoss() {
    if (player.getLevel() < 5) {
        std::cout << "你需要至少五级才能挑战boss!\n";
        return;
    }

    Enemy boss = enemyPool.getBoss();
    std::cout << "boss出现了: ";
    boss.display();
    std::cout << "这是一场货真价实的斗士对决，祝你好运!\n";
    battleEnemy(boss);

    if (boss.getHP() <= 0) {
        std::cout << "恭喜你!你完成了最终挑战\n";
    }
}

void Action::lottery() {
    int cost = 50;
    if (player.getGold() < cost) {
        std::cout << "金币储量不足! 抽奖需要 " << cost << " 钱.\n";
        return;
    }

    player.spendGold(cost);
    std::cout << "抽奖中...\n";

    int r = Utils::randInt(1, 100);
    if(r <= 5) {
        std::cout << "恭喜!你获得了传说级的物品\n";
        Item legendaryItem("传说戒指", ItemType::Other, 1000, std::make_unique<HealEffect>(100));
        inventory.addItem(legendaryItem);
    } else if(r <= 20) {
        std::cout << "好耶!是珍惜物品\n";
        Item rareItem = weaponPool.getRandomItem();
        inventory.addItem(rareItem);
    } else if(r <= 50) {
        int goldWon = Utils::randInt(10, 50);
        std::cout << "你获得了 " << goldWon << " 钱!\n";
        player.addGold(goldWon);
    } else {
        std::cout << "下次一定.\n";
        Item consolationItem = potionPool.getRandomItem();
        inventory.addItem(consolationItem);
    }
}

void Action::battleEnemy(Enemy& enemy) {
    Battle battle(player, enemy);
    battle.start();
    if(enemy.getHP() <= 0) {
        obtainLoot(enemy);
    }
}

void Action::obtainLoot(Enemy& enemy) {
    int gold = enemy.getGoldDrop();
    player.addGold(gold);
    std::cout << "获得金币: " << gold << "\n";

    const auto& drops = enemy.getDeathDrop();
    for(const auto& item : drops) {
        inventory.addItem(item);
        std::cout << "获得物品: " << item.getName() << "\n";
    }
}

/*void Action::smallGame() {
    Game g(6);

    // 设置日志输出
    g.setLogger([](const std::string &s){
        std::cout << "[LOG] " << s << std::endl;
    });

    // 存储当前游戏状态
    GameStateSnapshot currentState;

    // 状态变化回调
    g.onStateChange = [&](const GameStateSnapshot& s){
        currentState = s;

        // 清屏（跨平台）
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif

        // 打印游戏界面
        printGameUI(s);
    };

    // 添加玩家
    int aliceId = g.addPlayer("Alice", 1000, false);
    int bobId = g.addPlayer("BotBob", 1000, true);

    std::cout << "\n========== 欢迎来到德州扑克 ==========\n" << std::endl;
    std::cout << "玩家: Alice (你)" << std::endl;
    std::cout << "对手: BotBob (AI)" << std::endl;
    std::cout << "\n按回车键开始游戏...";

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();

    // 开始第一手牌
    g.startHand();
    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    // 游戏主循环
    bool gameRunning = true;
    while (gameRunning) {
        currentState = g.getStateSnapshot();

        // 推进游戏
        if (currentState.awaitingAction) {
            int currentSeat = currentState.currentPlayerSeat;

            if (currentSeat >= 0 && currentSeat < (int)currentState.playerNames.size()) {
                // 当前玩家
                std::string currentPlayer = currentState.playerNames[currentSeat];
                bool isAI = (currentPlayer == "BotBob");

                if (isAI) {
                    // AI自动行动
                    std::cout << "\n🤖 BotBob 思考中..." << std::endl;
                    std::this_thread::sleep_for(std::chrono::milliseconds(1500));
                    g.advanceToNextAction();
                } else {
                    // 人类玩家输入 - 显示完整状态
                    printDetailedGameState(currentState, currentSeat);
                    Action_2 action = getUserAction(currentState, currentSeat);
                    g.submitAction(aliceId, action);
                }
            }
        } else {
            // 等待状态变化或手牌结束
            std::this_thread::sleep_for(std::chrono::milliseconds(100));

            // 检查是否需要开始新一手牌
            if (!currentState.awaitingAction) {
                std::cout << "\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << std::endl;
                std::cout << "按回车键继续下一手牌，或输入 'q' 退出: ";
                std::string input;
                std::getline(std::cin, input);

                if (input == "q" || input == "Q") {
                    gameRunning = false;
                    break;
                }

                // 检查玩家筹码
                bool canContinue = false;
                for (size_t i = 0; i < currentState.stacks.size(); ++i) {
                    if (currentState.stacks[i] > 0) {
                        canContinue = true;
                    }
                }

                if (!canContinue) {
                    std::cout << "\n游戏结束！所有玩家筹码不足。" << std::endl;
                    gameRunning = false;
                    break;
                }

                g.startHand();
                std::this_thread::sleep_for(std::chrono::milliseconds(500));
            }
        }
    }

    std::cout << "\n========== 感谢游戏！ ==========\n" << std::endl;
}
*/