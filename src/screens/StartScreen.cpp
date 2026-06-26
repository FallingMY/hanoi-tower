#include "StartScreen.h"
#include "widgets/AnimationManager.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFont>
#include <QFontDatabase>

StartScreen::StartScreen(QWidget *parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_StyledBackground);
    setStyleSheet("background: rgba(0,0,0,0.5);");

    auto *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(40, 40, 40, 40);

    // Left: Logo
    m_logo = new QLabel(this);
    QFont logoFont("Ark Pixel 12px Prop zh_cn");
    logoFont.setPixelSize(36);
    logoFont.setStyleStrategy(QFont::NoAntialias);
    m_logo->setFont(logoFont);
    m_logo->setText("🏯 汉诺塔\n Tower of Hanoi");
    m_logo->setStyleSheet("color: #e94560; padding: 20px; background: transparent;");
    m_logo->setAlignment(Qt::AlignCenter);
    m_logo->setMinimumWidth(300);

    // Right: Buttons
    auto *rightLayout = new QVBoxLayout();
    rightLayout->setSpacing(16);
    rightLayout->setAlignment(Qt::AlignCenter);

    m_btnStart = new AnimatedButton("开始游戏", this);
    m_btnLeaderboard = new AnimatedButton("排行榜", this);
    m_btnSettings = new AnimatedButton("设置", this);

    rightLayout->addStretch();
    rightLayout->addWidget(m_btnStart);
    rightLayout->addWidget(m_btnLeaderboard);
    rightLayout->addWidget(m_btnSettings);
    rightLayout->addStretch();

    mainLayout->addWidget(m_logo);
    mainLayout->addStretch();
    mainLayout->addLayout(rightLayout);

    connect(m_btnStart, &QPushButton::clicked, this, &StartScreen::startGameClicked);
    connect(m_btnLeaderboard, &QPushButton::clicked, this, &StartScreen::leaderboardClicked);
    connect(m_btnSettings, &QPushButton::clicked, this, &StartScreen::settingsClicked);
}

void StartScreen::animateIn()
{
    // Buttons are already visible
}

void StartScreen::animateOut()
{
    // No exit animation for now
}
