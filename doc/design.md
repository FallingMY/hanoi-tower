# Hanoi Tower — Architecture Design Document

## Overview

A pixel-art styled Hanoi Tower puzzle game built with Qt 5.15 (Widgets + OpenGL).
Features three game modes, animated UI transitions, GLSL-driven animated
background, scoring system, persistent leaderboard, and dual-input (mouse + keyboard).

## Technology Stack

| Component | Choice | Rationale |
|-----------|--------|-----------|
| UI Framework | Qt 5.15 Widgets | Available in environment, mature, sufficient for 2D game |
| Build System | CMake 3.16+ | Cross-platform, modern, preferred over qmake |
| Rendering | QPainter (game area) + QOpenGLWidget (background) | Game HUD needs precise pixel control; background benefits from GPU shader |
| Font | Ark Pixel 12px Proportional | Pixel-art aesthetic, Chinese + Latin support |
| Storage | JSON + XOR obfuscation | Simple, human-debuggable with key, tamper-resistant |
| Animation | QPropertyAnimation + QVariantAnimation | Built-in, ease curves, parallel animation groups |
| Shader | GLSL ES 1.0 (compat with QOpenGLWidget) | Animated fractal noise + displacement + color ramp |

## Architecture Layers

```
┌─────────────────────────────────────────────────────────┐
│                     App (main.cpp)                       │
│  - QApplication setup                                    │
│  - Font loading                                          │
│  - Window creation                                       │
│  - ScreenManager initialization                          │
├─────────────────────────────────────────────────────────┤
│                   ScreenManager                          │
│  - QStackedWidget managing all screens                   │
│  - Transition orchestration (parallel animations)        │
│  - Animation speed multiplier (from Settings)            │
├──────────┬──────────┬──────────┬──────────┬─────────────┤
│  Start   │  Game    │ Score    │ Leader-  │  Settings   │
│  Screen  │  Screen  │ Result   │ board    │  Screen     │
│          │          │ Screen   │ Screen   │             │
├──────────┴──────────┴──────────┴──────────┴─────────────┤
│                    Shared Widgets                        │
│  - AnimatedButton (hover/click feedback + entrance)      │
│  - PixelBackground (QOpenGLWidget, fullscreen shader)    │
│  - ConfirmButton (tap-to-confirm UX)                     │
│  - PauseOverlay (blur + resume/retry/quit)               │
├─────────────────────────────────────────────────────────┤
│                      Game Engine                         │
│  - HanoiEngine: pure game logic (pegs, disks, moves)     │
│  - AutoSolver: recursive solution with step iterator     │
│  - MoveValidator: legality check rules                   │
│  - ScoreCalculator: score computation                    │
├─────────────────────────────────────────────────────────┤
│                    Data Layer                            │
│  - LeaderboardDAO: JSON read/write + XOR                 │
│  - LeaderboardEntry data struct                          │
│  - SettingsStore: QSettings wrapper                      │
└─────────────────────────────────────────────────────────┘
```

## Class Hierarchy

```
App (main.cpp)
├── MainWindow (QMainWindow)
│   ├── PixelBackground (QOpenGLWidget) — fullscreen layer
│   └── ScreenManager (QStackedWidget)
│       ├── StartScreen (QWidget)
│       ├── GameScreen (QWidget)
│       │   ├── TowerWidget (QWidget) — custom paint
│       │   └── HUD overlay (QWidget) — score, timer, controls
│       ├── ScoreResultScreen (QWidget)
│       ├── LeaderboardScreen (QWidget)
│       └── SettingsScreen (QWidget)

Data structures:
  HanoiEngine {
    std::array<std::vector<int>, 3> pegs;  // disk sizes per peg
    int diskCount;
    int moves;
    enum State { Playing, Won, Lost };
    struct Move { int from, to; };
  }

  LeaderboardEntry {
    QString name;
    int disks;
    int moves;
    int optimalMoves;
    int timeMs;
    int score;
    QString mode;   // "free" | "challenge"
    QDateTime date;
  }
```

## Screen Navigation

```
                    ┌──────────┐
                    │  Start   │
                    └────┬─────┘
              ┌──────────┼──────────┐
              ▼          ▼          ▼
         ┌────────┐ ┌────────┐ ┌────────┐
         │  Game  │ │Leader  │ │Settings│
         └───┬────┘ └────────┘ └────────┘
    ┌────────┴────────┐
    ▼                 ▼
┌──────────┐   ┌──────────┐
│  Score   │   │   Pause  │
│  Result  │   │  Overlay │
└────┬─────┘   └──────────┘
     │ (back to Start)
     ▼
┌──────────┐
│  Start   │
└──────────┘
```

## Input Handling

| Input | Action |
|-------|--------|
| Mouse click on peg | Select peg → if top disk selected, lift it; if other peg targeted, try move |
| Left/Right arrows | Cycle selection among pegs A-B-C |
| Space | Confirm move (when a peg+disk is selected) |
| Escape | Open pause overlay (in-game) |

## Build Configuration

```cmake
cmake_minimum_required(VERSION 3.16)
project(HanoiTower LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt5 REQUIRED COMPONENTS Widgets OpenGL Gui)

# Resources file: .qrc bundling fonts, shaders
qt5_add_resources(RESOURCES resources/resources.qrc)

add_executable(hanoi-tower ${SOURCES} ${HEADERS} ${RESOURCES})
target_link_libraries(hanoi-tower Qt5::Widgets Qt5::OpenGL Qt5::Gui)
```
