#include "AnimatedStackedWidget.h"
#include "AnimationManager.h"

#include <QParallelAnimationGroup>

AnimatedStackedWidget::AnimatedStackedWidget(QWidget *parent)
    : QStackedWidget(parent)
{
}

void AnimatedStackedWidget::slideTo(int index)
{
    if (index == currentIndex() || index < 0 || index >= count())
        return;

    m_pendingIndex = index;
    animateCurrentOut(index);
}

void AnimatedStackedWidget::fadeTo(int index)
{
    if (index == currentIndex() || index < 0 || index >= count())
        return;

    m_pendingIndex = index;

    // Set up next widget
    QWidget *next = widget(index);
    m_nextEffect = new QGraphicsOpacityEffect(next);
    m_nextEffect->setOpacity(0.0);
    next->setGraphicsEffect(m_nextEffect);
    next->show();

    // Fade current out
    QWidget *current = currentWidget();
    m_currentEffect = new QGraphicsOpacityEffect(current);
    m_currentEffect->setOpacity(1.0);
    current->setGraphicsEffect(m_currentEffect);

    auto *fadeOut = AnimationManager::instance().animateOpacity(
        current, "opacity", 1.0, 0.0, 300, QEasingCurve::InCubic);
    auto *fadeIn = AnimationManager::instance().animateOpacity(
        next, "opacity", 0.0, 1.0, 300, QEasingCurve::OutCubic);

    auto *group = new QParallelAnimationGroup(this);
    group->addAnimation(fadeOut);
    group->addAnimation(fadeIn);

    connect(group, &QParallelAnimationGroup::finished, this, [this]() {
        setCurrentIndex(m_pendingIndex);
        if (currentWidget()->graphicsEffect()) {
            currentWidget()->graphicsEffect()->deleteLater();
            currentWidget()->setGraphicsEffect(nullptr);
        }
        emit transitionFinished(m_pendingIndex);
    });

    group->start(QAbstractAnimation::DeleteWhenStopped);
}

void AnimatedStackedWidget::switchTo(int index)
{
    if (index >= 0 && index < count())
        setCurrentIndex(index);
}

void AnimatedStackedWidget::animateCurrentOut(int nextIndex)
{
    QWidget *current = currentWidget();
    m_currentEffect = new QGraphicsOpacityEffect(current);
    m_currentEffect->setOpacity(1.0);
    current->setGraphicsEffect(m_currentEffect);

    auto *fadeOut = AnimationManager::instance().animateOpacity(
        current, "opacity", 1.0, 0.0, 200, QEasingCurve::InCubic);

    connect(fadeOut, &QPropertyAnimation::finished, this, [this, nextIndex]() {
        animateNextIn(nextIndex);
    });

    fadeOut->start(QAbstractAnimation::DeleteWhenStopped);
}

void AnimatedStackedWidget::animateNextIn(int nextIndex)
{
    // If the pending index has changed (e.g. rapid clicking), skip
    if (nextIndex != m_pendingIndex)
        return;

    setCurrentIndex(nextIndex);

    QWidget *next = currentWidget();
    m_nextEffect = new QGraphicsOpacityEffect(next);
    m_nextEffect->setOpacity(0.0);
    next->setGraphicsEffect(m_nextEffect);

    auto *fadeIn = AnimationManager::instance().animateOpacity(
        next, "opacity", 0.0, 1.0, 300, QEasingCurve::OutCubic);

    connect(fadeIn, &QPropertyAnimation::finished, this, [this, nextIndex]() {
        if (currentWidget()->graphicsEffect()) {
            currentWidget()->graphicsEffect()->deleteLater();
            currentWidget()->setGraphicsEffect(nullptr);
        }
        emit transitionFinished(nextIndex);
    });

    fadeIn->start(QAbstractAnimation::DeleteWhenStopped);
}
