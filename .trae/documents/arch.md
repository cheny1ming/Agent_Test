## 1. 架构设计
本游戏采用纯前端架构，使用 HTML5 Canvas 进行像素渲染，无需后端服务。
```mermaid
flowchart LR
    A[HTML页面] --> B[Canvas渲染]
    C[JavaScript游戏逻辑] --> B
    D[键盘输入] --> C
    C --> E[游戏状态管理]
    E --> C
```

## 2. 技术描述
- 前端：纯 HTML5 + JavaScript + CSS
- 渲染：HTML5 Canvas API
- 项目类型：单页应用，无需构建工具
- 动画：requestAnimationFrame 实现游戏循环

## 3. 文件结构
| 文件 | 用途 |
|-------|---------|
| index.html | 主页面，包含画布和 UI |
| game.js | 游戏逻辑主文件 |

## 4. 核心数据结构

### 4.1 机甲对象
```javascript
class Mech {
  x: number;              // 横坐标
  y: number;              // 纵坐标
  width: number;          // 宽度
  height: number;         // 高度
  health: number;         // 血量 (0-100)
  speed: number;          // 移动速度
  color: string;          // 主色调
  facing: 'left'|'right'; // 朝向
  isAttacking: boolean;   // 是否在攻击
  isDefending: boolean;   // 是否在防御
  attackCooldown: number; // 攻击冷却时间
  attackDamage: number;   // 攻击伤害
}
```

### 4.2 游戏状态
```javascript
const gameState = {
  running: boolean,
  winner: string|null,
  keys: Map<string, boolean>,
  player1: Mech,
  player2: Mech
};
```

## 5. 操作控制
| 玩家 | 按键 | 功能 |
|------|------|------|
| 玩家1 (蓝色) | A | 左移 |
| 玩家1 (蓝色) | D | 右移 |
| 玩家1 (蓝色) | W | 跳跃 |
| 玩家1 (蓝色) | S | 防御 |
| 玩家1 (蓝色) | 空格 | 攻击 |
| 玩家2 (红色) | ← | 左移 |
| 玩家2 (红色) | → | 右移 |
| 玩家2 (红色) | ↑ | 跳跃 |
| 玩家2 (红色) | ↓ | 防御 |
| 玩家2 (红色) | 回车 | 攻击 |
| 通用 | R | 重新开始游戏 |
