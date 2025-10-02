cmake_minimum_required(VERSION 4.0)
project(RPG)

set(CMAKE_CXX_STANDARD 14)

add_executable(RPG main.cpp
        src/Player/Player.cpp
        src/Player/Player.h
        src/logic/Battle.cpp
        src/logic/Battle.h
        src/Enemy/Enemy.cpp
        src/Enemy/Enemy.h
        src/logic/Utils.cpp
        src/logic/Utils.h
        src/Player/warrior.cpp
        src/Player/warrior.h
        src/logic/Action.cpp
        src/logic/Action.h
        src/Shop/Shop.cpp
        src/Shop/Shop.h
        src/Pool/EnemyPool.cpp
        src/Pool/EnemyPool.h
        src/Shop/Item.cpp
        src/Shop/Item.h
        src/Shop/Inventory.cpp
        src/Shop/Inventory.h
        src/Pool/ItemPool.cpp
        src/Pool/ItemPool.h
        src/Player/Mage.cpp
        src/Player/Mage.h
        src/Enemy/Skill.cpp
        src/Enemy/Skill.h
        src/Pool/SkillPool.cpp
        src/Pool/SkillPool.h
        main_test.cpp
        src/Relic/Relic.cpp
        src/Relic/Relic.h
        src/Pool/RelicPool.cpp
        src/Pool/RelicPool.h
        src/Game/Texas.cpp
        src/Game/Texas.h
)


if(MSVC)
    add_compile_options(/utf-8)
endif()


target_include_directories(RPG PRIVATE src/logic)
target_include_directories(RPG PRIVATE src/Player)
target_include_directories(RPG PRIVATE src/Pool)
target_include_directories(RPG PRIVATE src/Shop)
target_include_directories(RPG PRIVATE src/Enemy)
target_include_directories(RPG PRIVATE src/Relic)
target_include_directories(RPG PRIVATE src/Game)

