# Changelog

All notable changes to this project will be documented in this file.  
The format is based on [Keep a Changelog](https://keepachangelog.com/) and this project adheres to [Semantic Versioning](https://semver.org/).

---

## [0.3.0] - 20250-10-03
### 
敌人AI存在bug，回合开始回车存在bug，游戏逻辑存在bug

## [0.1.2] - 2025-09-19
### Added
- 新增职业系统扩展：
  - `Mage` 与 `Warrior` 类，继承自 `Player`
  - 魔法与物理攻击差异化，暴击与技能伤害机制
- 道具系统完善：
  - `Item` 可绑定 `Effect`（如 HealEffect、AttackBoostEffect）
  - `ItemPool` 与各类道具池（WeaponPool、PotionPool、MiscPool）
- 商店系统优化：
  - 支持武器、药水、杂项商店
  - 商店库存可随机生成
  - 玩家金币支付与库存更新机制

### Changed
- 战斗模块完善：
  - 玩家回合与敌人回合逻辑优化
  - 暴击机制与法术攻击伤害修正
  - `Battle` 支持职业特殊技能调用
- 玩家属性系统调整：
  - 升级后属性点分配与派生属性计算逻辑优化
  - STR/DEX/INT 对 HP、MP、伤害、防御等属性的影响增强
- 敌人池调整：
  - 普通、精英、Boss 敌人列表及属性完善
  - 支持随机敌人生成与掉落物品绑定

### Fixed
- 修复玩家或敌人血量负值显示问题
- 修复道具复制/赋值时深拷贝效果缺失问题
- 修复商店购买逻辑在金币不足时的异常行为

---

## [0.1.1] - 2025-09-18
### Added
- 增加基础随机数与辅助函数模块 (`Utils.h` / `Utils.cpp`)
- 玩家经验与升级系统优化：
  - 增加经验效率属性 `expEff`
  - 经验获取与升级逻辑优化

### Changed
- 玩家战斗相关属性计算优化：
  - 派生属性计算（HP、MP、伤害、防御、暴击率等）
- 战斗回合逻辑优化：
  - 输入异常处理防止程序崩溃
  - 默认攻击逻辑完善

### Fixed
- 修复玩家治疗超过最大血量时溢出问题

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
