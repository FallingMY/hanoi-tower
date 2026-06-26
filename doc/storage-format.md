# Storage Format — Hanoi Tower

## File Location

```
macOS:  ~/Library/Application Support/HanoiTower/leaderboard.dat
Linux:  ~/.local/share/HanoiTower/leaderboard.dat
Windows: %APPDATA%/HanoiTower/leaderboard.dat
```

Using QStandardPaths::AppDataLocation.

## Encryption

**XOR Obfuscation (Level A)**

Simple XOR cipher applied to the raw JSON bytes before writing.
This prevents casual tampering (modifying scores in a text editor).

```
key = "HANOI TOWER 2026"  (16 bytes, cycled through data)
For each byte of serialized JSON:
  encrypted[i] = json[i] XOR key[i % key.length]
```

Not cryptographically secure — does not need to be for a course project.
The intention is: "can't just open in VS Code and change 999 to 99999".

## JSON Schema (pre-encryption)

```json
{
  "version": 1,
  "free": [
    {
      "name": "Player",
      "disks": 5,
      "moves": 31,
      "optimal": 31,
      "time": 45000,
      "score": 6389,
      "date": "2026-06-26T10:30:00"
    }
  ],
  "challenge": [
    {
      "name": "Player",
      "disks": 5,
      "moves": 33,
      "optimal": 31,
      "time": 55000,
      "score": 21000,
      "date": "2026-06-26T11:00:00"
    }
  ]
}
```

## C++ Structures

```cpp
struct LeaderboardEntry {
    QString name = "Player";
    int disks = 0;
    int moves = 0;
    int optimal = 0;
    int timeMs = 0;        // milliseconds
    int score = 0;
    QDateTime date = QDateTime::currentDateTime();
};

struct LeaderboardData {
    int version = 1;
    QVector<LeaderboardEntry> freeEntries;
    QVector<LeaderboardEntry> challengeEntries;
};
```

## LeaderboardDAO API

```cpp
class LeaderboardDAO {
public:
    LeaderboardDAO();

    // Load from disk (decrypt + parse)
    LeaderboardData load();

    // Save to disk (serialize + encrypt)
    void save(const LeaderboardData& data);

    // Add a single entry and persist
    void addEntry(const QString& mode, const LeaderboardEntry& entry);

    // Get sorted top N entries for a mode
    QVector<LeaderboardEntry> getTop(int n, const QString& mode);

private:
    QString filePath();
    QByteArray encrypt(const QByteArray& data);
    QByteArray decrypt(const QByteArray& data);

    const QString m_key = "HANOI TOWER 2026";
};
```

## Sort Rules

Free mode entries sorted by:
  1. Score descending
  2. Moves ascending (tie-breaker)
  3. Time ascending (final tie-breaker)

Challenge mode entries sorted by:
  1. Disk count descending
  2. Score descending
  3. Time ascending

## Versioning

`version` field allows future format migrations. If version != expected,
the DAO returns empty data, effectively resetting storage. A file watcher
is NOT implemented — data is written only on game completion.
