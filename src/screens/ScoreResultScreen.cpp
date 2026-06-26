#include "ScoreResultScreen.h"
#include "widgets/AnimationManager.h"

#include <QVBoxLayout>
#include <QPropertyAnimation>
#include <QVariantAnimation>
#include <QFont>
#include <QFontDatabase>

ScoreResultScreen::ScoreResultScreen(QWidget *parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_StyledBackground);
    setStyleSheet("background: rgba(18,18,20,0.80);");
    auto *layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);

    // No container panel — text floats directly on semi-transparent overlay
    m_title = new QLabel("恭喜通关！", this);
    m_title->setStyleSheet("color: #06D6A0; font-size: 22px; background: transparent;");
    m_title->setAlignment(Qt::AlignCenter);

    m_score = new QLabel("得分: 0", this);
    m_score->setStyleSheet("color: #FFB703; font-size: 22px; background: transparent;");
    m_score->setAlignment(Qt::AlignCenter);

    m_details = new QLabel("", this);
    m_details->setStyleSheet("color: #8D99AE; background: transparent;");
    m_details->setAlignment(Qt::AlignCenter);

    m_btnRetry = new QPushButton("再来一次", this);
    m_btnRetry->setStyleSheet(
        "QPushButton { color: #FFFFFF; background: transparent; border: none; font-size: 16px; }"
        "QPushButton:hover { color: #3A86FF; }"
    );
    m_btnBack = new QPushButton("返回标题", this);
    m_btnBack->setStyleSheet(
        "QPushButton { color: #8D99AE; background: transparent; border: none; }"
        "QPushButton:hover { color: #3A86FF; }"
    );

    layout->addStretch(2);
    layout->addWidget(m_title, 0, Qt::AlignCenter);
    layout->addSpacing(8);
    layout->addWidget(m_score, 0, Qt::AlignCenter);
    layout->addSpacing(12);
    layout->addWidget(m_details, 0, Qt::AlignCenter);
    layout->addSpacing(24);
    layout->addWidget(m_btnRetry, 0, Qt::AlignCenter);
    layout->addWidget(m_btnBack, 0, Qt::AlignCenter);
    layout->addStretch(3);

    connect(m_btnRetry, &QPushButton::clicked, this, &ScoreResultScreen::retryClicked);
    connect(m_btnBack, &QPushButton::clicked, this, &ScoreResultScreen::backToStartClicked);
}

void ScoreResultScreen::showResult(int score, int disks, int moves, int optimal,
                                    int timeMs, bool isChallenge, bool won)
{
    hide();
    if (won) {
        m_title->setText("恭喜通关！");
        m_title->setStyleSheet("color: #06D6A0; font-size: 22px; background: transparent;");
    } else {
        m_title->setText("挑战失败");
        m_title->setStyleSheet("color: #D90429; font-size: 22px; background: transparent;");
    }

    int mins = timeMs / 60000;
    int secs = (timeMs / 1000) % 60;
    QString timeStr = QString("%1:%2").arg(mins, 2, 10, QChar('0')).arg(secs, 2, 10, QChar('0'));

    m_details->setText(QString("盘数: %1  步数: %2/%3\n用时: %4")
                       .arg(disks).arg(moves).arg(optimal).arg(timeStr));

    m_btnRetry->setVisible(won || !isChallenge);
    animateScore(score);
    show();
}

void ScoreResultScreen::animateScore(int finalScore)
{
    auto *valueAnim = new QVariantAnimation(this);
    valueAnim->setDuration(1500);
    valueAnim->setStartValue(0);
    valueAnim->setEndValue(finalScore);
    valueAnim->setEasingCurve(QEasingCurve::OutBack);
    connect(valueAnim, &QVariantAnimation::valueChanged, this, [this](const QVariant &val) {
        m_score->setText(QString("得分: %1").arg(val.toInt()));
    });
    valueAnim->start(QAbstractAnimation::DeleteWhenStopped);
}
