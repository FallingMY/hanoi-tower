#ifndef LEADERBOARDDAO_H
#define LEADERBOARDDAO_H

#include <QObject>
#include <QVector>
#include <QDateTime>
#include <QString>

struct LeaderboardEntry {
    QString name = "Player";
    int disks = 0;
    int moves = 0;
    int optimal = 0;
    int timeMs = 0;
    int score = 0;
    QDateTime date = QDateTime::currentDateTime();
};

struct LeaderboardData {
    int version = 1;
    QVector<LeaderboardEntry> freeEntries;
    QVector<LeaderboardEntry> challengeEntries;
};

class LeaderboardDAO : public QObject
{
    Q_OBJECT

public:
    explicit LeaderboardDAO(QObject *parent = nullptr);

    LeaderboardData load();
    void save(const LeaderboardData &data);

    void addEntry(const QString &mode, const LeaderboardEntry &entry);
    QVector<LeaderboardEntry> getTop(int n, const QString &mode) const;

    // Returns the highest disk count the player has completed in challenge mode
    int bestChallengeDisks() const;

private:
    QString filePath() const;
    QByteArray encrypt(const QByteArray &data) const;
    QByteArray decrypt(const QByteArray &data) const;

    static bool sortFree(const LeaderboardEntry &a, const LeaderboardEntry &b);
    static bool sortChallenge(const LeaderboardEntry &a, const LeaderboardEntry &b);

    LeaderboardData m_cache;
    bool m_dirty = false;

    static const char *kKey;
};

#endif // LEADERBOARDDAO_H
