# Scoring System — Hanoi Tower

## Formula

```
Score = (FloorScore + DiskBonus + TimeBonus) × ModeMultiplier

FloorScore  = 1000
DiskBonus   = n² × 500          (n = number of disks)
TimeBonus   = max(0, (RecTime - PlayerTime) / RecTime × 2000)

ModeMultiplier:
  Free mode      = 1.0
  Challenge mode = 1.5
```

## Reference Time Table

For TimeBonus calculation, each disk count has a reference expected time:

| n  | ExpectedTime (s) | RecommendedTime (s) = Expected × 1.2 |
|----|------------------|--------------------------------------|
| 3  | 15               | 18                                   |
| 4  | 30               | 36                                   |
| 5  | 60               | 72                                   |
| 6  | 120              | 144                                  |
| 7  | 240              | 288                                  |

Free mode uses RecommendedTime as benchmark.
Challenge mode uses the same RecommendedTime × 0.8 (tighter) as benchmark,
but since challenge mode already has a time limit ≤ this benchmark,
a player who finishes within the time limit will always get a positive TimeBonus.

## Score Examples

### Free Mode, n=3, completed in 10s
```
FloorScore = 1000
DiskBonus  = 9 × 500 = 4500
TimeBonus  = (18-10)/18 × 2000 = 889
Subtotal   = 1000 + 4500 + 889 = 6389
Final      = 6389 × 1.0 = 6389
```

### Free Mode, n=3, completed in 30s (over recommended)
```
FloorScore = 1000
DiskBonus  = 9 × 500 = 4500
TimeBonus  = 0 (exceeded recommended time)
Subtotal   = 1000 + 4500 + 0 = 5500
Final      = 5500 × 1.0 = 5500
```

### Challenge Mode, n=5, completed in 40s
```
FloorScore = 1000
DiskBonus  = 25 × 500 = 12500
TimeBonus  = (72-40)/72 × 2000 = 889
Subtotal   = 1000 + 12500 + 889 = 14389
Final      = 14389 × 1.5 = 21584
```

### Challenge Mode, n=7, completed in 200s
```
FloorScore = 1000
DiskBonus  = 49 × 500 = 24500
TimeBonus  = (288-200)/288 × 2000 = 611
Subtotal   = 1000 + 24500 + 611 = 26111
Final      = 26111 × 1.5 = 39167
```

## Challenge Mode Time Limits

| n  | Time Limit |
|----|------------|
| 3  | 60s        |
| 4  | 90s        |
| 5  | 150s       |
| 6  | 240s       |
| 7  | 360s       |

## Optimal Move Calculation

Optimal moves for n disks = 2ⁿ - 1
Displayed in score result as "步数: actual/optimal"
Not a scoring factor — only informational.

## Disk Count for Challenge Mode

If player's best record has n disks:
  challenge_n ∈ [n, n+2] (random, capped at 7)
Default n = 3 when no record exists.

## Leaderboard Sorting

- **Free mode**: Sort by score descending. Tie-break: fewer moves, then shorter time.
- **Challenge mode**: Sort by highest disk count completed, then score descending.
