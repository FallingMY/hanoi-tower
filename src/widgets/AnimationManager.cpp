#include "AnimationManager.h"
#include "data/SettingsStore.h"

AnimationManager& AnimationManager::instance()
{
    static AnimationManager mgr;
    return mgr;
}

AnimationManager::AnimationManager()
    : QObject(nullptr)
{
    m_multiplier = SettingsStore::instance().animationSpeed();
    connect(&SettingsStore::instance(), &SettingsStore::animationSpeedChanged,
            this, &AnimationManager::setSpeedMultiplier);
}

int AnimationManager::adjustedDuration(int baseMs) const
{
    return static_cast<int>(baseMs / m_multiplier);
}

QPropertyAnimation* AnimationManager::animateOpacity(QObject *target,
                                                      const QByteArray &property,
                                                      double from, double to,
                                                      int baseMs,
                                                      QEasingCurve curve)
{
    auto *anim = new QPropertyAnimation(target, property);
    anim->setStartValue(from);
    anim->setEndValue(to);
    anim->setDuration(adjustedDuration(baseMs));
    anim->setEasingCurve(curve);
    return anim;
}

QPropertyAnimation* AnimationManager::animatePos(QObject *target,
                                                  const QByteArray &property,
                                                  const QVariant &from, const QVariant &to,
                                                  int baseMs,
                                                  QEasingCurve curve)
{
    auto *anim = new QPropertyAnimation(target, property);
    anim->setStartValue(from);
    anim->setEndValue(to);
    anim->setDuration(adjustedDuration(baseMs));
    anim->setEasingCurve(curve);
    return anim;
}

QParallelAnimationGroup* AnimationManager::staggerGroup(const QVector<QAbstractAnimation*> &anims,
                                                         int staggerDelayMs)
{
    auto *group = new QParallelAnimationGroup;
    int adjustedStagger = adjustedDuration(staggerDelayMs);
    for (int i = 0; i < anims.size(); ++i) {
        // Wrap each animation in a sequential group with a leading pause
        auto *seq = new QSequentialAnimationGroup;
        if (i > 0) {
            auto *pause = new QPauseAnimation(adjustedStagger * i);
            seq->addAnimation(pause);
        }
        seq->addAnimation(anims[i]);
        group->addAnimation(seq);
    }
    return group;
}

void AnimationManager::setSpeedMultiplier(double mult)
{
    if (m_multiplier != mult) {
        m_multiplier = mult;
        emit multiplierChanged(mult);
    }
}
