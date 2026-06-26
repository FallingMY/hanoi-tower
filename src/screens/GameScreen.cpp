#include "GameScreen.h"
#include "game/ScoreCalculator.h"
#include "widgets/ConfirmButton.h"
#include "widgets/AnimationManager.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFont>
#include <QFontDatabase>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <QRandomGenerator>
#include <QMessageBox>
#include <QApplication>

GameScreen::GameScreen(QWidget *parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_StyledBackground);
    setStyleSheet("background: rgba(0,0,0,0.5);");
    m_engine = std::make_unique<HanoiEngine>(this);
    m_solver = std::make_unique<AutoSolver>(this);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // === Top bar ===
    auto *topBar = new QWidget(this);
    auto *topLayout = new QHBoxLayout(topBar);
    topLayout->setContentsMargins(10, 5, 10, 5);

    m_btnExit = new QPushButton("← 退出", this);
    m_btnExit->setStyleSheet(
        "QPushButton { color: #ffffff; background: transparent; border: 1px solid #e94560; padding: 4px 12px; }"
        "QPushButton:hover { background: #e94560; }"
    );
    QFont btnFont("Ark Pixel 12px Prop zh_cn");
    btnFont.setPixelSize(12);
    btnFont.setStyleStrategy(QFont::NoAntialias);
    m_btnExit->setFont(btnFont);

    m_lblMoves = new QLabel("步数: 0", this);
    m_lblTimer = new QLabel("时间: 00:00", this);
    m_lblMode = new QLabel("", this);

    for (auto *lbl : {m_lblMoves, m_lblTimer, m_lblMode}) {
        lbl->setFont(btnFont);
        lbl->setStyleSheet("color: #ffffff; padding: 4px;");
    }

    topLayout->addWidget(m_btnExit);
    topLayout->addStretch();
    topLayout->addWidget(m_lblMode);
    topLayout->addWidget(m_lblMoves);
    topLayout->addWidget(m_lblTimer);
    topBar->setFixedHeight(35);
    topBar->setStyleSheet("background: rgba(0,0,0,0.4);");

    // === Tower widget (game area) ===
    m_tower = new TowerWidget(this);

    // === Bottom bar ===
    auto *bottomBar = new QWidget(this);
    auto *bottomLayout = new QHBoxLayout(bottomBar);
    bottomLayout->setContentsMargins(10, 5, 10, 5);

    m_lblStatus = new QLabel("点击柱子选择盘片", this);
    m_lblStatus->setFont(btnFont);
    m_lblStatus->setStyleSheet("color: #a0a0b0;");

    m_btnReset = new QPushButton("重置", this);
    m_btnDemo = new QPushButton("自动演示", this);

    for (auto *btn : {m_btnReset, m_btnDemo}) {
        btn->setFont(btnFont);
        btn->setStyleSheet(
            "QPushButton { color: #ffffff; background: #0f3460; border: 1px solid #16c79a; padding: 4px 12px; }"
            "QPushButton:hover { background: #16213e; }"
        );
    }

    bottomLayout->addWidget(m_lblStatus);
    bottomLayout->addStretch();
    bottomLayout->addWidget(m_btnReset);
    bottomLayout->addWidget(m_btnDemo);
    bottomBar->setFixedHeight(35);
    bottomBar->setStyleSheet("background: rgba(0,0,0,0.4);");

    mainLayout->addWidget(topBar);
    mainLayout->addWidget(m_tower, 1);
    mainLayout->addWidget(bottomBar);

    // === Mode Select Panel (overlay) ===
    m_modePanel = new QWidget(this);
    m_modePanel->setStyleSheet("background: rgba(0,0,0,0.85);");
    auto *modeLayout = new QVBoxLayout(m_modePanel);
    modeLayout->setAlignment(Qt::AlignCenter);

    auto *panelInner = new QWidget(this);
    panelInner->setFixedSize(340, 420);
    panelInner->setStyleSheet("background: #1a1a2e; border: 2px solid #e94560;");
    auto *innerLayout = new QVBoxLayout(panelInner);
    innerLayout->setSpacing(12);
    innerLayout->setContentsMargins(20, 20, 20, 20);

    auto *titleLabel = new QLabel("选择模式", this);
    QFont titleFont("Ark Pixel 12px Prop zh_cn");
    titleFont.setPixelSize(18);
    titleLabel->setFont(titleFont);
    titleLabel->setStyleSheet("color: #e94560;");
    titleLabel->setAlignment(Qt::AlignCenter);

    m_btnFree = new QPushButton("自由模式", this);
    m_btnChallenge = new QPushButton("挑战模式", this);
    m_btnDemoMode = new QPushButton("演示模式", this);

    for (auto *btn : {m_btnFree, m_btnChallenge, m_btnDemoMode}) {
        btn->setFont(btnFont);
        btn->setCheckable(true);
        btn->setFixedHeight(40);
        btn->setStyleSheet(
            "QPushButton { color: #ffffff; background: #0f3460; border: 2px solid #0f3460; }"
            "QPushButton:checked { border-color: #16c79a; background: #16213e; }"
            "QPushButton:hover { background: #16213e; }"
        );
    }

    // Disk count controls
    auto *diskRow = new QHBoxLayout();
    auto *diskLabel = new QLabel("盘数:", this);
    diskLabel->setFont(btnFont);
    diskLabel->setStyleSheet("color: #ffffff;");

    m_spinDisks = new QSpinBox(this);
    m_spinDisks->setRange(3, 7);
    m_spinDisks->setValue(3);
    m_spinDisks->setFont(btnFont);
    m_spinDisks->setStyleSheet(
        "QSpinBox { color: #ffffff; background: #0f3460; border: 1px solid #e94560; padding: 4px; }"
        "QSpinBox::up-button, QSpinBox::down-button { background: #16213e; border: none; width: 16px; }"
    );

    m_btnRandom = new QPushButton("随机", this);
    m_btnRandom->setFont(btnFont);
    m_btnRandom->setStyleSheet(
        "QPushButton { color: #ffffff; background: #0f3460; border: 1px solid #e94560; padding: 4px 8px; }"
        "QPushButton:hover { background: #16213e; }"
    );

    diskRow->addWidget(diskLabel);
    diskRow->addWidget(m_spinDisks);
    diskRow->addWidget(m_btnRandom);
    diskRow->addStretch();

    m_btnStart = new QPushButton("开始游戏", this);
    m_btnStart->setFont(btnFont);
    m_btnStart->setFixedHeight(45);
    m_btnStart->setStyleSheet(
        "QPushButton { color: #ffffff; background: #0f3460; border: 2px solid #16c79a; }"
        "QPushButton:hover { background: #16213e; }"
        "QPushButton:disabled { color: #555555; border-color: #333333; }"
    );
    m_btnStart->setEnabled(false);

    innerLayout->addWidget(titleLabel);
    innerLayout->addSpacing(10);
    innerLayout->addWidget(m_btnFree);
    innerLayout->addWidget(m_btnChallenge);
    innerLayout->addWidget(m_btnDemoMode);
    innerLayout->addSpacing(10);
    innerLayout->addLayout(diskRow);
    innerLayout->addStretch();
    innerLayout->addWidget(m_btnStart);

    modeLayout->addWidget(panelInner, 0, Qt::AlignCenter);

    // === Pause Overlay ===
    m_pauseOverlay = new QWidget(this);
    m_pauseOverlay->setStyleSheet("background: rgba(0,0,0,0.7);");
    auto *pauseLayout = new QVBoxLayout(m_pauseOverlay);
    pauseLayout->setAlignment(Qt::AlignCenter);

    auto *pauseInner = new QWidget(this);
    pauseInner->setFixedSize(280, 260);
    pauseInner->setStyleSheet("background: #1a1a2e; border: 2px solid #e94560;");
    auto *pauseInnerLayout = new QVBoxLayout(pauseInner);
    pauseInnerLayout->setSpacing(16);
    pauseInnerLayout->setContentsMargins(20, 20, 20, 20);
    pauseInnerLayout->setAlignment(Qt::AlignCenter);

    auto *pauseTitle = new QLabel("暂停", this);
    pauseTitle->setFont(titleFont);
    pauseTitle->setStyleSheet("color: #e94560;");
    pauseTitle->setAlignment(Qt::AlignCenter);

    auto *btnResume = new QPushButton("继续游戏", this);
    auto *btnRestart = new ConfirmButton("重新开始", this);
    auto *btnQuit = new ConfirmButton("退出游戏", this);

    for (auto *btn : {btnResume, (QPushButton*)btnRestart, (QPushButton*)btnQuit}) {
        btn->setFont(btnFont);
        btn->setFixedHeight(40);
    }
    btnResume->setStyleSheet(
        "QPushButton { color: #ffffff; background: #0f3460; border: 2px solid #16c79a; }"
        "QPushButton:hover { background: #16213e; }"
    );

    pauseInnerLayout->addWidget(pauseTitle);
    pauseInnerLayout->addWidget(btnResume);
    pauseInnerLayout->addWidget(btnRestart);
    pauseInnerLayout->addWidget(btnQuit);

    pauseLayout->addWidget(pauseInner, 0, Qt::AlignCenter);
    m_pauseOverlay->hide();

    // === Timers ===
    m_gameTimer = new QTimer(this);
    m_gameTimer->setInterval(100); // 100ms tick
    connect(m_gameTimer, &QTimer::timeout, this, &GameScreen::onTimerTick);

    m_demoTimer = new QTimer(this);
    connect(m_demoTimer, &QTimer::timeout, this, &GameScreen::onDemoStep);

    // === Connections ===
    connect(m_btnExit, &QPushButton::clicked, this, &GameScreen::showPauseOverlay);

    connect(m_tower, &TowerWidget::pegClicked, this, &GameScreen::onPegClicked);
    connect(m_engine.get(), &HanoiEngine::stateChanged, this, &GameScreen::onStateChanged);
    connect(m_engine.get(), &HanoiEngine::moveExecuted, this, [this](int, int) {
        updateHUD();
    });

    // Mode select
    connect(m_btnFree, &QPushButton::clicked, this, [this]() {
        m_btnFree->setChecked(true);
        m_btnChallenge->setChecked(false);
        m_btnDemoMode->setChecked(false);
        m_spinDisks->setEnabled(true);
        m_btnRandom->setEnabled(true);
        m_btnStart->setEnabled(true);
    });
    connect(m_btnChallenge, &QPushButton::clicked, this, [this]() {
        m_btnFree->setChecked(false);
        m_btnChallenge->setChecked(true);
        m_btnDemoMode->setChecked(false);
        m_spinDisks->setEnabled(false);
        m_btnRandom->setEnabled(false);
        m_btnStart->setEnabled(true);
    });
    connect(m_btnDemoMode, &QPushButton::clicked, this, [this]() {
        m_btnFree->setChecked(false);
        m_btnChallenge->setChecked(false);
        m_btnDemoMode->setChecked(true);
        m_spinDisks->setEnabled(true);
        m_btnRandom->setEnabled(true);
        m_btnStart->setEnabled(true);
    });

    connect(m_btnRandom, &QPushButton::clicked, this, [this]() {
        int r = QRandomGenerator::global()->bounded(3, 8);
        m_spinDisks->setValue(r);
    });

    connect(m_btnStart, &QPushButton::clicked, this, &GameScreen::onStartGame);

    // Reset
    connect(m_btnReset, &QPushButton::clicked, this, [this]() {
        if (m_demoRunning)
            m_demoRunning = false;
        m_gameTimer->stop();
        m_demoTimer->stop();
        showModeSelect();
    });

    // Demo button
    connect(m_btnDemo, &QPushButton::clicked, this, [this]() {
        if (m_engine->state() == HanoiEngine::State::Playing && !m_demoRunning) {
            // Start auto-solve from current state
            m_solver->solve(m_engine->diskCount(), 0, 2, 1);
            m_demoRunning = true;
            m_btnDemo->setText("停止演示");
            int speed = qMax(100, 600 / static_cast<int>(AnimationManager::instance().speedMultiplier()));
            m_demoTimer->start(speed);
        } else if (m_demoRunning) {
            m_demoRunning = false;
            m_demoTimer->stop();
            m_btnDemo->setText("自动演示");
        }
    });

    // Pause overlay buttons
    connect(btnResume, &QPushButton::clicked, this, [this]() {
        m_pauseOverlay->hide();
        m_tower->setFocus();
    });
    connect(btnRestart, &ConfirmButton::confirmed, this, [this]() {
        m_pauseOverlay->hide();
        m_btnReset->click();
    });
    connect(btnQuit, &ConfirmButton::confirmed, this, [this]() {
        m_pauseOverlay->hide();
        m_gameTimer->stop();
        m_demoTimer->stop();
        emit backToStart();
    });

    // Connect Enter key to confirm buttons
    connect(m_tower, &TowerWidget::pegClicked, this, [this](int peg) {
        if (m_pauseOverlay->isVisible()) {
            m_pauseOverlay->hide();
            m_tower->setFocus();
        }
    });

    // Start with mode select
    showModeSelect();
}

void GameScreen::startGame(HanoiEngine::Mode mode)
{
    m_engine->setMode(mode);
    showModeSelect();
}

void GameScreen::reset()
{
    m_elapsedMs = 0;
    m_gameTimer->stop();
    m_demoTimer->stop();
    m_demoRunning = false;
    m_btnDemo->setText("自动演示");
    m_tower->clearSelection();
    m_needsConfirm = false;
}

void GameScreen::onPegClicked(int peg)
{
    if (m_engine->state() != HanoiEngine::State::Playing)
        return;

    if (m_pauseOverlay->isVisible())
        return;

    handleMove(peg, -1); // -1 means mouse click (no explicit target)
}

void GameScreen::onStateChanged(HanoiEngine::State state)
{
    if (state == HanoiEngine::State::Won) {
        m_gameTimer->stop();
        m_demoTimer->stop();
        m_demoRunning = false;
        m_lblStatus->setText("🎉 恭喜通关！");

        int score = ScoreCalculator::calculate(
            m_engine->diskCount(),
            m_engine->moves(),
            m_engine->elapsedMs(),
            m_engine->mode() == HanoiEngine::Mode::Challenge ? "challenge" : "free"
        );

        QString modeStr = (m_engine->mode() == HanoiEngine::Mode::Challenge) ? "challenge" : "free";
        emit gameCompleted(
            score,
            m_engine->diskCount(),
            m_engine->moves(),
            m_engine->elapsedMs(),
            modeStr
        );

    } else if (state == HanoiEngine::State::Lost) {
        m_gameTimer->stop();
        m_lblStatus->setText("⏰ 挑战失败！");
    }
}

void GameScreen::onTimerTick()
{
    m_elapsedMs += 100;
    m_engine->tickElapsed(100);
    updateHUD();
}

void GameScreen::onModeSelected()
{
    m_tower->setFocus();
}

void GameScreen::onStartGame()
{
    int disks = m_spinDisks->value();
    HanoiEngine::Mode mode;

    if (m_btnChallenge->isChecked()) {
        mode = HanoiEngine::Mode::Challenge;
        // Challenge mode: random n based on best record
        // This is set externally; for now use spin value
    } else if (m_btnDemoMode->isChecked()) {
        mode = HanoiEngine::Mode::Demo;
    } else {
        mode = HanoiEngine::Mode::Free;
    }

    m_engine->setMode(mode);
    m_engine->reset(disks);

    if (mode == HanoiEngine::Mode::Challenge) {
        int limit = ScoreCalculator::timeLimitSeconds(disks);
        m_engine->setTimeLimit(limit);
    } else {
        m_engine->setTimeLimit(0);
    }

    hideModeSelect();
    startPlaying();
}

void GameScreen::showModeSelect()
{
    reset();
    m_engine->reset(m_engine->diskCount());
    m_tower->setDiskCount(m_engine->diskCount());

    // Sync tower state
    for (int i = 0; i < 3; ++i) {
        // TowerWidget reads from its own state — we pass engine state
    }

    m_modePanel->setGeometry(rect());
    m_modePanel->show();
    m_modePanel->raise();
    m_pauseOverlay->hide();
}

void GameScreen::hideModeSelect()
{
    m_modePanel->hide();
}

void GameScreen::startPlaying()
{
    m_engine->start();
    m_tower->setDiskCount(m_engine->diskCount());

    // Sync tower display
    m_tower->setPegState(0, m_engine->peg(0));
    m_tower->setPegState(1, m_engine->peg(1));
    m_tower->setPegState(2, m_engine->peg(2));

    m_elapsedMs = 0;
    m_gameTimer->start();

    QString modeText;
    switch (m_engine->mode()) {
    case HanoiEngine::Mode::Free:   modeText = "自由模式"; break;
    case HanoiEngine::Mode::Challenge: modeText = "挑战模式"; break;
    case HanoiEngine::Mode::Demo:   modeText = "演示模式"; break;
    }
    m_lblMode->setText(modeText);
    m_lblStatus->setText("点击柱子选择盘片");
    m_tower->setFocus();
    m_needsConfirm = false;
    updateHUD();
}

void GameScreen::handleMove(int from, int to)
{
    Q_UNUSED(to)
    // From mouse click
    if (m_needsConfirm) {
        // Trying to place selected disk on target peg
        if (m_engine->tryMove(m_tower->selectedPeg(), from)) {
            // Success
            m_tower->animateMove(m_tower->selectedPeg(), from, nullptr);
            m_tower->setPegState(0, m_engine->peg(0));
            m_tower->setPegState(1, m_engine->peg(1));
            m_tower->setPegState(2, m_engine->peg(2));
            m_needsConfirm = false;
            m_tower->clearSelection();
        } else {
            // Invalid move — change target
            m_tower->showArrow(m_tower->selectedPeg(), from, false);
            m_lblStatus->setText("❌ 不能放在更小的盘片上");
        }
    } else if (!m_engine->peg(from).empty()) {
        // Select this peg
        m_tower->setSelectedPeg(from);
        m_needsConfirm = true;
        m_lblStatus->setText("选择目标柱子");
    }
}

void GameScreen::updateHUD()
{
    m_lblMoves->setText(QString("步数: %1").arg(m_engine->moves()));

    int secs = m_elapsedMs / 1000;
    int mins = secs / 60;
    secs %= 60;
    m_lblTimer->setText(QString("时间: %1:%2")
                        .arg(mins, 2, 10, QChar('0'))
                        .arg(secs, 2, 10, QChar('0')));

    // Sync tower display
    m_tower->setPegState(0, m_engine->peg(0));
    m_tower->setPegState(1, m_engine->peg(1));
    m_tower->setPegState(2, m_engine->peg(2));
}

void GameScreen::showPauseOverlay()
{
    m_pauseOverlay->setGeometry(rect());
    m_pauseOverlay->show();
    m_pauseOverlay->raise();
}

void GameScreen::onDemoStep()
{
    if (!m_solver->hasNext()) {
        m_demoRunning = false;
        m_demoTimer->stop();
        m_btnDemo->setText("自动演示");
        m_lblStatus->setText("演示完成");
        return;
    }

    auto move = m_solver->next();
    m_engine->move(move.first, move.second);
    m_tower->setPegState(0, m_engine->peg(0));
    m_tower->setPegState(1, m_engine->peg(1));
    m_tower->setPegState(2, m_engine->peg(2));
    updateHUD();
}
