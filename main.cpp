#include <iostream>
#include "Player.h"
#include "Warrior.h"
#include "Action.h"
#include "EnemyPool.h"
#include "ItemPool.h"

int main() {
    std::cout << "欢迎来到 RPG 游戏！\n";

    // 1. 创建玩家
    std::string playerName;
    std::cout << "请输入玩家名字: ";
    std::cin >> playerName;

    // 选择职业（示例）
    std::cout << "选择职业: 1. 战士 2. 法师 3. 游侠\n";
    int choice;
    std::cin >> choice;

    Player* player = nullptr;
    switch(choice) {
        case 1:
            player = new Warrior(playerName);
            break;
            // 你可以添加 Mage、Ranger 等职业
        default:
            player = new Warrior(playerName);
            break;
    }

    // 2. 初始化 Action 系统
    Action action(*player);

    // 3. 游戏主循环
    bool running = true;
    while (running) {
        action.showMenu();
        std::cout << "是否继续游戏？(1=继续,0=退出): ";
        int cont;
        std::cin >> cont;
        if (cont == 0) running = false;
    }

    std::cout << "感谢游玩！\n";

    delete player;
    return 0;
}
