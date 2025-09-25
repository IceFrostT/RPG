//
// Created by lspic on 2025/9/25.
//

#ifndef RPG_RELICPOOL_H
#define RPG_RELICPOOL_H


#pragma once
#include <vector>
#include <memory>
#include "Relic.h"

class RelicPool {
private:
    std::vector<std::unique_ptr<Relic>> relics;

public:
    RelicPool() { initializeDefaultRelics(); }

    // 获取随机遗物
    std::unique_ptr<Relic> getRandomRelic() const;

    // 按索引获取遗物
    const std::unique_ptr<Relic>& getRelicAt(int index) const {return relics.at(index);}

    // 遗物池大小
    int size() const { return static_cast<int>(relics.size());}

    // 添加新遗物到池中
    void addRelic(std::unique_ptr<Relic> relic);

    // 初始化默认遗物
    void initializeDefaultRelics();
};




#endif //RPG_RELICPOOL_H