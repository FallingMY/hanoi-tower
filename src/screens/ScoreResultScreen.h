#ifndef SCORERESULTSCREEN_H
#define SCORERESULTSCREEN_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>

class ScoreResultScreen : public QWidget
{
    Q_OBJECT

public:
    explicit ScoreResultScreen(QWidget *parent = nullptr);

    void showResult(int score, int disks, int moves, int optimal,
                    int timeMs, bool isChallenge, bool won);

signals:
    void retryClicked();
    void backToStartClicked();

private:
    QLabel *m_title;
    QLabel *m_score;
    QLabel *m_details;
    QPushButton *m_btnRetry;
    QPushButton *m_btnBack;
    QWidget *m_panel;

    void animateScore(int finalScore);
};

#endif // SCORERESULTSCREEN_H
