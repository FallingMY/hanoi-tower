# GLSL Background Shader — Pixel Art Animated Background

## Overview

A real-time animated background inspired by Balatro's fractal-noise +
turbulent-displacement + gradient-map aesthetic, but rendered in a
pixel-art style (low-resolution render target scaled up with nearest-neighbor).

Rendered via QOpenGLWidget with a fullscreen quad shader.

## Architecture

```
PixelBackground (QOpenGLWidget)
├── initializeGL():
│   - Compile vertex + fragment shader
│   - Create VAO, VBO for fullscreen quad
│   - Get uniform locations
│   - Set initial time = 0
│
├── paintGL():
│   - Update time uniform
│   - Bind shader → set uniforms (time, speed, palette, resolution)
│   - Draw fullscreen quad
│   - Request update() for next frame (continuous rendering)
│
└── resizeGL(w, h):
    - Update resolution uniform
    - Recalculate render scale factor
```

## Render Pipeline (Fragment Shader)

1. **Low-res render target**: Shader operates on a virtual 160×90 resolution
   (or calculated as real_res / pixelScale). This creates the pixel-art look
   without needing a separate FBO — just divide UVs by pixelScale in the shader.

2. **Fractal Brownian Motion (fBM)**: 4-6 octaves of simplex noise layered
   at decreasing amplitude + increasing frequency.

3. **Turbulent Displacement**: Use fBM output to displace UV coordinates
   (vector field distortion), creating the organic "swirling" effect.

4. **Color Ramp**: Map final noise value [0,1] through a palette texture
   (1D lookup texture with 4-6 color stops) or via mix() chain.

5. **Posterization**: Quantize output to limited color levels (4-6 per channel)
   for pixel-art style banding.

## Shader Code Design

### Vertex Shader

```glsl
#version 120
attribute vec2 position;
varying vec2 vUv;
void main() {
    vUv = position * 0.5 + 0.5;
    gl_Position = vec4(position, 0.0, 1.0);
}
```

### Fragment Shader

```glsl
#version 120

uniform float uTime;
uniform vec2  uResolution;
uniform float uSpeed;      // animation speed multiplier (0.5-3.0)
uniform float uPixelScale; // pixelation factor (e.g. 6 = 160x90 on 960x540)

varying vec2 vUv;

// --- Simplex noise functions (GLSL implementation) ---
// (std 3D simplex noise — ~80 lines, omitted here for doc brevity)
// Source: Ashima Arts simplex noise

float fbm(vec2 p, int octaves) {
    float value = 0.0;
    float amplitude = 0.5;
    float frequency = 1.0;
    for (int i = 0; i < 6; i++) {
        if (i >= octaves) break;
        value += amplitude * snoise(vec3(p * frequency, uTime * 0.3 * uSpeed));
        amplitude *= 0.5;
        frequency *= 2.0;
    }
    return value;
}

vec3 palette(float t) {
    // Palette: dark navy (#1a1a2e) → deep blue (#16213e) → magenta (#0f3460) → accent pink (#e94560)
    vec3 c1 = vec3(0.102, 0.102, 0.180); // #1a1a2e
    vec3 c2 = vec3(0.086, 0.129, 0.243); // #16213e
    vec3 c3 = vec3(0.059, 0.204, 0.376); // #0f3460
    vec3 c4 = vec3(0.914, 0.271, 0.376); // #e94560

    // Gradient map
    vec3 color;
    if (t < 0.33)
        color = mix(c1, c2, t / 0.33);
    else if (t < 0.66)
        color = mix(c2, c3, (t - 0.33) / 0.33);
    else
        color = mix(c3, c4, (t - 0.66) / 0.34);
    return color;
}

void main() {
    // Step 1: Pixelate
    vec2 uv = floor(vUv * uResolution / uPixelScale) * uPixelScale / uResolution;

    // Step 2: Displacement — use fbm to distort UVs
    float displ = fbm(uv * 1.5, 4) * 0.15;
    vec2 distortedUv = uv + displ;

    // Step 3: Noise value at distorted position
    float n = fbm(distortedUv * 2.0, 5);

    // Step 4: Apply color ramp
    vec3 color = palette(n);

    // Step 5: Posterize (6 levels per channel)
    color = floor(color * 6.0) / 6.0;

    gl_FragColor = vec4(color, 1.0);
}
```

## Color Palette Sets

The shader supports multiple palette sets selectable from C++:

| Set    | Colors                                         | Mood        |
|--------|------------------------------------------------|-------------|
| Default| #1a1a2e → #16213e → #0f3460 → #e94560        | Dark cyber  |
| Ocean  | #0a1628 → #0d2b45 → #1a5b7a → #3dd6d0        | Deep sea    |
| Sunset | #1a0a2e → #3d1a5e → #8b2f5e → #e9a845        | Warm glow   |

The active palette is passed as a uniform (4 vec3 values).

## Performance

- Render target: 160×90 effective pixels (pixelScale = ~6 on a 960×540 window)
- 5 octaves of 3D simplex noise → ~60fps on integrated GPU
- No branching in main loop (early termination via conditional assignment)
- Single fullscreen quad → minimal vertex overhead
- QOpenGLWidget auto-repaints only when `update()` is called; use continuous
  rendering timer (16ms interval) for 60fps background animation

## Color/Accent Speed Events

Shader uniforms that can be toggled from C++:

| Uniform | Effect |
|---------|--------|
| uSpeed  | Animation speed (match UI animation speed setting) |
| uAccent | 0=normal, 1=accent flash (e.g. on victory — palette shifts warmer for 2s) |
| uPulse  | 0→1 pulse value for timed events (win, invalid move) |

Victory event: set uAccent=1, lerp palette toward warmer colors over 1.5s
Invalid move: brief red flash via uPulse
Menu idle: slow, calm animation (uSpeed=0.5)
