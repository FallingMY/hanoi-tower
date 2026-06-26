#include "AnimatedButton.h"
#include "AnimationManager.h"

#include <QPainter>
#include <QFont>
#include <QFontDatabase>
#include <QTimer>

AnimatedButton::AnimatedButton(const QString &text, QWidget *parent)
    : QPushButton(text, parent)
{
    setPixelStyle();

    // Opacity effect for fade animations
    m_effect = new QGraphicsOpacityEffect(this);
    m_effect->setOpacity(1.0);
    setGraphicsEffect(m_effect);
}

void AnimatedButton::setButtonScale(double scale)
{
    m_scale = scale;
    update();
}

void AnimatedButton::setOpacity(qreal opacity)
{
    m_opacity = opacity;
    if (m_effect)
        m_effect->setOpacity(opacity);
    update();
}

void AnimatedButton::animateIn(int delayMs, int direction)
{
    Q_UNUSED(direction)
    // Start visible, then do a subtle pulse
    auto *scaleAnim = new QPropertyAnimation(this, "buttonScale");
    scaleAnim->setDuration(300);
    scaleAnim->setStartValue(0.95);
    scaleAnim->setEndValue(1.0);
    scaleAnim->setEasingCurve(QEasingCurve::OutBack);

    QTimer::singleShot(delayMs, this, [scaleAnim]() {
        scaleAnim->start(QAbstractAnimation::DeleteWhenStopped);
    });
}

void AnimatedButton::animateOut(int direction)
{
    Q_UNUSED(direction)
    // Quick fade out
    auto *fadeAnim = AnimationManager::instance().animateOpacity(
        this, "opacity", 1.0, 0.0, 200);
    fadeAnim->start(QAbstractAnimation::DeleteWhenStopped);
}

void AnimatedButton::setPixelStyle()
{
    QFont font("Ark Pixel 12px Prop zh_cn");
    font.setPixelSize(12);
    font.setStyleStrategy(QFont::NoAntialias);
    setFont(font);

    setMinimumHeight(40);
    setMinimumWidth(160);
    setCursor(Qt::PointingHandCursor);
    setStyleSheet(
        "AnimatedButton {"
        "  background-color: #0f3460;"
        "  color: #ffffff;"
        "  border: 2px solid #e94560;"
        "  border-radius: 0px;"
        "  padding: 8px 16px;"
        "}"
        "AnimatedButton:hover {"
        "  background-color: #16213e;"
        "  border-color: #16c79a;"
        "}"
        "AnimatedButton:pressed {"
        "  background-color: #e94560;"
        "}"
    );
}

void AnimatedButton::paintEvent(QPaintEvent *event)
{
    if (m_scale != 1.0) {
        QPainter p(this);
        p.save();
        p.translate(width() / 2.0, height() / 2.0);
        p.scale(m_scale, m_scale);
        p.translate(-width() / 2.0, -height() / 2.0);
        QPushButton::paintEvent(event);
        p.restore();
    } else {
        QPushButton::paintEvent(event);
    }
}
