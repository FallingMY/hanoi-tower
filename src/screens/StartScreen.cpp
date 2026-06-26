#include "StartScreen.h"
#include "widgets/AnimationManager.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFont>
#include <QFontDatabase>

// Custom title label with pixel-art 3D effect via stylesheet
static const char *kLogoSstyle = R"(
    color: #FFB703;
    padding: 20px;
    background: transparent;
    font-size: 36px;
)";

StartScreen::StartScreen(QWidget *parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_StyledBackground);
    setStyleSheet("background: transparent;");

    auto *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(60, 40, 60, 40);

    // Left: Logo — Golden accent per color guide
    m_logo = new QLabel(this);
    QFont logoFont("Ark Pixel 12px Prop zh_cn");
    logoFont.setPixelSize(36);
    logoFont.setStyleStrategy(QFont::NoAntialias);
    m_logo->setFont(logoFont);
    m_logo->setText("🏯 汉诺塔\n Tower of Hanoi");
    m_logo->setStyleSheet(kLogoSstyle);
    m_logo->setAlignment(Qt::AlignCenter);
    m_logo->setMinimumWidth(300);

    // Right: Buttons
    auto *rightLayout = new QVBoxLayout();
    rightLayout->setSpacing(16);
    rightLayout->setAlignment(Qt::AlignCenter);

    // Primary button: start game
    m_btnStart = new AnimatedButton("开始游戏", this);
    m_btnStart->setStyleSheet(
        "AnimatedButton {"
        "  background-color: #3A86FF;"
        "  color: #FFFFFF;"
        "  border: 2px solid #FFFFFF;"
        "  border-top-color: #FFFFFF; border-left-color: #FFFFFF;"
        "  border-bottom-color: #000000; border-right-color: #000000;"
        "  padding: 10px 24px; min-height: 44px;"
        "}"
        "AnimatedButton:hover {"
        "  background-color: #2A6FD9;"
        "  border-top-color: #3A86FF; border-left-color: #3A86FF;"
        "}"
        "AnimatedButton:pressed {"
        "  background-color: #1A4FA0;"
        "  border-top-color: #000000; border-left-color: #000000;"
        "  border-bottom-color: #FFFFFF; border-right-color: #FFFFFF;"
        "}"
    );

    m_btnLeaderboard = new AnimatedButton("排行榜", this);
    m_btnLeaderboard->setStyleSheet(
        "AnimatedButton {"
        "  background-color: #24242C;"
        "  color: #FFFFFF;"
        "  border: 2px solid #FFFFFF;"
        "  border-top-color: #FFFFFF; border-left-color: #FFFFFF;"
        "  border-bottom-color: #000000; border-right-color: #000000;"
        "  padding: 10px 24px; min-height: 44px;"
        "}"
        "AnimatedButton:hover {"
        "  background-color: #3A86FF;"
        "}"
        "AnimatedButton:pressed {"
        "  background-color: #1A4FA0;"
        "  border-top-color: #000000; border-left-color: #000000;"
        "  border-bottom-color: #FFFFFF; border-right-color: #FFFFFF;"
        "}"
    );

    m_btnSettings = new AnimatedButton("设置", this);
    m_btnSettings->setStyleSheet(m_btnLeaderboard->styleSheet()); // same style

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
