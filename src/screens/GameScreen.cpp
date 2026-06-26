#include "GameScreen.h"
#include "game/ScoreCalculator.h"
#include "widgets/ConfirmButton.h"
#include "widgets/AnimationManager.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFont>
#include <QFontDatabase>
#include <QGraphicsDropShadowEffect>
#include <QPropertyAnimation>
#include <QRandomGenerator>
#include <QKeyEvent>

// Text-style button: no border/background, like StartScreen menu
static const char *kTextBtn = R"(
    QPushButton {
        color: #FFFFFF; background: transparent; border: none; padding: 4px 12px;
    }
    QPushButton:hover { color: #3A86FF; }
)";

// Text button for bottom actions (reset/demo)
static const char *kTextBtnSecondary = R"(
    QPushButton {
        color: #8D99AE; background: transparent; border: none; padding: 4px 12px;
    }
    QPushButton:hover { color: #3A86FF; }
)";

// Mode select option — text-only, like menu
static const char *kModeOpt = R"(
    QPushButton {
        color: #8D99AE; background: transparent; border: none; font-size: 16px;
        padding: 8px 16px;
    }
    QPushButton:checked { color: #3A86FF; }
    QPushButton:hover { color: #FFFFFF; }
)";

GameScreen::GameScreen(QWidget *parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_StyledBackground);
    setStyleSheet("background: transparent;");
    m_engine = std::make_unique<HanoiEngine>(this);
    m_solver = std::make_unique<AutoSolver>(this);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // === Top bar (transparent, text-only) ===
    auto *topBar = new QWidget(this);
    topBar->setStyleSheet("background: transparent;");
    auto *topLayout = new QHBoxLayout(topBar);
    topLayout->setContentsMargins(12, 6, 12, 6);
    topBar->setFixedHeight(32);

    m_btnExit = new QPushButton("← 退出", this);
    m_btnExit->setStyleSheet(kTextBtn);
    // Add drop shadow for depth
    auto *exitShadow = new QGraphicsDropShadowEffect(m_btnExit);
    exitShadow->setBlurRadius(4); exitShadow->setOffset(1, 2);
    exitShadow->setColor(QColor(0, 40, 100, 160));
    m_btnExit->setGraphicsEffect(exitShadow);

    m_lblMoves = new QLabel("步数: 0", this);
    m_lblTimer = new QLabel("时间: 00:00", this);
    m_lblMode = new QLabel("", this);
    for (auto *lbl : {m_lblMoves, m_lblTimer, m_lblMode}) {
        lbl->setStyleSheet("color: #FFFFFF; padding: 4px;");
        lbl->setFont(QFont("Ark Pixel 12px Prop zh_cn", 12));
    }

    topLayout->addWidget(m_btnExit);
    topLayout->addStretch();
    topLayout->addWidget(m_lblMode);
    topLayout->addWidget(m_lblMoves);
    topLayout->addWidget(m_lblTimer);

    // === Tower widget ===
    m_tower = new TowerWidget(this);
    setFocusProxy(m_tower);

    // === Bottom bar (transparent, text-only) ===
    auto *bottomBar = new QWidget(this);
    bottomBar->setStyleSheet("background: transparent;");
    auto *bottomLayout = new QHBoxLayout(bottomBar);
    bottomLayout->setContentsMargins(12, 4, 12, 4);
    bottomBar->setFixedHeight(32);

    m_lblStatus = new QLabel("点击柱子选择盘片", this);
    m_lblStatus->setStyleSheet("color: #8D99AE; font-size: 14px; padding-bottom: 8px;");
    auto *statusShadow = new QGraphicsDropShadowEffect(m_lblStatus);
    statusShadow->setBlurRadius(8); statusShadow->setOffset(2, 3);
    statusShadow->setColor(QColor(0, 0, 0, 180));
    m_lblStatus->setGraphicsEffect(statusShadow);

    m_btnReset = new QPushButton("重置", this);
    m_btnReset->setStyleSheet(kTextBtnSecondary);
    // Demo button: hidden from user, used internally by demo auto-start
    m_btnDemo = new QPushButton("自动演示", this);
    m_btnDemo->setStyleSheet(kTextBtnSecondary);
    m_btnDemo->hide();

    bottomLayout->addWidget(m_lblStatus);
    bottomLayout->addStretch();
    bottomLayout->addWidget(m_btnReset);

    mainLayout->addWidget(topBar);
    mainLayout->addWidget(m_tower, 1);
    mainLayout->addWidget(bottomBar);

    // === Mode Select (transparent, text-only options) ===
    m_modePanel = new QWidget(this);
    m_modePanel->setAttribute(Qt::WA_StyledBackground);
    m_modePanel->setStyleSheet("background: rgba(18,18,20,0.88);");
    auto *modeLayout = new QVBoxLayout(m_modePanel);
    modeLayout->setAlignment(Qt::AlignCenter);

    auto *panelInner = new QWidget(this);
    panelInner->setFixedSize(320, 380);
    panelInner->setAttribute(Qt::WA_StyledBackground);
    panelInner->setStyleSheet("background: transparent;");
    auto *innerLayout = new QVBoxLayout(panelInner);
    innerLayout->setSpacing(8);
    innerLayout->setContentsMargins(20, 20, 20, 20);
    innerLayout->setAlignment(Qt::AlignCenter);

    auto *titleLabel = new QLabel("选择模式", this);
    titleLabel->setStyleSheet("color: #FFFFFF; font-size: 20px; background: transparent;");
    titleLabel->setAlignment(Qt::AlignCenter);

    m_btnFree = new QPushButton("自由模式 — 自定义盘数，不限时", this);
    m_btnChallenge = new QPushButton("挑战模式 — 系统随机盘数，限时", this);
    m_btnDemoMode = new QPushButton("演示模式 — 自动求解演示", this);

    for (auto *btn : {m_btnFree, m_btnChallenge, m_btnDemoMode}) {
        btn->setCheckable(true);
        btn->setFixedHeight(48);
        btn->setStyleSheet(kModeOpt);
        btn->setCursor(Qt::PointingHandCursor);
    }

    // Disk count row
    auto *diskRow = new QHBoxLayout();
    diskRow->setAlignment(Qt::AlignCenter);
    auto *diskLabel = new QLabel("盘数:", this);
    diskLabel->setStyleSheet("color: #FFFFFF; background: transparent;");

    m_spinDisks = new QSpinBox(this);
    m_spinDisks->setRange(3, 7);
    m_spinDisks->setValue(3);
    m_spinDisks->setStyleSheet(
        "QSpinBox { background: transparent; color: #FFFFFF; border: 1px solid #3A86FF; "
        "  padding: 4px; min-width: 60px; }"
        "QSpinBox::up-button, QSpinBox::down-button { "
        "  background: transparent; border: none; width: 16px; }"
    );

    m_btnRandom = new QPushButton("🎲 随机", this);
    m_btnRandom->setStyleSheet(
        "QPushButton { color: #8D99AE; background: transparent; border: none; }"
        "QPushButton:hover { color: #3A86FF; }"
    );

    diskRow->addWidget(diskLabel);
    diskRow->addWidget(m_spinDisks);
    diskRow->addWidget(m_btnRandom);

    m_btnStart = new QPushButton("开始游戏", this);
    m_btnStart->setEnabled(false);
    m_btnStart->setFixedHeight(48);
    m_btnStart->setStyleSheet(
        "QPushButton { color: #8D99AE; background: transparent; border: none; font-size: 18px; }"
        "QPushButton:hover { color: #3A86FF; }"
        "QPushButton:disabled { color: #24242C; }"
    );

    innerLayout->addWidget(titleLabel);
    innerLayout->addSpacing(20);
    innerLayout->addWidget(m_btnFree);
    innerLayout->addWidget(m_btnChallenge);
    innerLayout->addWidget(m_btnDemoMode);
    innerLayout->addSpacing(16);
    innerLayout->addLayout(diskRow);
    innerLayout->addStretch();
    innerLayout->addWidget(m_btnStart);

    modeLayout->addWidget(panelInner, 0, Qt::AlignCenter);

    // === Pause Overlay (transparent, text-only) ===
    m_pauseOverlay = new QWidget(this);
    m_pauseOverlay->setAttribute(Qt::WA_StyledBackground);
    m_pauseOverlay->setStyleSheet("background: rgba(18,18,20,0.80);");
    auto *pauseLayout = new QVBoxLayout(m_pauseOverlay);
    pauseLayout->setAlignment(Qt::AlignCenter);

    auto *pauseInner = new QWidget(this);
    pauseInner->setFixedSize(280, 240);
    pauseInner->setAttribute(Qt::WA_StyledBackground);
    pauseInner->setStyleSheet("background: transparent;");
    auto *pauseInnerLayout = new QVBoxLayout(pauseInner);
    pauseInnerLayout->setSpacing(12);
    pauseInnerLayout->setContentsMargins(20, 20, 20, 20);
    pauseInnerLayout->setAlignment(Qt::AlignCenter);

    auto *pauseTitle = new QLabel("暂停", this);
    pauseTitle->setStyleSheet("color: #FFFFFF; font-size: 20px; background: transparent;");
    pauseTitle->setAlignment(Qt::AlignCenter);

    auto *btnResume = new QPushButton("继续游戏", this);
    auto *btnRestart = new ConfirmButton("重新开始", this);
    auto *btnQuit = new ConfirmButton("退出游戏", this);

    for (auto *btn : {btnResume, (QPushButton*)btnRestart, (QPushButton*)btnQuit}) {
        btn->setFixedHeight(40);
        btn->setStyleSheet(
            "QPushButton { color: #FFFFFF; background: transparent; border: none; }"
            "QPushButton:hover { color: #3A86FF; }"
        );
    }

    pauseInnerLayout->addWidget(pauseTitle);
    pauseInnerLayout->addSpacing(12);
    pauseInnerLayout->addWidget(btnResume);
    pauseInnerLayout->addWidget(btnRestart);
    pauseInnerLayout->addWidget(btnQuit);

    pauseLayout->addWidget(pauseInner, 0, Qt::AlignCenter);
    m_pauseOverlay->hide();

    // === Timers ===
    m_gameTimer = new QTimer(this);
    m_gameTimer->setInterval(100);
    connect(m_gameTimer, &QTimer::timeout, this, &GameScreen::onTimerTick);

    m_demoStartTimer = new QTimer(this);
    m_demoStartTimer->setSingleShot(true);
    connect(m_demoStartTimer, &QTimer::timeout, this, [this]() {
        // Auto-start demo after 1s, disable player interaction
        m_tower->setEnabled(false);
        m_tower->setAttribute(Qt::WA_TransparentForMouseEvents, true);
        m_btnDemo->click();
    });

    m_demoTimer = new QTimer(this);
    connect(m_demoTimer, &QTimer::timeout, this, &GameScreen::onDemoStep);

    // === Connections ===
    connect(m_btnExit, &QPushButton::clicked, this, &GameScreen::showPauseOverlay);
    connect(m_tower, &TowerWidget::pegClicked, this, &GameScreen::onPegClicked);
    connect(m_tower, &TowerWidget::pegHovered, this, [this](int peg) {
        if (m_needsConfirm && peg >= 0 && peg != m_tower->selectedPeg()) {
            // Show arrow preview on hover during selection
            int sel = m_tower->selectedPeg();
            if (m_engine->canMove(sel, peg))
                m_tower->showArrow(sel, peg, true);
            else
                m_tower->showArrow(sel, peg, false);
        } else {
            // Hovering same peg or outside → hide arrow
            m_tower->hideArrow();
        }
    });
    connect(m_engine.get(), &HanoiEngine::stateChanged, this, &GameScreen::onStateChanged);
    connect(m_engine.get(), &HanoiEngine::moveExecuted, this, [this](int, int) { updateHUD(); });

    // Mode select
    connect(m_btnFree, &QPushButton::clicked, this, [this]() {
        m_btnFree->setChecked(true); m_btnChallenge->setChecked(false); m_btnDemoMode->setChecked(false);
        m_spinDisks->setEnabled(true); m_btnRandom->setEnabled(true); m_btnStart->setEnabled(true);
    });
    connect(m_btnChallenge, &QPushButton::clicked, this, [this]() {
        m_btnFree->setChecked(false); m_btnChallenge->setChecked(true); m_btnDemoMode->setChecked(false);
        m_spinDisks->setEnabled(false); m_btnRandom->setEnabled(false); m_btnStart->setEnabled(true);
    });
    connect(m_btnDemoMode, &QPushButton::clicked, this, [this]() {
        m_btnFree->setChecked(false); m_btnChallenge->setChecked(false); m_btnDemoMode->setChecked(true);
        m_spinDisks->setEnabled(true); m_btnRandom->setEnabled(true); m_btnStart->setEnabled(true);
    });
    connect(m_btnRandom, &QPushButton::clicked, this, [this]() {
        m_spinDisks->setValue(QRandomGenerator::global()->bounded(3, 8));
    });
    connect(m_btnStart, &QPushButton::clicked, this, &GameScreen::onStartGame);
    connect(m_btnReset, &QPushButton::clicked, this, [this]() {
        if (m_demoRunning) m_demoRunning = false;
        m_gameTimer->stop(); m_demoTimer->stop(); showModeSelect();
    });
    connect(m_btnDemo, &QPushButton::clicked, this, [this]() {
        if (m_engine->state() == HanoiEngine::State::Playing && !m_demoRunning) {
            m_solver->solve(m_engine->diskCount(), 0, 2, 1);
            m_demoRunning = true; m_btnDemo->setText("停止演示");
            int speed = qMax(100, 600 / static_cast<int>(AnimationManager::instance().speedMultiplier()));
            m_demoTimer->start(speed);
        } else if (m_demoRunning) {
            m_demoRunning = false; m_demoTimer->stop(); m_btnDemo->setText("自动演示");
        }
    });
    connect(btnResume, &QPushButton::clicked, this, [this]() {
        m_pauseOverlay->hide(); m_tower->setFocus();
    });
    connect(btnRestart, &ConfirmButton::confirmed, this, [this]() {
        m_pauseOverlay->hide(); m_btnReset->click();
    });
    connect(btnQuit, &ConfirmButton::confirmed, this, [this]() {
        m_pauseOverlay->hide(); m_gameTimer->stop(); m_demoTimer->stop(); emit backToStart();
    });

    showModeSelect();
}

void GameScreen::startGame(HanoiEngine::Mode mode) { m_engine->setMode(mode); showModeSelect(); }
void GameScreen::reset() { m_elapsedMs = 0; m_gameTimer->stop(); m_demoStartTimer->stop(); m_demoTimer->stop(); m_demoRunning = false; m_btnDemo->setText("自动演示"); m_tower->clearSelection(); m_tower->setEnabled(true); m_tower->setAttribute(Qt::WA_TransparentForMouseEvents, false); m_needsConfirm = false; m_moveReady = false; }
void GameScreen::onPegClicked(int peg)
{
    if (m_engine->state() != HanoiEngine::State::Playing || m_pauseOverlay->isVisible() || m_demoRunning)
        return;

    if (m_needsConfirm) {
        // Mouse click after hover preview → execute move directly
        if (peg == m_tower->selectedPeg()) {
            // Same peg → cancel
            m_needsConfirm = false;
            m_tower->clearSelection();
            m_tower->hideArrow();
            m_lblStatus->setStyleSheet("color: #8D99AE;");
            m_lblStatus->setText("已取消");
        } else if (m_engine->tryMove(m_tower->selectedPeg(), peg)) {
            m_tower->animateMove(m_tower->selectedPeg(), peg, nullptr);
            m_tower->setPegState(0, m_engine->peg(0));
            m_tower->setPegState(1, m_engine->peg(1));
            m_tower->setPegState(2, m_engine->peg(2));
            m_needsConfirm = false;
            m_tower->hideArrow();
            m_tower->clearSelection();
        } else {
            m_tower->showArrow(m_tower->selectedPeg(), peg, false);
            m_lblStatus->setStyleSheet("color: #D90429;");
            m_lblStatus->setText("❌ 不能放在更小的盘片上");
        }
    } else if (!m_engine->peg(peg).empty()) {
        m_tower->setSelectedPeg(peg);
        m_needsConfirm = true;
        m_lblStatus->setStyleSheet("color: #FFB703;");
        m_lblStatus->setText("鼠标悬浮到目标柱预览，点击移动");
    }
}

void GameScreen::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Space) {
        if (m_engine->state() == HanoiEngine::State::Playing && !m_pauseOverlay->isVisible() && !m_demoRunning) {
            int target = m_tower->targetPeg();
            if (target < 0) target = 0;

            if (m_needsConfirm && m_tower->selectedPeg() >= 0) {
                // Same peg → cancel
                if (target == m_tower->selectedPeg()) {
                    m_needsConfirm = false;
                    m_moveReady = false;
                    m_tower->clearSelection();
                } else {
                    // Keyboard: move in one action (no second confirm)
                    if (m_engine->tryMove(m_tower->selectedPeg(), target)) {
                        m_tower->animateMove(m_tower->selectedPeg(), target, nullptr);
                        m_tower->setPegState(0, m_engine->peg(0));
                        m_tower->setPegState(1, m_engine->peg(1));
                        m_tower->setPegState(2, m_engine->peg(2));
                        m_needsConfirm = false;
                        m_moveReady = false;
                        m_tower->clearSelection();
                    } else {
                        m_tower->showArrow(m_tower->selectedPeg(), target, false);
                        m_lblStatus->setStyleSheet("color: #D90429;");
                        m_lblStatus->setText("❌ 不能放在更小的盘片上");
                    }
                }
            } else if (!m_needsConfirm && !m_engine->peg(target).empty()) {
                handleMove(target, -1);
            }
        }
        event->accept();
        return;
    }
    QWidget::keyPressEvent(event);
}

void GameScreen::onStateChanged(HanoiEngine::State state)
{
    if (state == HanoiEngine::State::Won) {
        m_gameTimer->stop(); m_demoTimer->stop(); m_demoRunning = false;
        m_lblStatus->setStyleSheet("color: #06D6A0;");
        m_lblStatus->setText("🎉 恭喜通关！");

        // 演示模式不计入排行榜
        if (m_engine->mode() == HanoiEngine::Mode::Demo)
            return;

        int score = ScoreCalculator::calculate(m_engine->diskCount(), m_engine->moves(), m_engine->elapsedMs(),
            m_engine->mode() == HanoiEngine::Mode::Challenge ? "challenge" : "free");
        QString modeStr = (m_engine->mode() == HanoiEngine::Mode::Challenge) ? "challenge" : "free";
        emit gameCompleted(score, m_engine->diskCount(), m_engine->moves(), m_engine->elapsedMs(), modeStr);
    } else if (state == HanoiEngine::State::Lost) {
        m_gameTimer->stop();
        m_lblStatus->setStyleSheet("color: #D90429;");
        m_lblStatus->setText("⏰ 挑战失败！");
    }
}

void GameScreen::onTimerTick() { m_elapsedMs += 100; m_engine->tickElapsed(100); updateHUD(); }
void GameScreen::onModeSelected() { m_tower->setFocus(); }

void GameScreen::onStartGame()
{
    int disks = m_spinDisks->value();
    HanoiEngine::Mode mode;
    if (m_btnChallenge->isChecked()) mode = HanoiEngine::Mode::Challenge;
    else if (m_btnDemoMode->isChecked()) mode = HanoiEngine::Mode::Demo;
    else mode = HanoiEngine::Mode::Free;
    m_engine->setMode(mode);
    m_engine->reset(disks);
    if (mode == HanoiEngine::Mode::Challenge)
        m_engine->setTimeLimit(ScoreCalculator::timeLimitSeconds(disks));
    else
        m_engine->setTimeLimit(0);
    hideModeSelect(); startPlaying();
}

void GameScreen::showModeSelect()
{
    reset(); m_engine->reset(m_engine->diskCount()); m_tower->setDiskCount(m_engine->diskCount());
    m_modePanel->setGeometry(rect()); m_modePanel->show(); m_modePanel->raise(); m_pauseOverlay->hide();
}

void GameScreen::hideModeSelect() { m_modePanel->hide(); }

void GameScreen::startPlaying()
{
    m_engine->start(); m_tower->setDiskCount(m_engine->diskCount());
    m_tower->setPegState(0, m_engine->peg(0)); m_tower->setPegState(1, m_engine->peg(1)); m_tower->setPegState(2, m_engine->peg(2));
    m_elapsedMs = 0; m_gameTimer->start();
    QString modeText;
    switch (m_engine->mode()) {
    case HanoiEngine::Mode::Free: modeText = "自由模式"; break;
    case HanoiEngine::Mode::Challenge: modeText = "挑战模式"; break;
    case HanoiEngine::Mode::Demo: modeText = "演示模式"; break;
    }
    m_lblMode->setText(modeText);

    if (m_engine->mode() == HanoiEngine::Mode::Demo) {
        m_lblStatus->setStyleSheet("color: #FFB703;");
        m_lblStatus->setText("演示即将开始...");
        m_tower->setEnabled(false);
        m_tower->setAttribute(Qt::WA_TransparentForMouseEvents, true);
        m_demoStartTimer->start(1000);
    } else {
        m_tower->setEnabled(true);
        m_tower->setAttribute(Qt::WA_TransparentForMouseEvents, false);
        m_lblStatus->setStyleSheet("color: #8D99AE;");
        m_lblStatus->setText("点击柱子选择盘片");
        m_tower->setFocus();
    }

    m_needsConfirm = false; m_moveReady = false; updateHUD();
}

void GameScreen::handleMove(int from, int to)
{
    const int target = (to >= 0) ? to : from;
    const int selectedPeg = m_tower->selectedPeg();

    if (m_needsConfirm) {
        // Click same peg → cancel selection
        if (target == selectedPeg) {
            m_needsConfirm = false;
            m_moveReady = false;
            m_tower->clearSelection();
            m_lblStatus->setStyleSheet("color: #8D99AE;");
            m_lblStatus->setText("已取消");
            return;
        }

        // First click on target → show arrow preview
        if (!m_moveReady) {
            if (m_engine->canMove(selectedPeg, target)) {
                m_tower->showArrow(selectedPeg, target, true);
                m_moveReady = true;
                m_lblStatus->setStyleSheet("color: #FFB703;");
                m_lblStatus->setText("再次点击确认移动");
            } else {
                m_tower->showArrow(selectedPeg, target, false);
                m_lblStatus->setStyleSheet("color: #D90429;");
                m_lblStatus->setText("❌ 不能放在更小的盘片上");
            }
            return;
        }

        // Second click → execute move
        if (m_engine->tryMove(selectedPeg, target)) {
            m_tower->animateMove(selectedPeg, target, nullptr);
            m_tower->setPegState(0, m_engine->peg(0));
            m_tower->setPegState(1, m_engine->peg(1));
            m_tower->setPegState(2, m_engine->peg(2));
            m_needsConfirm = false;
            m_moveReady = false;
            m_tower->clearSelection();
        } else {
            m_tower->showArrow(selectedPeg, target, false);
            m_lblStatus->setStyleSheet("color: #D90429;");
            m_lblStatus->setText("❌ 不能放在更小的盘片上");
        }
    } else if (!m_engine->peg(from).empty()) {
        m_tower->setSelectedPeg(from);
        m_needsConfirm = true;
        m_moveReady = false;
        m_lblStatus->setStyleSheet("color: #FFB703;");
        m_lblStatus->setText("选择目标柱子");
    }
}

void GameScreen::updateHUD()
{
    m_lblMoves->setText(QString("步数: %1").arg(m_engine->moves()));
    int secs = m_elapsedMs / 1000; int mins = secs / 60; secs %= 60;
    m_lblTimer->setText(QString("时间: %1:%2").arg(mins, 2, 10, QChar('0')).arg(secs, 2, 10, QChar('0')));
    m_tower->setPegState(0, m_engine->peg(0)); m_tower->setPegState(1, m_engine->peg(1)); m_tower->setPegState(2, m_engine->peg(2));
}

void GameScreen::showPauseOverlay() { m_pauseOverlay->setGeometry(rect()); m_pauseOverlay->show(); m_pauseOverlay->raise(); }

void GameScreen::onDemoStep()
{
    if (!m_solver->hasNext()) {
        m_demoRunning = false; m_demoTimer->stop(); m_btnDemo->setText("自动演示");
        m_tower->setEnabled(true);
        m_tower->setAttribute(Qt::WA_TransparentForMouseEvents, false);
        m_lblStatus->setStyleSheet("color: #06D6A0;");
        m_lblStatus->setText("演示完成"); return;
    }
    auto move = m_solver->next();
    m_engine->move(move.first, move.second);
    m_tower->setPegState(0, m_engine->peg(0)); m_tower->setPegState(1, m_engine->peg(1)); m_tower->setPegState(2, m_engine->peg(2));
    updateHUD();
}
