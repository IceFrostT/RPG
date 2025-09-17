# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/) and this project adheres to [Semantic Versioning](https://semver.org/).

---

## [0.1.0] - 2025-09-17
### Added
- 商店与物品体系模块 (`Shop.h`, `Shop.cpp`, `Item.h`)  
- 敌人列表与随机敌人池 (`Enemy.h`, `Enemy.cpp`, `EnemyPool.h`)  
- 行动列表系统 (`Action.h`, `Action.cpp`)  
- 力量/智力/敏捷基础属性系统 (`Player.h`, `Player.cpp`)  

### Changed
- 系统架构重构，实现以 Action 为核心的游戏循环  
- 玩家属性与升级系统与力量/智力/敏捷挂钩  

### TODO
- 完善力量/智力/敏捷系统及属性成长曲线  
- 装备系统完善与装备对属性的加成  
- 货币系统与商店系统完善  
- 行动列表功能完善（包括随机事件、抽奖等）  
- 敌人列表扩展与副本、Boss 模块  
- 构建事件系统、抽奖系统、技能系统、存档系统  
- 多职业系统完善  

### Notes / Source
- 核心源码文件：
  - `Player.h`, `Player.cpp`：玩家属性、升级逻辑  
  - `Enemy.h`, `Enemy.cpp`：敌人属性、战斗行为  
  - `Battle.h`, `Battle.cpp`：战斗回合逻辑  
  - `Action.h`, `Action.cpp`：自由探索与菜单系统  
  - `Shop.h`, `Shop.cpp`, `Item.h`：商店与物品体系  
  - `Utils.h`, `Utils.cpp`：随机数、经验计算、辅助函数  
  - `warrior.h`, `warrior.cpp`：职业扩展示例  

---


