#include "AutoSolver.h"

AutoSolver::AutoSolver(QObject *parent)
    : QObject(parent)
{
}

void AutoSolver::solve(int n, int from, int to, int aux)
{
    m_moves.clear();
    m_currentStep = 0;
    generate(n, from, to, aux);
}

void AutoSolver::generate(int n, int from, int to, int aux)
{
    if (n == 0)
        return;
    generate(n - 1, from, aux, to);
    m_moves.append(qMakePair(from, to));
    generate(n - 1, aux, to, from);
}

bool AutoSolver::hasNext() const
{
    return m_currentStep < m_moves.size();
}

QPair<int, int> AutoSolver::next()
{
    if (m_currentStep >= m_moves.size()) {
        emit finished();
        return qMakePair(-1, -1);
    }
    return m_moves[m_currentStep++];
}

void AutoSolver::reset()
{
    m_currentStep = 0;
}
