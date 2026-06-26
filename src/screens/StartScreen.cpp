#include "StartScreen.h"
#include "widgets/AnimationManager.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFont>
#include <QFontDatabase>
#include <QPixmap>

StartScreen::StartScreen(QWidget *parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_StyledBackground);
    setStyleSheet("background: transparent;");

    auto *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(60, 40, 60, 40);

    // Left: Logo PNG
    m_logo = new QLabel(this);
    QPixmap logoPixmap(":/logo.png");
    QPixmap scaled = logoPixmap.scaled(280, 360, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    m_logo->setPixmap(scaled);
    m_logo->setAlignment(Qt::AlignCenter);
    m_logo->setMinimumWidth(300);

    // Right: Buttons
    auto *rightLayout = new QVBoxLayout();
    rightLayout->setSpacing(16);
    rightLayout->setAlignment(Qt::AlignCenter);

    m_btnStart = new AnimatedButton("开始游戏", this);
    m_btnStart->setStyleSheet(
        "AnimatedButton {"
        "  background-color: #3A86FF; color: #FFFFFF;"
        "  border: 2px solid #FFFFFF;"
        "  border-top-color: #FFFFFF; border-left-color: #FFFFFF;"
        "  border-bottom-color: #000000; border-right-color: #000000;"
        "  padding: 10px 24px; min-height: 44px;"
        "}"
        "AnimatedButton:hover { background-color: #2A6FD9;"
        "  border-top-color: #3A86FF; border-left-color: #3A86FF; }"
        "AnimatedButton:pressed { background-color: #1A4FA0;"
        "  border-top-color: #000000; border-left-color: #000000;"
        "  border-bottom-color: #FFFFFF; border-right-color: #FFFFFF; }"
    );

    m_btnLeaderboard = new AnimatedButton("排行榜", this);
    m_btnLeaderboard->setStyleSheet(
        "AnimatedButton {"
        "  background-color: #24242C; color: #FFFFFF;"
        "  border: 2px solid #FFFFFF;"
        "  border-top-color: #FFFFFF; border-left-color: #FFFFFF;"
        "  border-bottom-color: #000000; border-right-color: #000000;"
        "  padding: 10px 24px; min-height: 44px;"
        "}"
        "AnimatedButton:hover { background-color: #3A86FF; }"
        "AnimatedButton:pressed { background-color: #1A4FA0;"
        "  border-top-color: #000000; border-left-color: #000000;"
        "  border-bottom-color: #FFFFFF; border-right-color: #FFFFFF; }"
    );

    m_btnSettings = new AnimatedButton("设置", this);
    m_btnSettings->setStyleSheet(m_btnLeaderboard->styleSheet());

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

void StartScreen::animateIn() {}
void StartScreen::animateOut() {}
