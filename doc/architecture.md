# 汉诺塔程序技术架构文档

## 一、程序入口与启动流程

```
main()                           // src/main.cpp
├── QApplication 初始化
├── 加载全局 QSS 样式表（像素风配色）
├── 加载 Ark Pixel 12px 字体
├── 创建 MainWindow (900×600)
│   ├── PixelBackground (QOpenGLWidget)
│   │   └── GLSL shader: fBM 噪声 → 湍流位移 → 渐变映射 → 像素化
│   └── AnimatedStackedWidget (QStackedWidget)
│       ├── [0] StartScreen
│       ├── [1] GameScreen
│       ├── [2] ScoreResultScreen
│       ├── [3] LeaderboardScreen
│       └── [4] SettingsScreen
├── ScreenManager 初始化
│   └── 连接各 Screen 之间的信号/槽
├── window.show()
└── app.exec()                   // 进入事件循环
```

### 关键设计决策

**OpenGL 背景作为父控件**：`PixelBackground` 是 `setCentralWidget` 的主体，`AnimatedStackedWidget` 是其子控件。这确保了 GL 渲染在底层，Qt 控件绘制在上层，不会互相遮挡——这是 macOS 上 QOpenGLWidget 的正确用法。

**ScreenManager 解耦**：ScreenManager 不继承 QWidget，而是管理 QStackedWidget 中的页面切换。每个 Screen 只通过信号告知 ScreenManager 意图（"我要去排行榜"），由 ScreenManager 执行页面切换。

---

## 二、模块详解

### 2.1 游戏核心引擎 (`src/game/`)

```
HanoiEngine (QObject)
├── m_pegs[3]                    // std::array<std::vector<int>, 3>
│   └── 每个 peg 存储盘片编号，back()=栈顶=最小盘片
├── reset(n)                     // n 个盘片全部放到 peg 0
├── canMove(from, to)            // 合法移动校验
├── tryMove(from, to)            // 尝试移动 + 信号发射
├── isWon()                      // 所有盘片在 peg 2
├── tickElapsed(ms)              // 计时，挑战模式超时触发 Lost
│
│   State: Idle → Playing → Won/Lost
│   Mode:   Free / Challenge / Demo
│
└── 信号: stateChanged, moveExecuted, invalidMoveAttempted, timeExpired
```

**数据表示**：盘片编号 1(最小) ~ n(最大)，栈底=最大，栈顶=最小。移动时只能将较小盘片放到较大盘片上。

**AutoSolver**：递归汉诺塔算法，生成 `QVector<QPair<int,int>>` 移动序列，通过迭代器接口逐步消费。

### 2.2 游戏画面渲染 (`src/game/TowerWidget.cpp`)

```
TowerWidget (QWidget, 自绘)
├── paintEvent()
│   ├── drawBase()       // 水平底座，#24242C
│   ├── drawPeg()        // 三根竖柱，#8D99AE
│   ├── drawDisks()      // 盘片 + 1px 阴影 + 1px 高光
│   ├── drawLabels()     // A/B/C 标签
│   └── drawArrow()      // 选中 → 目标 弧形箭头
│       └── 缩放动画: arrowScale 0.5→1.0, OutCubic
│
├── mousePressEvent → signal pegClicked(peg)
├── mouseMoveEvent  → signal pegHovered(peg)   // 鼠标悬浮预览
└── keyPressEvent  → 左右键切换 m_targetPeg
```

### 2.3 动画管理器 (`src/widgets/AnimationManager.cpp`)

```
AnimationManager (singleton)
├── adjustedDuration(baseMs)     // baseMs / speedMultiplier
├── animateOpacity()             // QGraphicsOpacityEffect 动画
├── animatePos()                 // 位置动画
└── staggerGroup()               // 带延迟的并行动画组
    └── 速度读取自 SettingsStore
```

### 2.4 渲染管线 (GLSL Shader)

```
background.frag
├── 像素化: UV 对齐到低分辨率网格 (≈160×90)
├── 湍流位移: 2D 向量噪声场 (独立 x/y 种子)
├── fBM 噪声: 5 层 3D Simplex noise
├── 渐变映射: deep blue → mid blue → cyan
└── Posterize: 6 级量化
```

### 2.5 数据持久化

```
LeaderboardDAO
├── load() → decrypt(JSON)      // XOR 解密
├── save() → encrypt(JSON)      // XOR 加密
├── addEntry(mode, entry)       // 自动排序并持久化
└── bestChallengeDisks()        // 挑战模式最高盘数

SettingsStore (QSettings wrapper)
├── animationSpeed()            // 1.0 / 1.5 / 2.0 / 3.0 / 5.0
└── setAnimationSpeed(double)
```

---

## 三、交互流程详解

### 鼠标操作

```
点击柱子 A → m_needsConfirm=true, 盘片悬浮
   ↓
鼠标移到柱子 B → pegHovered(B)
   ├── canMove(A,B)? → showArrow(A→B, 绿色, 缩放动画)
   └── !canMove(A,B)? → showArrow(A→B, 红色)
   ↓
点击柱子 B → onPegClicked(B)
   ├── B == A? → 取消选中
   ├── tryMove(A,B)? → animateMove, 更新状态
   └── !tryMove(A,B)? → 错误提示
```

### 键盘操作

```
左右键 → 循环切换 m_targetPeg (0→1→2→0)
   ↓ 柱子顶部蓝色高亮环
Space (未选中) → 选中当前高亮柱子的顶盘
Space (已选中, 目标≠源) → 直接 tryMove
Space (已选中, 目标==源) → 取消选中
```

### 演示模式

```
选择演示模式 → startPlaying()
   → 禁用 TowerWidget 交互
   → 显示 "演示即将开始..."
   → 1 秒后 m_demoStartTimer 触发
   → AutoSolver 逐步执行所有移动
   → 完成时恢复交互，不计入排行榜
```

---

## 四、类对象构造图

```
main.cpp
 │
 ├─ QApplication
 │
 └─ MainWindow (QMainWindow) ───────────────────────┐
    │                                                │
    ├─ PixelBackground (QOpenGLWidget, centralWidget)│
    │   └─ QTimer (16ms, 60fps)                      │
    │   └─ QOpenGLShaderProgram (vert + frag)        │
    │                                                │
    └─ AnimatedStackedWidget (child of PixelBg) ─────┤
       └─ ScreenManager ──────────────────────────┐  │
          │                                        │  │
          ├─ StartScreen ──────────────────────────┘  │
          │   ├─ QLabel (logo)                        │
          │   └─ 3× QPushButton (text-only menu)      │
          │                                           │
          ├─ GameScreen ──────────────────────────────┤
          │   ├─ HanoiEngine                          │
          │   ├─ AutoSolver                           │
          │   ├─ TowerWidget (自绘)                    │
          │   ├─ Mode Select Panel (覆盖层)            │
          │   ├─ Pause Overlay (覆盖层)                │
          │   ├─ 3× QTimer (game/demo/demoStart)      │
          │   └─ QPushButton (退出/重置)               │
          │                                           │
          ├─ ScoreResultScreen                        │
          │   └─ QVariantAnimation (得分滚动)           │
          │                                           │
          ├─ LeaderboardScreen                        │
          │   ├─ DAO → LeaderboardDAO                 │
          │   └─ QTableWidget                         │
          │                                           │
          └─ SettingsScreen                           │
              └─ SettingsStore (singleton) ───────────┘
```

---

## 五、信号/槽网络

```
StartScreen::startGameClicked  ──→ ScreenManager::goToGame
StartScreen::leaderboardClicked──→ ScreenManager::goToLeaderboard
StartScreen::settingsClicked    ──→ ScreenManager::goToSettings

GameScreen::gameCompleted ──→ ScreenManager::goToResult
                            ──→ LeaderboardDAO::addEntry
GameScreen::backToStart   ──→ ScreenManager::goToStart

ScoreResultScreen::retryClicked     ──→ GameScreen::startGame
ScoreResultScreen::backToStartClicked──→ ScreenManager::goToStart

HanoiEngine::stateChanged ──→ GameScreen::onStateChanged
HanoiEngine::moveExecuted ──→ GameScreen::updateHUD
HanoiEngine::invalidMove  ──→ TowerWidget::showArrow(red)

TowerWidget::pegClicked  ──→ GameScreen::onPegClicked
TowerWidget::pegHovered  ──→ GameScreen → TowerWidget::showArrow

SettingsStore::animationSpeedChanged ──→ AnimationManager::setSpeedMultiplier
```

---

## 六、依赖关系

```
HanoiTower
├── Qt 5.15 (Widgets + OpenGL)
├── CMake 3.16+
├── C++17
└── Ark Pixel 12px Font (resource, bundled)
```

无其他外部依赖。所有 UI 控件均为自绘（QPainter）或 QWidget 组合。
