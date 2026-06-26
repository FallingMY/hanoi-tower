# 汉诺塔项目说明（面向老师）

## 项目概述

这是一个基于 C++17 和 Qt 5.15 框架开发的汉诺塔图形化小游戏，具备完整的游戏逻辑、三种游戏模式、像素风格界面以及动画效果。

- **编程语言**: C++17
- **界面框架**: Qt 5.15 Widgets + OpenGL
- **构建工具**: CMake
- **代码量**: 约 4500 行 C++，7 份设计文档
- **开发周期**: 文档驱动，分 4 个阶段 17 个任务实现

## 核心功能

| 功能 | 说明 |
|------|------|
| 三种模式 | 自由模式（自定盘数、不限时）、挑战模式（随机盘数、限时）、演示模式（自动求解） |
| 双输入 | 鼠标点击 + 键盘方向键/空格 |
| 得分系统 | 基础分 + 盘数指数加成 + 时间奖励，挑战模式 ×1.5 倍率 |
| 排行榜 | XOR 加密 JSON 持久化，分自由/挑战双榜 |
| 像素风格 | Ark Pixel 12px 字体，1px 立体边框规则，自绘 UI |
| 动态背景 | GLSL 着色器实时生成分形噪声 + 湍流位移 + 渐变映射动画 |
| 动画系统 | 盘片移动、箭头缩放、界面切换、得分滚动，支持 1x~5x 速度调节 |

## 架构亮点

### 1. 文档驱动开发

先完成 7 份设计文档（架构、UI 规范、得分算法、动画系统、存储格式、Shader 设计、实施计划），再按文档编码。文档在项目中始终与代码同步。

### 2. 游戏逻辑与 UI 分离

`HanoiEngine` 是纯 C++ 类，不依赖 Qt——可以在控制台单独测试。`TowerWidget` 负责渲染和交互，从 Engine 读取状态并绘制。

### 3. 动画系统可配置

`AnimationManager` 是一个全局单例，所有动画时长都经过速度倍率调整。用户在设置页可选择 1x/1.5x/2x/3x/5x，无需修改任何代码。

### 4. OpenGL 背景 + Qt 控件混搭

`PixelBackground`（QOpenGLWidget）作为中央控件，`AnimatedStackedWidget` 作为其子控件，实现了 GLSL 生成的动态背景与常规 Qt 控件的叠加渲染，这是 macOS 上 Qt 的正确用法。

### 5. 三态交互

鼠标交互使用三状态机：空闲 → 已选中（盘片悬浮）→ 箭头预览（鼠标悬浮触发）→ 点击执行。键盘则简化为两态：选中 → Space 直接移动。

## 如何运行

```bash
cd ~/agent-workspace/projects/hanoi-tower/build
cmake .. -DCMAKE_PREFIX_PATH=/opt/anaconda3/lib/cmake/Qt5
make -j$(sysctl -n hw.logicalcpu)
./hanoi-tower
```

---

## 如果老师要求增加功能

### 原则

面对功能扩展请求，不要直接说"做不了"，而是先分析影响范围，给出合理的实现方案和预估工作量。以下是一些常见扩展的应对策略。

### 常见扩展及应对

#### Q: 增加音效

回答："可以。Qt 的 `QSoundEffect` 或 `QMediaPlayer` 支持播放 WAV/MP3。可以在 `HanoiEngine::moveExecuted` 信号触发时播放盘片移动音，`stateChanged(Won)` 时播放通关音。需要准备约 3-5 个短音效文件，代码改动量约 100 行。"

技术要点：`QSoundEffect` 支持异步播放，不影响 UI 流畅度。资源文件通过 `.qrc` 嵌入。

#### Q: 增加更多盘数（最高 10 盘）

回答："可以。目前限制为 3-7 盘是 UI 上的 SpinBox 范围。修改 `m_spinDisks->setRange(3, 10)` 即可。挑战模式的时间表和得分公式中的参考时间表需要扩展数组到 10 项。约改动 5 行代码。"

潜在问题：n=10 最优步数 1023，手动玩可能需要 10-15 分钟，挑战模式时限要设到 600s（10min）。

#### Q: 增加多人/双人模式

回答："需要较大改动。当前架构中 `HanoiEngine` 只管理单一棋盘。双人模式需要：
1. 一个屏幕两个棋盘（分屏），或轮流操作
2. 各自的计时器和计步器
3. 可能涉及网络对战（需要额外的网络层）

如果只是"两人轮流在同一台电脑上解同一道题比步数"，可以在 `GameScreen` 增加玩家切换逻辑，存储多个玩家状态。预计 300-500 行改动。"

建议：先确认老师想要的是"竞争模式"还是"合作模式"，这决定了架构方向。

#### Q: 增加悔棋（Undo）功能

回答："可以。在 `HanoiEngine` 中添加 `QVector<Move>` 历史栈。每次 `tryMove` 成功时 push，`undo()` 时 pop 并反向恢复。TowerWidget 需要增加一个"撤销"按钮，触发重绘。约 80 行改动。"

```cpp
struct Move { int from; int to; };
QVector<Move> m_history;

void undo() {
    if (m_history.isEmpty()) return;
    Move m = m_history.pop_back();
    m_pegs[m.from].push_back(m_pegs[m.to].back());
    m_pegs[m.to].pop_back();
    m_moves--;
    emit moveExecuted(m.to, m.from); // 反向
}
```

#### Q: 增加图形界面美化（换皮肤）

回答："可以使用 Qt 样式表（QSS）来实现主题切换。目前项目中已经有一个 QSS 字符串 `kGlobalStyleSheet`。新增皮肤只需：
1. 准备另一套 QSS 字符串（不同的色值、字体）
2. 在设置页增加主题下拉框
3. 切换时 `qApp->setStyleSheet(newTheme)`

如果需要更换盘片贴图，可以用 SVG 或 PNG 替代目前 `drawDisks` 中的矩形绘制。每套皮肤只需 1 个 QSS 文件 + 少量贴图。约 100-200 行改动。"

#### Q: 增加联网排行榜

回答："需要服务端支持。有两种方案：
1. **轻量级**：使用一个公共的 JSONBin/Gist 作为排行榜后端，LeaderboardDAO 改为 HTTP POST/GET。
2. **完整方案**：用 Node.js/Flask 写一个简单的 REST API 服务器，客户端通过 `QNetworkAccessManager` 通信。

对于课程项目，方案 1 更现实。需要在项目设置中增加一个"上传成绩"按钮。改动集中在 `LeaderboardDAO`，增加网络层，约 150 行。"

#### Q: 增加教学/引导模式

回答："可以在演示模式基础上扩展。演示模式已经实现了自动求解，可以改为"逐步引导"：每走一步后等待玩家操作，如果玩家走错则提示。需要：
1. `AutoSolver` 生成最优解序列
2. 每步后比较玩家移动与最优解，偏离时给出提示
3. 可以增加高亮提示下一步该移动哪个盘片

约 200 行改动，主要在 `GameScreen` 中增加引导逻辑。"

#### Q: 移植到移动端（Android/iOS）

回答："Qt 5.15 支持 Android 和 iOS 编译。主要改动：
1. 屏幕尺寸适配：目前固定 900×600，需要改为自适应布局
2. 触摸交互：鼠标事件自动映射为触摸事件，但 hover 功能需要替代方案（箭头预览改为长按）
3. 性能：OpenGL shader 在移动端 GPU 上可能需降低 fBM 层数

CMake 层面只需在 Qt 的 AndroidKit/iOSKit 中重新编译。改动量中等，约 300 行。"

#### Q: 提交不了，代码有问题

回答策略：

1. **如果是编译报错**：先看 CMakeCache.txt 确认 Qt 路径正确，确认 `CMAKE_PREFIX_PATH` 指向你的 Qt 安装目录
2. **如果是运行崩溃**：通过 Qt Creator 调试，或在代码中加 `qDebug()` 输出到控制台。关键的信号/槽连接可以用 `QObject::connect` 的返回值检查是否成功
3. **如果是逻辑错误**：`HanoiEngine` 可以单独写单元测试——不创建 QApplication，直接构造 Engine 并调用 reset/move/isWon

## 展示建议

向老师展示时，建议按以下顺序：

1. **启动程序** → 展示像素风主页 + 动态背景（视觉效果抓眼球）
2. **自由模式** → 快速演示鼠标操作（点击→选中→hover→点击执行），展示箭头动画
3. **键盘操作** → 左右键切换柱子 + Space，展示蓝色高亮环
4. **演示模式** → 选 5 盘，展示自动求解过程
5. **排行榜** → 通关后展示得分和排行榜
6. **设置页** → 展示动画速度切换

如果老师问到技术细节，重点提：

- **GLSL shader 实现动态背景**（图形学知识）
- **文档驱动开发流程**（工程方法）
- **信号/槽解耦架构**（软件设计）
- **XOR 加密持久化**（安全性考量）

---

## 附录：项目结构

```
hanoi-tower/
├── CMakeLists.txt          # 构建配置
├── doc/                    # 7 份设计文档
├── resources/              # 字体、Shader、图标
├── src/
│   ├── main.cpp            # 入口
│   ├── MainWindow          # 主窗口
│   ├── ScreenManager       # 页面管理
│   ├── game/               # 游戏核心
│   │   ├── HanoiEngine     # 逻辑引擎
│   │   ├── TowerWidget     # 画面渲染
│   │   ├── AutoSolver      # 自动求解
│   │   └── ScoreCalculator # 得分计算
│   ├── screens/            # 5 个页面
│   ├── widgets/            # 可复用控件
│   ├── shaders/            # OpenGL 封装
│   └── data/               # 数据持久化
└── build/                  # 编译输出
```
