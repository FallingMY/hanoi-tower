#include "AnimatedButton.h"
#include "AnimationManager.h"

#include <QPainter>
#include <QTimer>

AnimatedButton::AnimatedButton(const QString &text, QWidget *parent)
    : QPushButton(text, parent)
{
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
    if (m_effect) m_effect->setOpacity(opacity);
    update();
}

void AnimatedButton::animateIn(int delayMs, int direction)
{
    Q_UNUSED(direction)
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
    auto *fadeAnim = AnimationManager::instance().animateOpacity(this, "opacity", 1.0, 0.0, 200);
    fadeAnim->start(QAbstractAnimation::DeleteWhenStopped);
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
