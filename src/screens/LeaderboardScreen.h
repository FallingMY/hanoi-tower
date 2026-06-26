#ifndef LEADERBOARDSCREEN_H
#define LEADERBOARDSCREEN_H

#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QStackedWidget>
#include <QLabel>

class LeaderboardDAO;

class LeaderboardScreen : public QWidget
{
    Q_OBJECT

public:
    explicit LeaderboardScreen(LeaderboardDAO *dao, QWidget *parent = nullptr);

    void refresh();

signals:
    void backClicked();

private:
    void populateTable(const QString &mode);

    LeaderboardDAO *m_dao;
    QTableWidget *m_table;
    QPushButton *m_btnFree;
    QPushButton *m_btnChallenge;
    QPushButton *m_btnBack;
    QLabel *m_emptyLabel;
    QString m_currentMode = "free";
};

#endif // LEADERBOARDSCREEN_H
