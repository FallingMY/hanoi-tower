# UI Specification — Hanoi Tower

## Global Theme

- **Style**: Pixel-art, retro game aesthetic
- **Font**: Ark Pixel 12px Proportional (zh_cn variant for Chinese UI)
- **Background**: GLSL animated fractal noise + displacement + color ramp
  (fullscreen, behind all UI elements)
- **Color Palette**: Dark base (#1a1a2e → #16213e), accent colors for
  interactive elements (#e94560 pink, #0f3460 blue, #16c79a green)

## Screen 1: Start Screen

```
┌──────────────────────────────────────────┐
│  ┌──────┐          ┌──────────────────┐  │
│  │      │          │  开始游戏         │  │
│  │ LOGO │          │                  │  │
│  │ SVG  │          │  排行榜           │  │
│  │      │          │                  │  │
│  │      │          │  设置             │  │
│  └──────┘          │                  │  │
│   left side          └──────────────────┘  │
│                     right side             │
└──────────────────────────────────────────┘
```

### Layout
- Window: fixed 900×600, non-resizable
- Left half (x: 0-400): Logo centered vertically
- Right half (x: 450-850): Button stack, centered vertically
- Logo: SVG image loaded as QPixmap, ~240×180
- Buttons: 3 vertically stacked, 200×50 each, 16px gap

### Buttons
1. "开始游戏" → transitions to GameScreen (mode select state)
2. "排行榜" → transitions to LeaderboardScreen
3. "设置" → transitions to SettingsScreen

### Entrance Animation
- On screen show:
  - Logo slides in from left edge to final position (0.5s, easeOutCubic)
  - Buttons slide in from right edge with 0.1s stagger (each 0.4s, easeOutCubic)

### Exit Animation (when navigating to sub-page)
- Logo slides out to left edge (0.4s, easeInCubic)
- Buttons slide out to right edge with 0.1s stagger (each 0.3s, easeInCubic)
- New screen's content fades in (0.3s) after exit completes

## Screen 2: Game Screen — Mode Select

Before the game starts, a mode selection dialog overlays the game area:

```
┌──────────────────────────────────────────┐
│                                          │
│          ┌────────────────────┐          │
│          │  选择模式           │          │
│          │                    │          │
│          │  [自由模式]         │          │
│          │  盘数: ███ 3 ███   │          │
│          │  [随机]            │          │
│          │                    │          │
│          │  [挑战模式]         │          │
│          │  盘数: (auto)      │          │
│          │                    │          │
│          │  [演示模式]         │          │
│          │  盘数: ███ 5 ███   │          │
│          │  [随机]            │          │
│          │                    │          │
│          │  [开始游戏]         │          │
│          └────────────────────┘          │
│                                          │
└──────────────────────────────────────────┘
```

### Mode Select Panel
- Semi-transparent dark overlay (rgba(0,0,0,0.7))
- Centered panel, ~320×400
- Three mode cards stacked vertically
- Each mode card: 280×80, click to select (highlighted when active)
- Free mode: shows disk count stepper (SpinBox overlay) + "随机" button
- Challenge mode: shows auto disk count, cannot change
- Demo mode: shows disk count stepper + "随机" button
- "开始游戏" button at bottom, enabled when a mode is selected

## Screen 2b: Game Screen — Playing

```
┌──────────────────────────────────────────┐
│ [< 退出]          步数: 0  时间: 00:00  │
│                                          │
│        ┌──────┬──────┬──────┐            │
│        │      │      │      │            │
│        │  ██  │      │      │            │
│        │ ████ │      │      │            │
│        │██████│      │      │            │
│        ├──────┼──────┼──────┤            │
│        │  A   │  B   │  C   │            │
│        └──────┴──────┴──────┘            │
│                                          │
│       [重置]  [自动演示]                  │
│       自由模式 · 3盘                      │
└──────────────────────────────────────────┘
```

### Layout
- Top bar (h: 40px): exit button (left), moves + timer (right)
- Game area (remaining space): 3 pegs, disks centered
- Bottom bar (h: 50px): status text, action buttons

### Exit Button
- Text: "← 退出" styled as pixel-art button
- Click → PauseOverlay (blur screen + show menu)

### Game Area (TowerWidget)
- 3 pegs evenly spaced horizontally (at 25%, 50%, 75% of area width)
- Each peg: vertical line from base up, disk stack below
- Base: horizontal line connecting all 3 pegs
- Disks: rounded rectangles, width proportional to disk size
  - Size i (1-indexed): width = minWidth + i * step
  - Colors: palette cycling (red→orange→yellow→green→blue→purple)
- Selected disk: "lifted" 20px above its peg
- Arrow indicator: arc from selected peg to target peg
  - Green arc when move is valid
  - Red arc when move is invalid (larger disk on smaller target)
- Invalid move animation: disk shake + brief red flash

### Keyboard Selection
- Left/Right arrows: cycle selected peg (A ↔ B ↔ C)
- Space: confirm current selection
- If no disk is selected → Space selects top disk of current peg
- If a disk is selected → Space moves it to the current target peg

## Screen 3: Score Result Screen

```
┌──────────────────────────────────────────┐
│                                          │
│        ┌────────────────────┐            │
│        │   恭喜通关！        │            │
│        │                    │            │
│        │   得分: 2840       │            │
│        │                    │            │
│        │   盘数: 5          │            │
│        │   步数: 31/31      │            │
│        │   用时: 00:45      │            │
│        │                    │            │
│        │   [再来一次]       │            │
│        │   [返回标题]       │            │
│        └────────────────────┘            │
│                                          │
└──────────────────────────────────────────┘
```

- Semi-transparent overlay + centered panel
- Shows score with animation (counter ticking up from 0)
- Shows detailed stats
- If challenge mode failed: show "挑战失败" with different color (red)
  and only [再来一次] [返回标题] buttons

## Screen 4: Leaderboard Screen

```
┌──────────────────────────────────────────┐
│ [← 返回]       排行榜                    │
│                                          │
│  [自由模式] [挑战模式]                    │
│                                          │
│  ┌────────────────────────────────────┐  │
│  │ # │ 盘数 │ 步数 │ 时间   │ 得分   │  │
│  ├────────────────────────────────────┤  │
│  │ 1 │  7   │ 127  │ 03:21 │ 4850   │  │
│  │ 2 │  5   │ 31   │ 00:45 │ 2840   │  │
│  │ 3 │  5   │ 35   │ 01:12 │ 2100   │  │
│  └────────────────────────────────────┘  │
│                                          │
│                   (共 3 条记录)           │
└──────────────────────────────────────────┘
```

- Tab/toggle to switch between Free and Challenge leaderboards
- Table: Rank, Disks, Moves, Time, Score
- Highlight current player's entry
- Empty state message if no records

## Screen 5: Settings Screen

```
┌──────────────────────────────────────────┐
│ [← 返回]       设置                      │
│                                          │
│  动画速度                                │
│  [1x] [1.5x] [2x] [3x] [5x]            │
│                                          │
│  当前: 2x                                │
└──────────────────────────────────────────┘
```

- Clean, minimal
- Animation speed radio/segmented buttons
- Setting persists via QSettings

## PauseOverlay

```
┌──────────────────────────────────────────┐
│                                          │
│          (screen is blurred)              │
│                                          │
│          ┌──────────────────┐            │
│          │   [继续游戏]     │            │
│          │                  │            │
│          │   [重新开始]     │            │
│          │                  │            │
│          │   [退出游戏]     │            │
│          └──────────────────┘            │
│                                          │
└──────────────────────────────────────────┘
```

- QGraphicsBlurEffect applied to GameScreen behind
- Three vertically stacked buttons
- "重新开始" and "退出游戏" use ConfirmButton (tap-once → "确认?" → tap-again → execute)
- Escape also closes the overlay

## Color Palette

```
Background base:    #1a1a2e
Background alt:     #16213e
Accent primary:     #e94560 (pink/red)
Accent secondary:   #0f3460 (blue)
Accent success:     #16c79a (green)
Text primary:       #ffffff
Text secondary:     #a0a0b0
Text accent:        #e94560
Disk colors:        #e94560, #e97c45, #e9b845, #9ae945, #45e9b8, #457be9, #b845e9
Peg color:          #e0d8c0 (light wood)
Base color:         #c0b8a0 (dark wood)
```

## Font Scaling

Since Ark Pixel is a 12px bitmap font, all UI measurements should be
multiples of 12 for pixel-perfect alignment:
- Button text: 12px
- Labels/headers: can scale to 24px via QFont::setPixelSize(24)
- Body text: 12px
- UI spacing: 12px, 24px, 36px increments
