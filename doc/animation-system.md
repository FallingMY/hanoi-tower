# Animation System — Hanoi Tower

## Overview

All UI animations use Qt's QPropertyAnimation and QVariantAnimation framework.
AnimationManager is a singleton that applies the speed multiplier from Settings
to all running animations.

## Key Components

### AnimationManager
- Reads `animationSpeed` from SettingsStore (1x, 1.5x, 2x, 3x, 5x)
- Creates QPropertyAnimation with adjusted duration
- Provides convenience methods: `animatePos()`, `animateOpacity()`, `animateMove()`
- Applies global easing curves

### Easing Curve Convention
- Entrance animations: QEasingCurve::OutCubic (overshoot-free, smooth deceleration)
- Exit animations: QEasingCurve::InCubic (smooth acceleration)
- Emphasis animations: QEasingCurve::OutBack (slight overshoot, e.g. score pop-in)
- Menu transitions: QEasingCurve::OutQuart (longer, smoother deceleration)

## Animation Catalog

### 1. Screen Transition — Start Screen Entry/Exit

**Entrance (Start screen appears):**
- Logo: slides from x=-200 → final x, duration=500ms / speed
  - Animate QWidget geometry or use QGraphicsOpacityEffect + pos animation
- Buttons (3): each slides from x=+200 → final x
  - Button 1 delay: 0ms, Button 2 delay: 100ms, Button 3 delay: 200ms
  - Each: duration=400ms / speed
  - Uses QParallelAnimationGroup with staggered start times

**Exit (navigating away from Start):**
- Logo: slides from current x → x=-300, duration=400ms / speed
- Buttons: slide to x=+300 with 100ms stagger, duration=300ms / speed
- After exit complete → show target screen content with fade-in

### 2. Screen Transition — Sub-page Entry/Exit

**Entry (Leaderboard/Settings/ScoreResult appears):**
- Content layer: opacity 0 → 1, duration=300ms / speed
- Optional: slight vertical slide (y=+20 → y=0)

**Exit (going back to Start):**
- Content layer: opacity 1 → 0, duration=200ms / speed
- After fade out → trigger Start screen entrance animation

### 3. Disk Movement (Gameplay)

**Lift animation** (selecting top disk from a peg):
- Disk's visual y coordinate: current_y → current_y - 20
- Duration: 150ms / speed
- Easing: OutCubic

**Drop animation** (cancel selection, return disk to peg):
- y: lifted_y → pole_top_y
- Duration: 100ms / speed
- Easing: InCubic

**Move animation** (selected disk from peg A to peg B):
- Two-phase animation:
  1. Lift: y → peak_y (lifted above pegs + margin), 150ms / speed
  2. Travel + Drop: x → target_x, y → target_pole_top_y, 200ms / speed
- Phase 1 and 2 sequenced via QSequentialAnimationGroup
- Phase 1 easing: OutCubic
- Phase 2 easing: OutCubic (x) + InCubic (y)

### 4. Invalid Move Feedback

- Red flash: QPropertyAnimation on a red overlay rectangle opacity (0→0.4→0)
  over the target peg, duration=300ms / speed
- Disk shake: QPropertyAnimation on x position, oscillate ±3px, 3 cycles,
  duration=400ms / speed, QEasingCurve::SineCurve
- Arrow color change: immediate red → fade back to green over 500ms

### 5. Score Counter Animation (Score Result Screen)

- Score number animates from 0 to final score
- Updates every frame (QVariantAnimation with valueChanged signal)
- Duration: 1.5s / speed (slower speed = longer celebration)
- OutBack easing (overshoot the final value then settle)

### 6. Victory/Win Animation

- Screen flash (white overlay opacity 0→0.3→0): 1s
- "恭喜通关!" text pops in with scale (0→1.1→1.0): 500ms, OutBack
- Particle-like effect: 8-12 small colored squares burst from center
  (random velocity, fade out over 1.5s)
- All parallel in QParallelAnimationGroup

### 7. Challenge Fail Animation

- Screen dims to dark red tint (opacity 0→0.5): 500ms
- "挑战失败" text fades in with slight shake: 600ms
- No particle effects

### 8. Pause Overlay

- Blur effect: QGraphicsBlurEffect blurRadius animated 0→10: 300ms / speed
- Buttons fade in with vertical stagger (y offset +20→0): 250ms each, 100ms stagger
- On resume: reverse (blur 10→0, buttons fade out)

## Speed Multiplier Mapping

| User setting | Duration divisor |
|--------------|------------------|
| 1x           | 1.0 (normal)     |
| 1.5x         | 0.667 (67% time) |
| 2x           | 0.5 (half time)  |
| 3x           | 0.333            |
| 5x           | 0.2 (5x faster)  |

AnimationManager::adjustedDuration(baseMs):
  return baseMs / speedMultiplier;
