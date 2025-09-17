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
        src/logic/warrior.cpp
        src/logic/warrior.h)

target_include_directories(RPG PRIVATE src/logic)