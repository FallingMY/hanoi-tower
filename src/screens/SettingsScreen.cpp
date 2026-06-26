#include "SettingsScreen.h"
#include "data/SettingsStore.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFont>
#include <QFontDatabase>

SettingsScreen::SettingsScreen(QWidget *parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_StyledBackground);
    setStyleSheet("background: rgba(0,0,0,0.5);");
    QFont font("Ark Pixel 12px Prop zh_cn");
    font.setPixelSize(12);
    font.setStyleStrategy(QFont::NoAntialias);

    QFont titleFont(font);
    titleFont.setPixelSize(18);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 10, 20, 10);
    layout->setSpacing(20);

    // Top bar
    auto *topBar = new QHBoxLayout();
    auto *btnBack = new QPushButton("← 返回", this);
    btnBack->setFont(font);
    btnBack->setStyleSheet(
        "QPushButton { color: #ffffff; background: transparent; border: 1px solid #e94560; padding: 4px 12px; }"
        "QPushButton:hover { background: #e94560; }"
    );

    auto *title = new QLabel("设置", this);
    title->setFont(titleFont);
    title->setStyleSheet("color: #e94560;");

    topBar->addWidget(btnBack);
    topBar->addStretch();
    topBar->addWidget(title);
    topBar->addStretch();
    layout->addLayout(topBar);

    // Animation speed section
    auto *speedLabel = new QLabel("动画速度", this);
    speedLabel->setFont(font);
    speedLabel->setStyleSheet("color: #ffffff;");
    layout->addWidget(speedLabel);

    auto *speedRow = new QHBoxLayout();
    speedRow->setSpacing(8);
    speedRow->addStretch();

    QStringList speedTexts = {"1x", "1.5x", "2x", "3x", "5x"};
    double currentSpeed = SettingsStore::instance().animationSpeed();

    for (int i = 0; i < 5; ++i) {
        auto *btn = new QPushButton(speedTexts[i], this);
        btn->setFont(font);
        btn->setCheckable(true);
        btn->setFixedSize(60, 40);
        btn->setStyleSheet(
            "QPushButton { color: #a0a0b0; background: #0f3460; border: 1px solid #0f3460; }"
            "QPushButton:checked { color: #ffffff; background: #16213e; border-color: #16c79a; }"
            "QPushButton:hover { background: #16213e; }"
        );

        if (qFuzzyCompare(kSpeeds[i], currentSpeed))
            btn->setChecked(true);

        connect(btn, &QPushButton::clicked, this, [this, i, btn]() {
            // Uncheck all others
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
    m_currentLabel->setFont(font);
    m_currentLabel->setStyleSheet("color: #a0a0b0;");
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
