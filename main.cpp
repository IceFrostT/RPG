#include <iostream>
#include <memory>
#include <limits>
#include "platform_console.h"

#include "Player.h"
#include "Warrior.h"
#include "Mage.h"
#include "Assassin.h"
#include "Item.h"
#include "Inventory.h"
#include "ItemLibrary.h"
#include "Action.h"

namespace {

void drawDivider(const std::string &title) {
    std::cout << "\n╔════════════════════════════════════╗\n";
    std::cout << "║ " << title << "\n";
    std::cout << "╚════════════════════════════════════╝\n";
}

int readChoice(int min, int max) {
    int choice = 0;
    while (true) {
        std::cout << "➤ 请输入 " << min << "-" << max << " 的数字: ";
        if (std::cin >> choice && choice >= min && choice <= max) {
            return choice;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "输入无效，请重新输入。\n";
    }
}

std::string readName() {
    std::string name;
    while (name.empty()) {
        std::cout << "➤ 请输入角色名: ";
        std::cin >> name;
        if (name.empty()) {
            std::cout << "角色名不能为空，请重新输入。\n";
        }
    }
    return name;
}

void characterSelection(std::unique_ptr<Player>& player) {
    drawDivider("创建角色");
    std::cout << "请选择职业:\n";
    std::cout << "  1. ⚔️  战士\n";
    std::cout << "  2. ✨  法师\n";
    std::cout << "  3. 🧭 冒险者\n";
    std::cout << "  4. 🗡️  刺客\n";

    int choice = readChoice(1, 4);
    std::string name = readName();

    switch(choice) {
        case 1:
            player = std::make_unique<Warrior>(name);
            std::cout << "已创建战士: " << name << "\n";
            break;
        case 2:
            player = std::make_unique<Mage>(name);
            std::cout << "已创建法师: " << name << "\n";
            break;
        case 4:
            player = std::make_unique<Assassin>(name);
            std::cout << "已创建刺客: " << name << "\n";
            break;
        default:
            player = std::make_unique<Player>(name, 100);
            std::cout << "已创建冒险者: " << name << "\n";
            break;
    }

    drawDivider("初始状态");
    player->display();
}

}

int main() {
    // 设置 UTF-8 控制台
    configure_console();

    drawDivider("欢迎来到冰霜冒险世界！");

    std::unique_ptr<Player> player;
    characterSelection(player);

    // 给玩家初始物品，直接加到玩家的背包
    for (const auto &starter : ItemLibrary::starterKit()) {
        player->getInventory().addItem(makeItem(starter));
    }

    std::cout << "\n你获得了一些基础物资!\n";
    player->getInventory().showInventory();

    // 传入玩家背包
    Action gameAction(*player, player->getInventory());
    gameAction.showMenu();

    std::cout << "\n游戏结束，你的最终状态：\n";
    player->display();
    player->getInventory().showInventory();

    return 0;
}
