#include "LeaderboardDAO.h"

#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <algorithm>

const char *LeaderboardDAO::kKey = "HANOI TOWER 2026";

LeaderboardDAO::LeaderboardDAO(QObject *parent)
    : QObject(parent)
{
    m_cache = load();
}

QString LeaderboardDAO::filePath() const
{
    QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dir);
    return dir + "/leaderboard.dat";
}

QByteArray LeaderboardDAO::encrypt(const QByteArray &data) const
{
    QByteArray result = data;
    int keyLen = static_cast<int>(std::strlen(kKey));
    for (int i = 0; i < result.size(); ++i)
        result[i] = result[i] ^ kKey[i % keyLen];
    return result;
}

QByteArray LeaderboardDAO::decrypt(const QByteArray &data) const
{
    // XOR is symmetric
    return encrypt(data);
}

LeaderboardData LeaderboardDAO::load()
{
    LeaderboardData data;

    QFile file(filePath());
    if (!file.open(QIODevice::ReadOnly))
        return data;

    QByteArray raw = file.readAll();
    file.close();

    QByteArray decrypted = decrypt(raw);
    QJsonDocument doc = QJsonDocument::fromJson(decrypted);
    if (doc.isNull() || !doc.isObject())
        return data;

    QJsonObject root = doc.object();
    data.version = root["version"].toInt(1);

    QJsonArray freeArr = root["free"].toArray();
    for (const auto &val : freeArr) {
        QJsonObject obj = val.toObject();
        LeaderboardEntry e;
        e.name = obj["name"].toString("Player");
        e.disks = obj["disks"].toInt();
        e.moves = obj["moves"].toInt();
        e.optimal = obj["optimal"].toInt();
        e.timeMs = obj["time"].toInt();
        e.score = obj["score"].toInt();
        e.date = QDateTime::fromString(obj["date"].toString(), Qt::ISODate);
        data.freeEntries.append(e);
    }

    QJsonArray chalArr = root["challenge"].toArray();
    for (const auto &val : chalArr) {
        QJsonObject obj = val.toObject();
        LeaderboardEntry e;
        e.name = obj["name"].toString("Player");
        e.disks = obj["disks"].toInt();
        e.moves = obj["moves"].toInt();
        e.optimal = obj["optimal"].toInt();
        e.timeMs = obj["time"].toInt();
        e.score = obj["score"].toInt();
        e.date = QDateTime::fromString(obj["date"].toString(), Qt::ISODate);
        data.challengeEntries.append(e);
    }

    return data;
}

void LeaderboardDAO::save(const LeaderboardData &data)
{
    QJsonObject root;
    root["version"] = data.version;

    auto entriesToArray = [](const QVector<LeaderboardEntry> &entries) {
        QJsonArray arr;
        for (const auto &e : entries) {
            QJsonObject obj;
            obj["name"] = e.name;
            obj["disks"] = e.disks;
            obj["moves"] = e.moves;
            obj["optimal"] = e.optimal;
            obj["time"] = e.timeMs;
            obj["score"] = e.score;
            obj["date"] = e.date.toString(Qt::ISODate);
            arr.append(obj);
        }
        return arr;
    };

    root["free"] = entriesToArray(data.freeEntries);
    root["challenge"] = entriesToArray(data.challengeEntries);

    QJsonDocument doc(root);
    QByteArray json = doc.toJson(QJsonDocument::Indented);
    QByteArray encrypted = encrypt(json);

    QFile file(filePath());
    if (file.open(QIODevice::WriteOnly)) {
        file.write(encrypted);
        file.close();
    }
}

void LeaderboardDAO::addEntry(const QString &mode, const LeaderboardEntry &entry)
{
    if (mode == "free") {
        m_cache.freeEntries.append(entry);
        std::sort(m_cache.freeEntries.begin(), m_cache.freeEntries.end(), sortFree);
        // Keep top 50
        while (m_cache.freeEntries.size() > 50)
            m_cache.freeEntries.pop_back();
    } else if (mode == "challenge") {
        m_cache.challengeEntries.append(entry);
        std::sort(m_cache.challengeEntries.begin(), m_cache.challengeEntries.end(), sortChallenge);
        while (m_cache.challengeEntries.size() > 50)
            m_cache.challengeEntries.pop_back();
    }
    save(m_cache);
}

QVector<LeaderboardEntry> LeaderboardDAO::getTop(int n, const QString &mode) const
{
    if (mode == "free")
        return m_cache.freeEntries.mid(0, n);
    return m_cache.challengeEntries.mid(0, n);
}

int LeaderboardDAO::bestChallengeDisks() const
{
    int best = 3;  // default minimum
    for (const auto &e : m_cache.challengeEntries) {
        if (e.disks > best)
            best = e.disks;
    }
    return best;
}

bool LeaderboardDAO::sortFree(const LeaderboardEntry &a, const LeaderboardEntry &b)
{
    if (a.score != b.score) return a.score > b.score;
    if (a.moves != b.moves) return a.moves < b.moves;
    return a.timeMs < b.timeMs;
}

bool LeaderboardDAO::sortChallenge(const LeaderboardEntry &a, const LeaderboardEntry &b)
{
    if (a.disks != b.disks) return a.disks > b.disks;
    if (a.score != b.score) return a.score > b.score;
    return a.timeMs < b.timeMs;
}
