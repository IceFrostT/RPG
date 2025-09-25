//
// Created by lspic on 2025/9/25.
//

#include "RelicPool.h"
#include "Utils.h"
#include <iostream>

// 随机获取遗物
std::unique_ptr<Relic> RelicPool::getRandomRelic() const {
    if(relics.empty()) return nullptr;
    int index = Utils::randInt(0, static_cast<int>(relics.size()) - 1);
    // 克隆遗物，保证每个玩家独立
    return relics[index]->clone();
}

// 添加遗物
void RelicPool::addRelic(std::unique_ptr<Relic> relic) {
    relics.push_back(std::move(relic));
}

// 初始化默认遗物
void RelicPool::initializeDefaultRelics() {
    relics.clear();

    relics.push_back(std::make_unique<GoldPowerRelic>());
    relics.push_back(std::make_unique<LifestealRelic>());
    relics.push_back(std::make_unique<IronSkinRelic>());
    relics.push_back(std::make_unique<ManaAmuletRelic>());
    relics.push_back(std::make_unique<LuckyRingRelic>());
    relics.push_back(std::make_unique<ExpBookRelic>());

    std::cout << "默认遗物池已初始化，共 " << relics.size() << " 个遗物。\n";
}
