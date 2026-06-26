#ifndef ANIMATEDBUTTON_H
#define ANIMATEDBUTTON_H

#include <QPushButton>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>

class AnimatedButton : public QPushButton
{
    Q_OBJECT
    Q_PROPERTY(double buttonScale READ buttonScale WRITE setButtonScale)
    Q_PROPERTY(qreal opacity READ opacity WRITE setOpacity)

public:
    explicit AnimatedButton(const QString &text, QWidget *parent = nullptr);

    double buttonScale() const { return m_scale; }
    void setButtonScale(double scale);

    qreal opacity() const { return m_opacity; }
    void setOpacity(qreal opacity);

    // Animate entrance (fade in + slide from side)
    void animateIn(int delayMs = 0, int direction = 1); // direction: -1=left, 1=right
    void animateOut(int direction = 1);

    // Style the button with pixel-art look
    void setPixelStyle();

signals:
    void animationFinished();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    double m_scale = 1.0;
    qreal m_opacity = 1.0;
    QGraphicsOpacityEffect *m_effect = nullptr;
};

#endif // ANIMATEDBUTTON_H
