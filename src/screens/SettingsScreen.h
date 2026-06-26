#ifndef SETTINGSSCREEN_H
#define SETTINGSSCREEN_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVector>

class SettingsScreen : public QWidget
{
    Q_OBJECT

public:
    explicit SettingsScreen(QWidget *parent = nullptr);

signals:
    void backClicked();

private:
    void selectSpeed(int index);
    QVector<QPushButton*> m_speedButtons;
    QLabel *m_currentLabel;

    static constexpr double kSpeeds[5] = {1.0, 1.5, 2.0, 3.0, 5.0};
};

#endif // SETTINGSSCREEN_H
