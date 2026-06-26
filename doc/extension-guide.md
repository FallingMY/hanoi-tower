# 功能扩展应对方案（面向开发者）

如果老师提出增加功能，以下是一些常见扩展的实现方案和预估工作量。

## 原则

先分析影响范围，给出合理的实现方案和预估工作量，不要直接说"做不了"。

---

## 增加音效

**可以。** Qt 的 `QSoundEffect` 或 `QMediaPlayer` 支持播放 WAV/MP3。

方案：
- `HanoiEngine::moveExecuted` 信号触发时播放盘片移动音
- `stateChanged(Won)` 时播放通关音
- 需要准备约 3-5 个短音效文件

技术要点：`QSoundEffect` 支持异步播放，不影响 UI 流畅度。资源文件通过 `.qrc` 嵌入。

**预估工作量：约 100 行**

---

## 增加更多盘数（最高 10 盘）

**可以。** 目前限制为 3-7 盘是 UI 上的 SpinBox 范围。

方案：
- 修改 `m_spinDisks->setRange(3, 10)`
- 扩展挑战模式时间表数组和得分参考时间表到 10 项

潜在问题：n=10 最优步数 1023，手动玩可能需要 10-15 分钟，挑战模式时限要设到 600s（10min）。

**预估工作量：约 5 行**

---

## 增加双人模式

需要较大改动。当前架构中 `HanoiEngine` 只管理单一棋盘。

方案：
1. **分屏对战**：一个屏幕两个棋盘，各自的计时器/计步器
2. **轮流竞速**：同一棋盘，比谁步数少
3. **网络对战**：需要额外的网络层（QTcpSocket）

建议先确认老师想要的是"竞争模式"还是"合作模式"，这决定了架构方向。

**预估工作量：300-500 行**

---

## 增加悔棋（Undo）

**可以。** 在 `HanoiEngine` 中添加历史栈。

```cpp
struct Move { int from; int to; };
QVector<Move> m_history;

void undo() {
    if (m_history.isEmpty()) return;
    Move m = m_history.pop_back();
    m_pegs[m.from].push_back(m_pegs[m.to].back());
    m_pegs[m.to].pop_back();
    m_moves--;
    emit moveExecuted(m.to, m.from); // 反向通知 UI
}
```

TowerWidget 需要增加一个"撤销"按钮，触发重绘。

**预估工作量：约 80 行**

---

## 增加换肤（主题切换）

**可以。** 目前项目已经有一个全局 QSS 样式表 `kGlobalStyleSheet`。

方案：
1. 准备另一套 QSS 字符串（不同的色值、字体）
2. 在设置页增加主题下拉框
3. 切换时 `qApp->setStyleSheet(newTheme)`

如果需要更换盘片贴图，可以用 SVG 或 PNG 替代目前 `drawDisks` 中的矩形绘制。每套皮肤只需 1 个 QSS 文件 + 少量贴图。

**预估工作量：约 100-200 行**

---

## 增加联网排行榜

需要服务端支持。有两种方案：

### 方案 A：轻量级
使用公共的 JSONBin/Gist 作为排行榜后端，`LeaderboardDAO` 改为 HTTP POST/GET。无需自建服务器。

### 方案 B：完整 REST API
用 Node.js/Flask 写一个简单的 REST API 服务器，客户端通过 `QNetworkAccessManager` 通信。

对于课程项目，方案 A 更现实。需要在设置中增加一个"上传成绩"按钮。

**预估工作量：约 150 行（方案 A）**

---

## 增加教学/引导模式

可以在演示模式基础上扩展。演示模式已经实现了自动求解。

方案：
1. `AutoSolver` 生成最优解序列
2. 每步后比较玩家移动与最优解，偏离时给出提示
3. 增加高亮提示下一步该移动哪个盘片

**预估工作量：约 200 行**

---

## 移植到移动端（Android/iOS）

Qt 5.15 支持 Android 和 iOS 编译。

主要改动：
1. **屏幕适配**：目前固定 900×600，需要改为自适应布局
2. **触摸交互**：鼠标事件自动映射为触摸事件，但 hover 功能需要替代方案（箭头预览改为长按）
3. **性能**：OpenGL shader 在移动端 GPU 上可能需要降低 fBM 层数（从 5 层降到 3 层）

CMake 层面只需在 Qt 的 AndroidKit/iOSKit 中重新编译。

**预估工作量：约 300 行**

---

## 常见问题排查

### 编译报错
- 确认 `CMAKE_PREFIX_PATH` 指向正确的 Qt 安装目录
- 检查 CMakeCache.txt 中 Qt5 的路径
- Qt 版本至少需要 5.12

### 运行崩溃
- 通过 Qt Creator 调试，或在代码中加 `qDebug()` 输出到控制台
- 关键的信号/槽连接可以用 `QObject::connect` 的返回值检查是否成功
- 检查 OpenGL shader 编译日志（`QOpenGLShader::log()`）

### 逻辑错误
- `HanoiEngine` 可以单独写单元测试——不创建 QApplication，直接构造 Engine 并调用 `reset()`/`tryMove()`/`isWon()`
- `ScoreCalculator` 的得分公式可以写独立测试验证边界情况
