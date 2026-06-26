#include "HanoiEngine.h"
#include <cmath>
#include <algorithm>

HanoiEngine::HanoiEngine(QObject *parent)
    : QObject(parent)
{
}

void HanoiEngine::reset(int diskCount)
{
    m_diskCount = std::clamp(diskCount, 3, 7);
    m_moves = 0;
    m_elapsedMs = 0;
    m_state = State::Idle;

    // Clear all pegs
    for (auto &p : m_pegs)
        p.clear();

    // Place all disks on peg A (index 0), largest at bottom
    for (int i = m_diskCount; i >= 1; --i)
        m_pegs[0].push_back(i);
}

void HanoiEngine::start()
{
    m_state = State::Playing;
    m_moves = 0;
    m_elapsedMs = 0;
    emit stateChanged(m_state);
}

void HanoiEngine::setMode(Mode mode)
{
    m_mode = mode;
}

void HanoiEngine::setTimeLimit(int seconds)
{
    m_timeLimitMs = seconds * 1000;
}

bool HanoiEngine::canMove(int from, int to) const
{
    if (from == to)
        return false;
    if (from < 0 || from > 2 || to < 0 || to > 2)
        return false;
    if (m_pegs[from].empty())
        return false;

    int movingDisk = m_pegs[from].back();

    if (m_pegs[to].empty())
        return true;

    int targetDisk = m_pegs[to].back();
    return movingDisk < targetDisk;
}

void HanoiEngine::move(int from, int to)
{
    if (!canMove(from, to))
        return;

    m_pegs[to].push_back(m_pegs[from].back());
    m_pegs[from].pop_back();
    m_moves++;

    emit moveExecuted(from, to);

    if (isWon()) {
        m_state = State::Won;
        emit stateChanged(m_state);
    }
}

bool HanoiEngine::tryMove(int from, int to)
{
    if (from == to)
        return false;
    if (!canMove(from, to)) {
        emit invalidMoveAttempted(from, to);
        return false;
    }
    move(from, to);
    return true;
}

int HanoiEngine::topDisk(int peg) const
{
    if (m_pegs[peg].empty())
        return 0;
    return m_pegs[peg].back();
}

int HanoiEngine::diskCount(int peg) const
{
    return static_cast<int>(m_pegs[peg].size());
}

void HanoiEngine::tickElapsed(int ms)
{
    if (m_state != State::Playing)
        return;

    m_elapsedMs += ms;

    if (m_mode == Mode::Challenge && m_timeLimitMs > 0 && m_elapsedMs >= m_timeLimitMs) {
        m_state = State::Lost;
        emit stateChanged(m_state);
        emit timeExpired();
    }
}

bool HanoiEngine::isWon() const
{
    return !m_pegs[0].empty() == false
        && m_pegs[1].empty()
        && static_cast<int>(m_pegs[2].size()) == m_diskCount;
}

int HanoiEngine::optimalMoves() const
{
    // optimal = 2^n - 1
    return (1 << m_diskCount) - 1;
}
