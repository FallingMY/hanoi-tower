#ifndef HANOIENGINE_H
#define HANOIENGINE_H

#include <QObject>
#include <QVector>
#include <array>
#include <vector>

class HanoiEngine : public QObject
{
    Q_OBJECT

public:
    enum class State { Idle, Playing, Won, Lost };
    enum class Mode { Free, Challenge, Demo };
    Q_ENUM(State)
    Q_ENUM(Mode)

    explicit HanoiEngine(QObject *parent = nullptr);

    // Lifecycle
    void reset(int diskCount);
    void start();
    void setMode(Mode mode);
    void setTimeLimit(int seconds);

    // Game actions
    bool canMove(int from, int to) const;
    void move(int from, int to);
    bool tryMove(int from, int to);

    // Query
    int topDisk(int peg) const;
    int diskCount(int peg) const;
    int moves() const { return m_moves; }
    int diskCount() const { return m_diskCount; }
    State state() const { return m_state; }
    Mode mode() const { return m_mode; }
    const std::vector<int>& peg(int index) const { return m_pegs[index]; }

    // Timing
    int elapsedMs() const { return m_elapsedMs; }
    int timeLimitMs() const { return m_timeLimitMs; }
    void tickElapsed(int ms);

    // Validation
    bool isWon() const;
    int optimalMoves() const;

signals:
    void stateChanged(State newState);
    void moveExecuted(int from, int to);
    void invalidMoveAttempted(int from, int to);
    void timeExpired();

private:
    std::array<std::vector<int>, 3> m_pegs;
    int m_diskCount = 3;
    int m_moves = 0;
    int m_elapsedMs = 0;
    int m_timeLimitMs = 0;
    State m_state = State::Idle;
    Mode m_mode = Mode::Free;
};

#endif // HANOIENGINE_H
