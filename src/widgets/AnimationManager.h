#ifndef ANIMATIONMANAGER_H
#define ANIMATIONMANAGER_H

#include <QObject>
#include <QPropertyAnimation>
#include <QParallelAnimationGroup>
#include <QSequentialAnimationGroup>
#include <QPauseAnimation>
#include <memory>

class AnimationManager : public QObject
{
    Q_OBJECT

public:
    static AnimationManager& instance();

    // Adjust duration by speed multiplier
    int adjustedDuration(int baseMs) const;

    // Convenience: create an opacity animation
    QPropertyAnimation* animateOpacity(QObject *target,
                                       const QByteArray &property,  // e.g. "blurRadius" or use QGraphicsOpacityEffect
                                       double from, double to,
                                       int baseMs,
                                       QEasingCurve curve = QEasingCurve::OutCubic);

    // Convenience: create a geometry/position animation
    QPropertyAnimation* animatePos(QObject *target,
                                   const QByteArray &property,
                                   const QVariant &from, const QVariant &to,
                                   int baseMs,
                                   QEasingCurve curve = QEasingCurve::OutCubic);

    // Create a parallel group with staggered start delays
    QParallelAnimationGroup* staggerGroup(const QVector<QAbstractAnimation*> &anims,
                                           int staggerDelayMs);

    // Update multiplier at runtime
    void setSpeedMultiplier(double mult);
    double speedMultiplier() const { return m_multiplier; }

signals:
    void multiplierChanged(double mult);

private:
    AnimationManager();
    double m_multiplier = 2.0;
};

#endif // ANIMATIONMANAGER_H
