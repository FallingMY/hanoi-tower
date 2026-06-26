# Prompt: 修复汉诺塔键盘交互 & 排除演示模式计分

## 项目位置
`~/agent-workspace/projects/hanoi-tower/`

## 任务 1：修正鼠标交互中的 handleMove bug

**文件**: `src/screens/GameScreen.cpp`

当前 `handleMove(int from, int to)` 中 `to` 参数被 `Q_UNUSED(to)` 忽略，导致 `m_needsConfirm` 状态下从 `m_tower->selectedPeg()` 移动到 `from` 的逻辑虽然碰巧能用（鼠标点击时 from 就是目标柱），但语义错误。

**无需改动**——实际测试中鼠标交互工作正常。但需要确保键盘交互也能走通。

## 任务 2：添加键盘 Space 确认移动

**文件**: `src/screens/GameScreen.cpp` 和 `src/screens/GameScreen.h`

GameScreen 缺少对空格键的处理。当前键盘左右键在 TowerWidget 中设置 `m_targetPeg`，但空格键没有触发实际的 `tryMove`。

在 `GameScreen` 中重写 `keyPressEvent`：

```cpp
// 在 GameScreen.h 中添加：
protected:
    void keyPressEvent(QKeyEvent *event) override;

// 在 GameScreen.cpp 中实现：
void GameScreen::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Space) {
        if (m_engine->state() == HanoiEngine::State::Playing && !m_pauseOverlay->isVisible()) {
            int target = m_tower->targetPeg();
            if (m_needsConfirm && target >= 0) {
                // 尝试从当前选中的柱子移动到 target
                if (m_engine->tryMove(m_tower->selectedPeg(), target)) {
                    m_tower->animateMove(m_tower->selectedPeg(), target, nullptr);
                    m_tower->setPegState(0, m_engine->peg(0));
                    m_tower->setPegState(1, m_engine->peg(1));
                    m_tower->setPegState(2, m_engine->peg(2));
                    m_needsConfirm = false;
                    m_tower->clearSelection();
                } else {
                    m_tower->showArrow(m_tower->selectedPeg(), target, false);
                    m_lblStatus->setStyleSheet("color: #D90429;");
                    m_lblStatus->setText("❌ 不能放在更小的盘片上");
                }
            } else if (!m_needsConfirm) {
                // 没有选中盘片时，Space 选中当前键盘焦点的柱子
                int focusPeg = m_tower->targetPeg();
                if (focusPeg >= 0 && !m_engine->peg(focusPeg).empty()) {
                    m_tower->setSelectedPeg(focusPeg);
                    m_needsConfirm = true;
                    m_lblStatus->setStyleSheet("color: #FFB703;");
                    m_lblStatus->setText("选择目标柱子");
                }
            }
        }
        return;
    }
    QWidget::keyPressEvent(event);
}
```

同时确保 `m_tower` 能接收到按键事件——在构造函数中加 `setFocusProxy(m_tower)` 或 `m_tower->setFocus()`。

## 任务 3：键盘选中 PEG 的视觉高亮

**文件**: `src/game/TowerWidget.h` 和 `src/game/TowerWidget.cpp`

当前 `TowerWidget::keyPressEvent` 用左右键设置 `m_targetPeg`，但画面上没有视觉反馈。

### 在 TowerWidget 中添加高亮绘制逻辑

在 `drawPeg` 方法中，如果当前 peg 的 index 等于 `m_targetPeg` 且 `m_targetPeg >= 0`，在柱子顶部画一个金色/蓝色的高亮环：

```cpp
void TowerWidget::drawPeg(QPainter &p, const PegVisual &pv)
{
    // ... 现有画柱代码 ...

    // 键盘选中的柱子高亮
    if (m_targetPeg >= 0 && pv.pegIndex == m_targetPeg) {
        double w = width();
        double h = height();
        // 在柱子顶部画一个高亮圆环
        QPen highlightPen(QColor("#3A86FF"), w * kPegWidth * 2);
        p.setPen(highlightPen);
        double ringSize = w * 0.04;
        p.drawEllipse(pv.topCenter, ringSize, ringSize);
        // 恢复笔触
        p.setPen(QPen(QColor("#8D99AE"), w * kPegWidth, Qt::SolidLine, Qt::RoundCap));
    }
}
```

### 修改 keyPressEvent 确保左右键循环所有三柱

```cpp
void TowerWidget::keyPressEvent(QKeyEvent *event)
{
    int current = m_targetPeg;
    if (current < 0) current = 0;

    if (event->key() == Qt::Key_Left) {
        m_targetPeg = (current + 2) % 3;  // 向左循环
        update();
    } else if (event->key() == Qt::Key_Right) {
        m_targetPeg = (current + 1) % 3;  // 向右循环
        update();
    } else if (event->key() == Qt::Key_Space) {
        // 交给 GameScreen 处理（通过 event propagation）
        return;  // 不处理，让事件传递到父 widget
    }
    // 不调用 QWidget::keyPressEvent，防止事件继续传递
    // 但需要让 Space 能传递到 GameScreen
}
```

**关键点**:左右键循环 0→1→2→0，且有 `m_targetPeg` 初始化为 0。

## 任务 4：演示模式不计入排行榜

**文件**: `src/screens/GameScreen.cpp`，`onStateChanged` 方法

当前，任意模式通关都会发射 `gameCompleted` 信号。演示模式不应该记录成绩。

在 `onStateChanged` 的 winning 分支中，检查 `m_engine->mode()`，如果是 `HanoiEngine::Mode::Demo` 则不 emit `gameCompleted`：

```cpp
void GameScreen::onStateChanged(HanoiEngine::State state)
{
    if (state == HanoiEngine::State::Won) {
        m_gameTimer->stop(); m_demoTimer->stop(); m_demoRunning = false;
        m_lblStatus->setStyleSheet("color: #06D6A0;");
        m_lblStatus->setText("🎉 通关！");

        // 演示模式不计入排行榜
        if (m_engine->mode() == HanoiEngine::Mode::Demo) {
            return;  // 不发射 gameCompleted，直接返回
        }

        int score = ScoreCalculator::calculate(...);
        ...
        emit gameCompleted(...);
    }
}
```

## 验证方式

```bash
cd ~/agent-workspace/projects/hanoi-tower/build
cmake .. -DCMAKE_PREFIX_PATH=/opt/anaconda3/lib/cmake/Qt5
make -j$(sysctl -n hw.logicalcpu)
./hanoi-tower
```

1. **键盘交互**: 按左右键→柱子顶部应出现蓝色高亮环→按 Space 选中→左右键移到目标柱→按 Space 确认移动
2. **鼠标交互**: 点击柱子→盘片悬浮→点击目标柱→盘片移动（应和之前一样工作）
3. **演示不计分**: 选"演示模式"→跑完→不应弹出得分画面，也不应写入排行榜
