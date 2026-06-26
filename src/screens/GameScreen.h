#ifndef GAMESCREEN_H
#define GAMESCREEN_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QSpinBox>
#include <QTimer>
#include <memory>

#include "game/HanoiEngine.h"
#include "game/TowerWidget.h"
#include "game/AutoSolver.h"

class ConfirmButton;
class QKeyEvent;

class GameScreen : public QWidget
{
    Q_OBJECT

public:
    explicit GameScreen(QWidget *parent = nullptr);

    void startGame(HanoiEngine::Mode mode);
    void reset();
    HanoiEngine::Mode currentMode() const { return m_engine->mode(); }

signals:
    void exitRequested();
    void gameCompleted(int score, int disks, int moves, int timeMs, const QString &mode);
    void backToStart();

protected:
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void onPegClicked(int peg);
    void onStateChanged(HanoiEngine::State state);
    void onTimerTick();
    void onModeSelected();
    void onStartGame();

private:
    void showModeSelect();
    void hideModeSelect();
    void startPlaying();
    void handleMove(int from, int to);
    void updateHUD();
    void showPauseOverlay();
    void onDemoStep();

    std::unique_ptr<HanoiEngine> m_engine;
    std::unique_ptr<AutoSolver> m_solver;

    // UI
    TowerWidget *m_tower;
    QLabel *m_lblMoves;
    QLabel *m_lblTimer;
    QLabel *m_lblMode;
    QPushButton *m_btnExit;
    QPushButton *m_btnReset;
    QPushButton *m_btnDemo;

    // Mode select panel
    QWidget *m_modePanel;
    QPushButton *m_btnFree;
    QPushButton *m_btnChallenge;
    QPushButton *m_btnDemoMode;
    QSpinBox *m_spinDisks;
    QPushButton *m_btnRandom;
    QPushButton *m_btnStart;
    QLabel *m_lblStatus;

    // Pause overlay
    QWidget *m_pauseOverlay;

    // Timer
    QTimer *m_gameTimer;
    QTimer *m_demoStartTimer;
    int m_elapsedMs = 0;

    // Demo state
    bool m_demoRunning = false;
    QTimer *m_demoTimer;

    // Selection state
    int m_keyboardSelection = 0; // 0=A, 1=B, 2=C
    bool m_needsConfirm = false; // select disk first, then target
    bool m_moveReady = false;    // arrow shown, waiting for second click to confirm
};

#endif // GAMESCREEN_H
