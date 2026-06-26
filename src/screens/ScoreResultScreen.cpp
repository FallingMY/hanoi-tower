#include "ScoreResultScreen.h"
#include "widgets/AnimationManager.h"

#include <QVBoxLayout>
#include <QPropertyAnimation>
#include <QFont>
#include <QFontDatabase>
#include <QGraphicsOpacityEffect>

ScoreResultScreen::ScoreResultScreen(QWidget *parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_StyledBackground);
    setStyleSheet("background: rgba(0,0,0,0.5);");
    auto *layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);

    m_panel = new QWidget(this);
    m_panel->setFixedSize(340, 320);
    m_panel->setStyleSheet("background: #1a1a2e; border: 2px solid #e94560;");

    auto *panelLayout = new QVBoxLayout(m_panel);
    panelLayout->setSpacing(12);
    panelLayout->setContentsMargins(20, 20, 20, 20);
    panelLayout->setAlignment(Qt::AlignCenter);

    QFont titleFont("Ark Pixel 12px Prop zh_cn");
    titleFont.setPixelSize(18);
    titleFont.setStyleStrategy(QFont::NoAntialias);

    QFont detailFont("Ark Pixel 12px Prop zh_cn");
    detailFont.setPixelSize(12);
    detailFont.setStyleStrategy(QFont::NoAntialias);

    m_title = new QLabel("恭喜通关！", this);
    m_title->setFont(titleFont);
    m_title->setStyleSheet("color: #16c79a;");
    m_title->setAlignment(Qt::AlignCenter);

    m_score = new QLabel("得分: 0", this);
    m_score->setFont(titleFont);
    m_score->setStyleSheet("color: #e9b845;");
    m_score->setAlignment(Qt::AlignCenter);

    m_details = new QLabel("", this);
    m_details->setFont(detailFont);
    m_details->setStyleSheet("color: #a0a0b0;");
    m_details->setAlignment(Qt::AlignCenter);

    m_btnRetry = new QPushButton("再来一次", this);
    m_btnBack = new QPushButton("返回标题", this);
    for (auto *btn : {m_btnRetry, m_btnBack}) {
        btn->setFont(detailFont);
        btn->setFixedHeight(40);
        btn->setStyleSheet(
            "QPushButton { color: #ffffff; background: #0f3460; border: 2px solid #e94560; }"
            "QPushButton:hover { background: #16213e; }"
        );
    }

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
    hide(); // reset state

    if (won) {
        m_title->setText("恭喜通关！");
        m_title->setStyleSheet("color: #16c79a;");
    } else {
        m_title->setText("挑战失败");
        m_title->setStyleSheet("color: #e94560;");
    }

    int mins = timeMs / 60000;
    int secs = (timeMs / 1000) % 60;
    QString timeStr = QString("%1:%2").arg(mins, 2, 10, QChar('0')).arg(secs, 2, 10, QChar('0'));

    m_details->setText(QString("盘数: %1  步数: %2/%3\n用时: %4")
                       .arg(disks)
                       .arg(moves)
                       .arg(optimal)
                       .arg(timeStr));

    m_btnRetry->setVisible(won || !isChallenge);

    animateScore(score);
    show();
}

void ScoreResultScreen::animateScore(int finalScore)
{
    // Animate score from 0 to final
    auto *anim = new QPropertyAnimation(this, "windowOpacity", this);
    anim->setDuration(1500);
    anim->setStartValue(0);
    anim->setEndValue(1.0);

    // Use a value animation to tick the score number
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
