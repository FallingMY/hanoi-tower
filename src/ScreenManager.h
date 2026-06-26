#ifndef SCREENMANAGER_H
#define SCREENMANAGER_H

#include <QObject>
#include "widgets/AnimatedStackedWidget.h"

class StartScreen;
class GameScreen;
class ScoreResultScreen;
class LeaderboardScreen;
class SettingsScreen;
class LeaderboardDAO;

class ScreenManager : public QObject
{
    Q_OBJECT

public:
    enum Screen {
        Start = 0,
        Game,
        ScoreResult,
        Leaderboard,
        Settings
    };

    explicit ScreenManager(AnimatedStackedWidget *stack,
                           LeaderboardDAO *dao,
                           QObject *parent = nullptr);

    void goTo(Screen screen);
    void goToStart();
    void goToGame();
    void goToResult(int score, int disks, int moves, int optimal,
                    int timeMs, const QString &mode);
    void goToLeaderboard();
    void goToSettings();

    StartScreen* startScreen() const { return m_start; }
    GameScreen* gameScreen() const { return m_game; }
    LeaderboardScreen* leaderboardScreen() const { return m_leaderboard; }

private:
    void setupConnections();

    AnimatedStackedWidget *m_stack;
    StartScreen *m_start;
    GameScreen *m_game;
    ScoreResultScreen *m_result;
    LeaderboardScreen *m_leaderboard;
    SettingsScreen *m_settings;
    LeaderboardDAO *m_dao;
};

#endif // SCREENMANAGER_H
