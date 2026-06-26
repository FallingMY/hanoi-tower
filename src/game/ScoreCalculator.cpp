#include "ScoreCalculator.h"
#include <algorithm>
#include <cmath>

const int ScoreCalculator::kReferenceTimes[8] = {
    0, 0, 0,
    15000, 30000, 60000, 120000, 240000
};

const int ScoreCalculator::kTimeLimits[8] = {
    0, 0, 0,
    60, 90, 150, 240, 360
};

const int ScoreCalculator::kFloorScore = 1000;
const int ScoreCalculator::kDiskBaseMultiplier = 500;
const int ScoreCalculator::kMaxTimeBonus = 2000;

int ScoreCalculator::calculate(int disks, int moves, int timeMs, const QString &mode)
{
    if (disks < 3 || disks > 7)
        return 0;

    // Floor score — everyone gets this
    int floorScore = kFloorScore;

    // Disk bonus — exponential in disk count
    int diskBonus = disks * disks * kDiskBaseMultiplier;

    // Time bonus
    int recTime = recommendedTimeMs(disks);
    int timeBonus = 0;
    if (timeMs < recTime) {
        double ratio = static_cast<double>(recTime - timeMs) / recTime;
        timeBonus = static_cast<int>(ratio * kMaxTimeBonus);
        timeBonus = std::clamp(timeBonus, 0, kMaxTimeBonus);
    }

    int subtotal = floorScore + diskBonus + timeBonus;

    // Mode multiplier
    double multiplier = (mode == "challenge") ? 1.5 : 1.0;

    return static_cast<int>(std::round(subtotal * multiplier));
}

int ScoreCalculator::timeLimitSeconds(int disks)
{
    if (disks < 3 || disks > 7)
        return 0;
    return kTimeLimits[disks];
}

int ScoreCalculator::referenceTimeMs(int disks)
{
    if (disks < 3 || disks > 7)
        return 0;
    return kReferenceTimes[disks];
}

int ScoreCalculator::recommendedTimeMs(int disks)
{
    // recommended = reference * 1.2
    return static_cast<int>(referenceTimeMs(disks) * 1.2);
}
