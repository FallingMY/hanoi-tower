#ifndef STARTSCREEN_H
#define STARTSCREEN_H

#include <QWidget>
#include <QLabel>
#include "widgets/AnimatedButton.h"

class StartScreen : public QWidget
{
    Q_OBJECT

public:
    explicit StartScreen(QWidget *parent = nullptr);

    void animateIn();
    void animateOut();

signals:
    void startGameClicked();
    void leaderboardClicked();
    void settingsClicked();

private:
    QLabel *m_logo;
    AnimatedButton *m_btnStart;
    AnimatedButton *m_btnLeaderboard;
    AnimatedButton *m_btnSettings;
};

#endif // STARTSCREEN_H
