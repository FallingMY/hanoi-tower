#include "ScreenManager.h"
#include "screens/StartScreen.h"
#include "screens/GameScreen.h"
#include "screens/ScoreResultScreen.h"
#include "screens/LeaderboardScreen.h"
#include "screens/SettingsScreen.h"
#include "data/LeaderboardDAO.h"

ScreenManager::ScreenManager(AnimatedStackedWidget *stack,
                             LeaderboardDAO *dao,
                             QObject *parent)
    : QObject(parent)
    , m_stack(stack)
    , m_dao(dao)
{
    // Create screens
    m_start = new StartScreen();
    m_game = new GameScreen();
    m_result = new ScoreResultScreen();
    m_leaderboard = new LeaderboardScreen(m_dao);
    m_settings = new SettingsScreen();

    // Add to stack
    m_stack->addWidget(m_start);     // index 0
    m_stack->addWidget(m_game);      // index 1
    m_stack->addWidget(m_result);    // index 2
    m_stack->addWidget(m_leaderboard); // index 3
    m_stack->addWidget(m_settings);  // index 4

    setupConnections();
}

void ScreenManager::setupConnections()
{
    // Start screen
    connect(m_start, &StartScreen::startGameClicked, this, [this]() {
        goToGame();
    });
    connect(m_start, &StartScreen::leaderboardClicked, this, &ScreenManager::goToLeaderboard);
    connect(m_start, &StartScreen::settingsClicked, this, &ScreenManager::goToSettings);

    // Game screen
    connect(m_game, &GameScreen::backToStart, this, &ScreenManager::goToStart);
    connect(m_game, &GameScreen::gameCompleted, this, [this](int score, int disks, int moves, int timeMs, const QString &mode) {
        // Save to leaderboard
        LeaderboardEntry entry;
        entry.disks = disks;
        entry.moves = moves;
        entry.optimal = (1 << disks) - 1;
        entry.timeMs = timeMs;
        entry.score = score;
        m_dao->addEntry(mode, entry);

        goToResult(score, disks, moves, entry.optimal, timeMs, mode);
    });

    // Score result screen
    connect(m_result, &ScoreResultScreen::retryClicked, this, [this]() {
        goToGame();
    });
    connect(m_result, &ScoreResultScreen::backToStartClicked, this, &ScreenManager::goToStart);

    // Leaderboard screen
    connect(m_leaderboard, &LeaderboardScreen::backClicked, this, &ScreenManager::goToStart);

    // Settings screen
    connect(m_settings, &SettingsScreen::backClicked, this, &ScreenManager::goToStart);
}

void ScreenManager::goTo(Screen screen)
{
    // Animate transition
    m_start->animateOut();
    m_stack->fadeTo(static_cast<int>(screen));
}

void ScreenManager::goToStart()
{
    m_game->reset();
    m_stack->setCurrentIndex(Start);
    m_start->animateIn();
}

void ScreenManager::goToGame()
{
    m_stack->setCurrentIndex(Game);
    m_game->startGame(HanoiEngine::Mode::Free);
}

void ScreenManager::goToResult(int score, int disks, int moves, int optimal,
                                int timeMs, const QString &mode)
{
    int idx = ScoreResult;
    m_stack->setCurrentIndex(idx);
    bool isChallenge = (mode == "challenge");
    m_result->showResult(score, disks, moves, optimal, timeMs, isChallenge, true);
}

void ScreenManager::goToLeaderboard()
{
    m_stack->setCurrentIndex(Leaderboard);
    m_leaderboard->refresh();
}

void ScreenManager::goToSettings()
{
    m_stack->setCurrentIndex(Settings);
}
