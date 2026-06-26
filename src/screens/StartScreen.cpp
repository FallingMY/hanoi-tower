#include "StartScreen.h"
#include "widgets/AnimationManager.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFont>
#include <QFontDatabase>
#include <QPixmap>
#include <QGraphicsDropShadowEffect>
#include <QEnterEvent>
#include <QEvent>

// Text-button style: no border/background, just text + drop shadow
static const char *kTextBtnStyle = R"(
    QPushButton {
        color: #FFFFFF;
        background: transparent;
        border: none;
        font-size: 16px;
        padding: 8px 16px;
        min-width: 160px;
    }
    QPushButton:hover {
        color: #3A86FF;
    }
)";

void StartScreen::setupTextButton(QPushButton *btn, const QString &text)
{
    btn->setText(text);
    btn->setStyleSheet(kTextBtnStyle);

    // Blue dark shadow beneath text
    auto *shadow = new QGraphicsDropShadowEffect(btn);
    shadow->setBlurRadius(6);
    shadow->setOffset(2, 3);
    shadow->setColor(QColor(0, 40, 100, 180));  // deep blue shadow
    btn->setGraphicsEffect(shadow);

    btn->setCursor(Qt::PointingHandCursor);
    btn->setMinimumHeight(50);

    // Hover float-up via event install
    btn->installEventFilter(this);
}

void StartScreen::animateFloatUp(QPushButton *btn, bool up)
{
    // Store original Y on first call
    if (!m_originalY.contains(btn))
        m_originalY[btn] = btn->y();

    int targetY = up ? m_originalY[btn] - 6 : m_originalY[btn];
    auto *anim = new QPropertyAnimation(btn, "pos");
    anim->setDuration(150);
    anim->setEndValue(QPoint(btn->x(), targetY));
    anim->setEasingCurve(QEasingCurve::OutCubic);
    anim->start(QAbstractAnimation::DeleteWhenStopped);
}

StartScreen::StartScreen(QWidget *parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_StyledBackground);
    setStyleSheet("background: transparent;");

    auto *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(60, 40, 60, 40);

    // Left: Logo — 150% size (420 wide at 280*1.5, capped at 480)
    m_logo = new QLabel(this);
    QPixmap logoPixmap(":/logo-blue.png");
    QPixmap scaled = logoPixmap.scaled(420, 540, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    m_logo->setPixmap(scaled);
    m_logo->setAlignment(Qt::AlignCenter);
    m_logo->setMinimumWidth(420);
    m_logo->setStyleSheet("background: transparent;");

    // Right: Text-based menu items
    auto *rightLayout = new QVBoxLayout();
    rightLayout->setSpacing(8);
    rightLayout->setAlignment(Qt::AlignCenter);

    m_btnStart = new QPushButton(this);
    m_btnLeaderboard = new QPushButton(this);
    m_btnSettings = new QPushButton(this);

    setupTextButton(m_btnStart, "开始游戏");
    setupTextButton(m_btnLeaderboard, "排行榜");
    setupTextButton(m_btnSettings, "设置");

    rightLayout->addStretch();
    rightLayout->addWidget(m_btnStart);
    rightLayout->addWidget(m_btnLeaderboard);
    rightLayout->addWidget(m_btnSettings);
    rightLayout->addStretch();

    mainLayout->addWidget(m_logo);
    mainLayout->addStretch(1);
    mainLayout->addLayout(rightLayout);

    connect(m_btnStart, &QPushButton::clicked, this, &StartScreen::startGameClicked);
    connect(m_btnLeaderboard, &QPushButton::clicked, this, &StartScreen::leaderboardClicked);
    connect(m_btnSettings, &QPushButton::clicked, this, &StartScreen::settingsClicked);
}

bool StartScreen::eventFilter(QObject *obj, QEvent *event)
{
    auto *btn = qobject_cast<QPushButton*>(obj);
    if (!btn) return QWidget::eventFilter(obj, event);

    if (event->type() == QEvent::Enter) {
        animateFloatUp(btn, true);
    } else if (event->type() == QEvent::Leave) {
        animateFloatUp(btn, false);
    }
    return QWidget::eventFilter(obj, event);
}

void StartScreen::animateIn() {}
void StartScreen::animateOut() {}
