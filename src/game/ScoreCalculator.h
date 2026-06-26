#ifndef SCORECALCULATOR_H
#define SCORECALCULATOR_H

#include <QString>

class ScoreCalculator
{
public:
    // Compute score given game parameters
    static int calculate(int disks, int moves, int timeMs, const QString &mode);

    // Challenge mode time limit for given disk count
    static int timeLimitSeconds(int disks);

    // Reference expected time (used for time bonus calculation)
    static int referenceTimeMs(int disks);

    // Recommended time = reference * 1.2
    static int recommendedTimeMs(int disks);

private:
    static const int kFloorScore;
    static const int kDiskBaseMultiplier;
    static const int kMaxTimeBonus;

    // Reference times in milliseconds for each disk count (index = disk count)
    static const int kReferenceTimes[8];   // indices 0-7, index 0 unused
    static const int kTimeLimits[8];       // challenge mode time limits in seconds
};

#endif // SCORECALCULATOR_H
