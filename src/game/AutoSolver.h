#ifndef AUTOSOLVER_H
#define AUTOSOLVER_H

#include <QObject>
#include <QVector>
#include <QPair>

class AutoSolver : public QObject
{
    Q_OBJECT

public:
    explicit AutoSolver(QObject *parent = nullptr);

    // Generate all moves for n disks from->to using aux
    void solve(int n, int from, int to, int aux);

    // Iterator interface
    bool hasNext() const;
    QPair<int, int> next();     // returns (from, to)
    int totalSteps() const { return m_moves.size(); }
    int currentStep() const { return m_currentStep; }
    bool isComplete() const { return m_currentStep >= m_moves.size(); }
    void reset();

signals:
    void finished();

private:
    void generate(int n, int from, int to, int aux);
    QVector<QPair<int, int>> m_moves;
    int m_currentStep = 0;
};

#endif // AUTOSOLVER_H
