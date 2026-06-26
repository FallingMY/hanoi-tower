#include "SettingsScreen.h"
#include "data/SettingsStore.h"

#include <QVBoxLayout>
#include <QHBoxLayout>

static const char *kSpeedBtn = R"(
    QPushButton {
        color: #8D99AE; background: #121214; border: 2px solid #24242C;
    }
    QPushButton:checked {
        color: #FFFFFF; background: #3A86FF; border-color: #FFFFFF;
    }
    QPushButton:hover {
        color: #FFFFFF; background: #2A6FD9;
    }
)";

SettingsScreen::SettingsScreen(QWidget *parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_StyledBackground);
    setStyleSheet("background: rgba(18,18,20,0.85);");

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 10, 20, 10);
    layout->setSpacing(20);

    // Top bar
    auto *topBar = new QHBoxLayout();
    auto *btnBack = new QPushButton("← 返回", this);
    btnBack->setStyleSheet(
        "QPushButton { background: transparent; color: #FFFFFF; "
        "  border: 2px solid #3A86FF; padding: 4px 12px; }"
        "QPushButton:hover { background: #3A86FF; }"
    );
    auto *title = new QLabel("设置", this);
    title->setStyleSheet("color: #FFB703; font-size: 18px;");

    topBar->addWidget(btnBack);
    topBar->addStretch();
    topBar->addWidget(title);
    topBar->addStretch();
    layout->addLayout(topBar);

    // Animation speed
    auto *speedLabel = new QLabel("动画速度", this);
    speedLabel->setStyleSheet("color: #FFFFFF; font-size: 14px;");
    layout->addWidget(speedLabel);

    auto *speedRow = new QHBoxLayout();
    speedRow->setSpacing(8);
    speedRow->addStretch();

    QStringList speedTexts = {"1x", "1.5x", "2x", "3x", "5x"};
    double currentSpeed = SettingsStore::instance().animationSpeed();

    for (int i = 0; i < 5; ++i) {
        auto *btn = new QPushButton(speedTexts[i], this);
        btn->setCheckable(true);
        btn->setFixedSize(60, 40);
        btn->setStyleSheet(kSpeedBtn);
        if (qFuzzyCompare(kSpeeds[i], currentSpeed))
            btn->setChecked(true);
        connect(btn, &QPushButton::clicked, this, [this, i, btn]() {
            for (auto *b : m_speedButtons)
                if (b != btn) b->setChecked(false);
            selectSpeed(i);
        });
        m_speedButtons.append(btn);
        speedRow->addWidget(btn);
    }
    speedRow->addStretch();
    layout->addLayout(speedRow);

    m_currentLabel = new QLabel(QString("当前: %1x").arg(currentSpeed, 0, 'f', 1), this);
    m_currentLabel->setStyleSheet("color: #8D99AE;");
    layout->addWidget(m_currentLabel);
    layout->addStretch();

    connect(btnBack, &QPushButton::clicked, this, &SettingsScreen::backClicked);
}

void SettingsScreen::selectSpeed(int index)
{
    double speed = kSpeeds[index];
    SettingsStore::instance().setAnimationSpeed(speed);
    m_currentLabel->setText(QString("当前: %1x").arg(speed, 0, 'f', 1));
}
