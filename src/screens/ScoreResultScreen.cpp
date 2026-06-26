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
    setStyleSheet("background: rgba(18,18,20,0.85);");
    auto *layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);

    m_panel = new QWidget(this);
    m_panel->setFixedSize(340, 320);
    m_panel->setAttribute(Qt::WA_StyledBackground);
    m_panel->setStyleSheet("background: #24242C; border: 2px solid #3A86FF;");

    auto *panelLayout = new QVBoxLayout(m_panel);
    panelLayout->setSpacing(12);
    panelLayout->setContentsMargins(20, 20, 20, 20);
    panelLayout->setAlignment(Qt::AlignCenter);

    // Title
    m_title = new QLabel("恭喜通关！", this);
    m_title->setStyleSheet("color: #06D6A0; font-size: 18px;");
    m_title->setAlignment(Qt::AlignCenter);

    // Score
    m_score = new QLabel("得分: 0", this);
    m_score->setStyleSheet("color: #FFB703; font-size: 18px;");
    m_score->setAlignment(Qt::AlignCenter);

    // Details
    m_details = new QLabel("", this);
    m_details->setStyleSheet("color: #8D99AE;");
    m_details->setAlignment(Qt::AlignCenter);

    // Buttons
    m_btnRetry = new QPushButton("再来一次", this);
    m_btnRetry->setStyleSheet(
        "QPushButton { background-color: #3A86FF; color: #FFFFFF; "
        "  border: 2px solid #FFFFFF; padding: 8px; min-height: 40px; }"
        "QPushButton:hover { background-color: #2A6FD9; }"
        "QPushButton:pressed { background-color: #1A4FA0; }"
    );
    m_btnBack = new QPushButton("返回标题", this);
    m_btnBack->setStyleSheet(
        "QPushButton { background-color: #24242C; color: #FFFFFF; "
        "  border: 2px solid #FFFFFF; padding: 8px; min-height: 40px; }"
        "QPushButton:hover { background-color: #E63946; }"
    );

    panelLayout->addWidget(m_title);
    panelLayout->addWidget(m_score);
    panelLayout->addWidget(m_details);
    panelLayout->addSpacing(10);
    panelLayout->addWidget(m_btnRetry);
    panelLayout->addWidget(m_btnBack);

    layout->addWidget(m_panel, 0, Qt::AlignCenter);

    connect(m_btnRetry, &QPushButton::clicked, this, &ScoreResultScreen::retryClicked);
    connect(m_btnBack, &QPushButton::clicked, this, &ScoreResultScreen::backToStartClicked);
}

void ScoreResultScreen::showResult(int score, int disks, int moves, int optimal,
                                    int timeMs, bool isChallenge, bool won)
{
    hide();
    if (won) {
        m_title->setText("恭喜通关！");
        m_title->setStyleSheet("color: #06D6A0; font-size: 18px;");
    } else {
        m_title->setText("挑战失败");
        m_title->setStyleSheet("color: #D90429; font-size: 18px;");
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
