# HanoiEngine 技术文档

## 一、职责概述

`HanoiEngine` 是游戏的核心逻辑模块，负责：
- 管理三根柱子的盘片状态
- 校验移动合法性
- 执行移动并更新状态
- 计时（含挑战模式超时检测）
- 胜利/失败判定
- 通过信号通知 UI 层

它**不负责**任何渲染、用户输入处理或持久化。

---

## 二、数据模型

### 2.1 内部状态

```cpp
std::array<std::vector<int>, 3> m_pegs;  // 三根柱子
int m_diskCount;   // 盘片总数（3～7）
int m_moves;       // 已走步数
int m_elapsedMs;   // 已用毫秒数
int m_timeLimitMs; // 挑战模式时限
State m_state;     // Idle / Playing / Won / Lost
Mode m_mode;       // Free / Challenge / Demo
```

### 2.2 盘片表示

每个盘片用一个整数表示，编号规则：

| 编号 | 含义 | 宽度占比 |
|------|------|----------|
| 1 | 最小盘片（顶层） | 12% |
| 2 | | 16% |
| 3 | | 20% |
| 4 | | 24% |
| 5 | | 28% |
| 6 | | 32% |
| 7 | 最大盘片（底层） | 36% |

**关键约定：**
- 柱子用 `std::vector<int>` 存储，`push_back` = 放在顶部，`pop_back` = 取走顶部
- `pegs[0]` = A 柱（起始柱），`pegs[2]` = C 柱（目标柱）
- `back()` 始终是栈顶元素，即当前可见的最小盘片
- 编号越大盘片越大，编号越小越轻

### 2.3 初始化示例（n=3）

```
reset(3) 后:
  m_pegs[0] = [3, 2, 1]
  m_pegs[1] = []
  m_pegs[2] = []
```

栈底（索引0）= 最大盘片 3，栈顶（back）= 最小盘片 1。

### 2.4 状态机

```
         reset(n)          start()
Idle ─────────────> Idle ────────> Playing
    (重设盘片)        (就绪)         │
                                    │
                           ┌────────┴────────┐
                           │                 │
                     isWon()          tickElapsed()
                           │         超时(m_challenge)
                           ▼                 ▼
                         Won               Lost
```

---

## 三、公共接口详解

### 3.1 生命周期

```cpp
void reset(int diskCount);
```
- 清空三根柱子
- 将所有盘片按从大到小放到 A 柱（peg 0）
- 盘数限制在 3～7（`std::clamp`）
- 重置步数、计时、状态为 `Idle`
- **不**发射信号

```cpp
void start();
```
- 将状态从 `Idle` 切换为 `Playing`
- 重置步数和计时
- 发射 `stateChanged(Playing)`

```cpp
void setMode(Mode mode);
void setTimeLimit(int seconds);
```
- `setMode` 可在任何时调用，不影响运行中状态
- `setTimeLimit` 单位秒，内部转毫秒存储；仅在 `Challenge` 模式生效

### 3.2 移动

```cpp
bool canMove(int from, int to) const;
```
纯查询，不修改状态。检查条件：

| 检查项 | 非法条件 |
|--------|----------|
| 自移 | `from == to` |
| 越界 | `from/to < 0` 或 `> 2` |
| 空柱 | `m_pegs[from].empty()` |
| 大盘压小盘 | `movingDisk > targetDisk` |

```cpp
void move(int from, int to);
```
- 先调用 `canMove`，非法则静默返回
- 合法时：从源柱 `pop_back`，推入目标柱 `push_back`
- 步数 `m_moves++`
- 发射 `moveExecuted(from, to)`
- 检查胜利，胜利则设状态为 `Won` 并发射 `stateChanged(Won)`

```cpp
bool tryMove(int from, int to);
```
封装了"检查 + 执行 + 错误反馈"：
- `from == to` → 返回 `false`
- `canMove` 非法 → 发射 `invalidMoveAttempted(from, to)`，返回 `false`
- 合法 → 调用 `move(from, to)`，返回 `true`

**GameScreen 的鼠标/键盘交互全部通过 `tryMove` 执行。**

### 3.3 查询

```cpp
int topDisk(int peg) const;
```
返回指定柱子的栈顶盘片编号。柱子为空时返回 0。

```cpp
int diskCount(int peg) const;
```
返回指定柱子上的盘片数量。

```cpp
const std::vector<int>& peg(int index) const;
```
返回柱子的完整盘片数组引用（只读）。UI 层通过此接口获取当前状态进行绘制。

```cpp
int moves() const;
int diskCount() const;
State state() const;
Mode mode() const;
int elapsedMs() const;
int timeLimitMs() const;
```
全部内联访函数，零开销。

### 3.4 计时

```cpp
void tickElapsed(int ms);
```
- 仅在 `Playing` 状态生效
- 累加已用毫秒
- **Challenge 模式**下，超过时限时：
  1. 设状态为 `Lost`
  2. 发射 `stateChanged(Lost)`
  3. 发射 `timeExpired()`

GameScreen 每 100ms 调用一次此函数。

### 3.5 胜利判定

```cpp
bool isWon() const;
```
条件：A 柱不为空时全到 C 柱。
```cpp
return !m_pegs[0].empty() == false  // 实际是 m_pegs[0].empty()
    && m_pegs[1].empty()
    && m_pegs[2].size() == m_diskCount;
```

注意写法：`!m_pegs[0].empty() == false` 等价于 `m_pegs[0].empty()` — 起始柱为空。

### 3.6 最优步数

```cpp
int optimalMoves() const;
```
返回 `(1 << m_diskCount) - 1`，即 `2^n - 1`（n 盘汉诺塔的最优解）。

---

## 四、信号定义

```cpp
void stateChanged(State newState);
```
状态发生改变时发射。GameScreen 连接此信号来：隐藏模式选择、显示得分结果、处理失败。

```cpp
void moveExecuted(int from, int to);
```
每次成功移动后发射。GameScreen 连接此信号来更新 HUD 步数显示。

```cpp
void invalidMoveAttempted(int from, int to);
```
`tryMove` 检测到非法移动时发射。GameScreen 连接此信号来显示红色箭头和错误提示。

```cpp
void timeExpired();
```
挑战模式超时时发射。GameScreen 连接此信号来显示"挑战失败"覆盖层。

---

## 五、信号/槽连接关系（GameScreen 视角）

```
HanoiEngine              GameScreen
───────────              ──────────
stateChanged(state) ──→  onStateChanged(state)
  ├─ Playing             ├─ hideModeSelect(), start timer
  ├─ Won                 ├─ stop timer, 显示得分结果
  └─ Lost                └─ stop timer, 显示失败覆盖层

moveExecuted(from, to) ─→ updateHUD()        // 更新步数显示

invalidMoveAttempted ───→ showArrow(red)      // 红色非法箭头

timeExpired() ──────────→ onStateChanged(Lost) // 超时处理
```

---

## 六、与 AutoSolver 的关系

`AutoSolver` 是独立的求解器，不依赖 `HanoiEngine`：

```cpp
class AutoSolver {
    void solve(int n, int from, int to, int aux);  // 递归生成移动序列
    bool hasNext() const;                           // 还有下一步
    QPair<int, int> next();                         // 取下一步 (from, to)
    int totalSteps() const;                         // 总步数 = 2^n - 1
    int currentStep() const;                        // 当前进度
    void reset();                                   // 重置迭代器
};
```

**使用示例：**
```cpp
AutoSolver solver;
solver.solve(5, 0, 2, 1);  // 5 盘片从 A(0) 移到 C(2)，B(1) 辅助

while (solver.hasNext()) {
    auto [from, to] = solver.next();
    // 用 from, to 调用 engine.tryMove(from, to)
}
```

GameScreen 的演示模式实现：
1. `onDemoStart` → `solver->solve()` → 启动 `m_demoTimer`（每 500ms 触发）
2. 每次 tick 调用 `solver->next()` → `tryMove(from, to)`
3. 无下一步时停止计时，恢复界面

---

## 七、与 ScoreCalculator 的关系

`ScoreCalculator` 是纯静态工具类，不依赖 Engine：

```
ScoreCalculator::calculate(disks, moves, timeMs, mode) → int score
```

公式：
```
floorScore = 1000
diskBonus = disks² × 500
timeBonus = (recommendedTime - actualTime) / recommendedTime × 2000
subtotal = floorScore + diskBonus + timeBonus
final = mode == "challenge" ? subtotal × 1.5 : subtotal
```

GameScreen 在通关时用 Engine 数据调用 ScoreCalculator 计算得分。

---

## 八、不做什么（边界明确）

| 不负责 | 由谁负责 |
|--------|----------|
| 盘片绘制 | TowerWidget (QPainter) |
| 用户输入 | GameScreen + TowerWidget (event) |
| 得分计算 | ScoreCalculator（纯静态类） |
| 自动求解 | AutoSolver（独立递归） |
| 排行榜持久化 | LeaderboardDAO（XOR 加密 JSON） |
| 界面动画 | AnimationManager（单例） |
| 计时器调度 | GameScreen（QTimer） |
| 演示模式控制 | GameScreen（m_demoTimer + m_demoStartTimer） |

---

## 九、单元测试思路

由于 HanoiEngine **不依赖 QApplication**，可直接构造测试：

```cpp
// 不需要 main.cpp，不需要 QApplication
HanoiEngine engine;
engine.reset(3);
engine.setMode(HanoiEngine::Mode::Free);
engine.start();

// 初始状态
assert(engine.state() == HanoiEngine::State::Playing);
assert(engine.diskCount(0) == 3);
assert(engine.diskCount(1) == 0);
assert(engine.diskCount(2) == 0);
assert(engine.moves() == 0);

// 合法移动
assert(engine.canMove(0, 1));  // A → B
assert(engine.tryMove(0, 1));
assert(engine.moves() == 1);
assert(engine.diskCount(0) == 2);  // A 柱剩 2 盘
assert(engine.diskCount(1) == 1);  // B 柱有 1 盘

// 非法移动（大盘不能放小盘上）
assert(!engine.canMove(1, 0));     // 1 不能放 3 上
assert(!engine.tryMove(1, 0));     // 返回 false

// 完成求解（3 盘的最优解是 7 步）
engine.tryMove(1, 2);  // 1→C
engine.tryMove(0, 1);  // 2→B
...  // 继续 7 步
assert(engine.state() == HanoiEngine::State::Won);
assert(engine.moves() == 7);
```
