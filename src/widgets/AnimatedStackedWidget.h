#ifndef ANIMATEDSTACKEDWIDGET_H
#define ANIMATEDSTACKEDWIDGET_H

#include <QStackedWidget>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>

class AnimatedStackedWidget : public QStackedWidget
{
    Q_OBJECT

public:
    explicit AnimatedStackedWidget(QWidget *parent = nullptr);

    // Animated transition to index
    void slideTo(int index);
    void fadeTo(int index);

    // Direct switch without animation
    void switchTo(int index);

signals:
    void transitionFinished(int index);

private:
    void animateCurrentOut(int nextIndex);
    void animateNextIn(int nextIndex);

    QGraphicsOpacityEffect *m_currentEffect = nullptr;
    QGraphicsOpacityEffect *m_nextEffect = nullptr;
    int m_pendingIndex = -1;
};

#endif // ANIMATEDSTACKEDWIDGET_H
