cmake_minimum_required(VERSION 4.0)
project(RPG)

set(CMAKE_CXX_STANDARD 14)

add_executable(RPG main.cpp
        src/logic/Player.cpp
        src/logic/Player.h
        src/logic/Battle.cpp
        src/logic/Battle.h
        src/logic/Enemy.cpp
        src/logic/Enemy.h
        src/logic/Utils.cpp
        src/logic/Utils.h
        src/Occupation/warrior.cpp
        src/Occupation/warrior.h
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
        src/Occupation/Mage.cpp
        src/Occupation/Mage.h
        src/Occupation/Rogue.cpp
        src/Occupation/Rogue.h)

target_include_directories(RPG PRIVATE src/logic)
target_include_directories(RPG PRIVATE src/Occupation)
target_include_directories(RPG PRIVATE src/Pool)
target_include_directories(RPG PRIVATE src/Shop)
