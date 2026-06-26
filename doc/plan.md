# Implementation Plan — Hanoi Tower

> **Project**: `~/agent-workspace/projects/hanoi-tower/`
> **Language**: C++17
> **Framework**: Qt 5.15 (Widgets + OpenGL)
> **Build**: CMake

## Task Breakdown

### Task 1: CMake Project Scaffold

**Files**: CMakeLists.txt, resources/resources.qrc

Set up the build system with Qt5 Widgets + OpenGL, AUTOMOC, AUTORCC,
and embed resources (fonts, shaders).

### Task 2: Core Engine — HanoiEngine

**Files**: src/game/HanoiEngine.h, src/game/HanoiEngine.cpp

Pure game logic, zero UI dependency:
- `std::array<std::vector<int>, 3> m_pegs` — peg A, B, C
- `void reset(int diskCount)` — place all disks on peg 0
- `bool canMove(int from, int to)` — size check
- `void move(int from, int to)` — execute move (assert valid)
- `bool isWon()` — all disks on peg 2
- `int topDisk(int peg)` — return size or 0 if empty
- `int diskCount(int peg)` — count disks on peg
- `int moves()` — move counter
- `enum class State { Playing, Won, Lost }`

### Task 3: AutoSolver

**Files**: src/game/AutoSolver.h, src/game/AutoSolver.cpp

Recursive Hanoi solver that produces a sequence of moves:
- `QVector<QPair<int,int>> solve(int n, int from, int to, int aux)`
- Returns list of (from, to) pairs
- AutoSolver itself is an iterator-like class:
  `bool hasNext()`, `QPair<int,int> next()`
- Allows step-by-step playback for demo mode

### Task 4: ScoreCalculator

**Files**: src/game/ScoreCalculator.h, src/game/ScoreCalculator.cpp

- `static int calculate(int disks, int moves, int timeMs, QString mode)`
- Reference time table lookup
- Mode multiplier

### Task 5: SettingsStore

**Files**: src/data/SettingsStore.h, src/data/SettingsStore.cpp

- Singleton wrapping QSettings
- `double animationSpeed()` → returns multiplier (1.0, 1.5, 2.0, 3.0, 5.0)
- `void setAnimationSpeed(double)`
- Default: 2.0

### Task 6: LeaderboardDAO + Storage

**Files**: src/data/LeaderboardDAO.h, src/data/LeaderboardDAO.cpp

- Load/save encrypted JSON
- XOR cipher implementation
- Sort by score/disk count
- Add entry, get top N

### Task 7: PixelBackground (QOpenGLWidget)

**Files**: src/shaders/PixelBackground.h, src/shaders/PixelBackground.cpp
**Shaders**: resources/shaders/background.vert, resources/shaders/background.frag

- Fullscreen QOpenGLWidget as bottom-most widget
- fbm simplex noise shader
- Pixelation (low-res render)
- Color palette sets
- Uniform control from C++ (speed, accent, pulse)
- Continuous 60fps update

### Task 8: AnimationManager

**Files**: src/widgets/AnimationManager.h, src/widgets/AnimationManager.cpp

- Singleton managing speed multiplier
- `int adjustedDuration(int baseMs)`
- Helper: animate position, opacity, scale
- Staggered parallel animation groups

### Task 9: Shared Widgets

**Files**:
- src/widgets/AnimatedButton.h / .cpp — Pixel-art button with hover/click animations
- src/widgets/ConfirmButton.h / .cpp — Two-stage confirm button
- src/widgets/AnimatedStackedWidget.h / .cpp — QStackedWidget with slide/fade transitions

### Task 10: Start Screen

**Files**: src/screens/StartScreen.h, src/screens/StartScreen.cpp

- Logo display (SVG → QPixmap)
- Three buttons with entrance/exit animation
- Signal: startGame(), showLeaderboard(), showSettings()

### Task 11: Game Screen — Mode Select + Gameplay

**Files**: src/screens/GameScreen.h, src/screens/GameScreen.cpp
**Files**: src/game/TowerWidget.h, src/game/TowerWidget.cpp
**Files**: src/game/ArcArrow.h, src/game/ArcArrow.cpp

Mode Select:
- Semi-transparent overlay panel
- Three mode cards (free/challenge/demo)
- Disk count stepper (SpinBox) + random button
- Validate selections

Gameplay (TowerWidget):
- paintEvent: draw 3 pegs, disks, base, labels
- Mouse press: detect which peg clicked → trigger selection/move
- Key events: left/right/space
- Disk lift animation
- Arc arrow from selected peg to target
- Invalid move indication (red arrow, shake)
- Timer display (QLCDNumber-like pixel text)
- Move counter
- Pause button (top-left)

Demo mode:
- Start auto-solver on "开始"
- Step through moves with animation speed
- Space / click to pause demo
- Can exit demo to return to mode select

### Task 12: Score Result Screen

**Files**: src/screens/ScoreResultScreen.h, src/screens/ScoreResultScreen.cpp

- Overlay panel showing score, stats
- Score counter animation (0→final)
- Win/lose variants
- Continue / retry / back to title buttons

### Task 13: Leaderboard Screen

**Files**: src/screens/LeaderboardScreen.h, src/screens/LeaderboardScreen.cpp

- Tab toggle: Free | Challenge
- Table display (QTableWidget styled pixel-art)
- Pagination / scrolling
- Back button

### Task 14: Settings Screen

**Files**: src/screens/SettingsScreen.h, src/screens/SettingsScreen.cpp

- Animation speed segmented buttons
- Persist to SettingsStore
- Back button

### Task 15: PauseOverlay

**Files**: src/widgets/PauseOverlay.h, src/widgets/PauseOverlay.cpp

- QGraphicsBlurEffect on parent
- Semi-transparent overlay
- Buttons: Continue, Restart (confirm), Quit (confirm)
- Escape toggle

### Task 16: MainWindow + ScreenManager + App Entry

**Files**: src/MainWindow.h, src/MainWindow.cpp
**Files**: src/ScreenManager.h, src/ScreenManager.cpp
**Files**: main.cpp

- MainWindow: fullscreen flag? or fixed 900×600
- ScreenManager: QStackedWidget wrapper with transition animation
- App: load font, create window, show start screen
- Wire all signals/slots between screens

### Task 17: Resources & Polish

- SVG logo
- QSS stylesheet for pixel-art look on standard widgets
- Final integration testing
- README.md with build instructions

## Implementation Order

```
Phase 1 — Foundation (Tasks 1-6):
  CMake scaffold → HanoiEngine → AutoSolver → ScoreCalculator
  → SettingsStore → LeaderboardDAO

Phase 2 — Graphics (Tasks 7-9):
  PixelBackground → AnimationManager → Shared widgets

Phase 3 — Screens (Tasks 10-14):
  StartScreen → GameScreen + TowerWidget → ScoreResultScreen
  → LeaderboardScreen → SettingsScreen

Phase 4 — Integration (Tasks 15-17):
  PauseOverlay → MainWindow/ScreenManager → Resources & polish
```

## Build & Run

```bash
cd ~/agent-workspace/projects/hanoi-tower
mkdir -p build && cd build
cmake ..
make -j$(sysctl -n hw.logicalcpu)
./hanoi-tower
```
