cmake_minimum_required(VERSION 3.16)
project(RPG CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_RPG_TESTS "Build the Texas poker tests" ON)

# ---------- 主程序 RPG ----------
file(GLOB_RECURSE RPG_SOURCES CONFIGURE_DEPENDS
        src/*.cpp
        main.cpp
)
# 把测试目录从主程序里排除，避免“两个 main”
list(FILTER RPG_SOURCES EXCLUDE REGEX ".*/RPG_tests/.*")

add_executable(RPG ${RPG_SOURCES})

target_include_directories(RPG PRIVATE
        src
        src/logic
        src/Player
        src/Pool
        src/Shop
        src/Enemy
        src/Relic
        src/Game
)

# ---------- 测试可执行 RPG_tests ----------
if (BUILD_RPG_TESTS)
    add_executable(RPG_tests
            RPG_tests/main_test.cpp
            src/Game/Texas.cpp
            src/logic/Utils.cpp
            src/platform_console.cpp
    )
    # 关键：给测试目标加上包含路径，才能 #include "Texas.h"
    target_include_directories(RPG_tests PRIVATE
            src
            src/Game
            src/logic
            src/Player
            src/Pool
            src/Shop
            src/Enemy
            src/Relic
    )
    set_target_properties(RPG_tests PROPERTIES RUNTIME_OUTPUT_NAME "RPG_tests")
endif()

# Windows 编译选项
if(MSVC)
    add_compile_options(/utf-8)
    if (BUILD_RPG_TESTS)
        target_compile_options(RPG_tests PRIVATE /utf-8)
    endif()
endif()

add_compile_options(-finput-charset=UTF-8 -fexec-charset=UTF-8)