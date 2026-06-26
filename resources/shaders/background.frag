#version 120

uniform float uTime;
uniform vec2  uResolution;
uniform float uSpeed;
uniform float uPixelScale;
uniform int   uPaletteSet;

varying vec2 vUv;

// --- Simplex noise (3D) by Ashima Arts ---
vec3 mod289(vec3 x) { return x - floor(x * (1.0 / 289.0)) * 289.0; }
vec4 mod289(vec4 x) { return x - floor(x * (1.0 / 289.0)) * 289.0; }
vec4 permute(vec4 x) { return mod289(((x*34.0)+10.0)*x); }
vec4 taylorInvSqrt(vec4 r) { return 1.79284291400159 - 0.85373472095314 * r; }

float snoise(vec3 v) {
    const vec2 C = vec2(1.0/6.0, 1.0/3.0);
    const vec4 D = vec4(0.0, 0.5, 1.0, 2.0);

    vec3 i  = floor(v + dot(v, C.yyy));
    vec3 x0 = v - i + dot(i, C.xxx);

    vec3 g = step(x0.yzx, x0.xyz);
    vec3 l = 1.0 - g;
    vec3 i1 = min(g.xyz, l.zxy);
    vec3 i2 = max(g.xyz, l.zxy);

    vec3 x1 = x0 - i1 + C.xxx;
    vec3 x2 = x0 - i2 + C.yyy;
    vec3 x3 = x0 - D.yyy;

    i = mod289(i);
    vec4 p = permute( permute( permute(
        i.z + vec4(0.0, i1.z, i2.z, 1.0))
      + i.y + vec4(0.0, i1.y, i2.y, 1.0))
      + i.x + vec4(0.0, i1.x, i2.x, 1.0));

    float n_ = 0.142857142857;
    vec3 ns = n_ * D.wyz - D.xzx;

    vec4 j = p - 49.0 * floor(p * ns.z * ns.z);
    vec4 x_ = floor(j * ns.z);
    vec4 y_ = floor(j - 7.0 * x_);

    vec4 x = x_ * ns.x + ns.yyyy;
    vec4 y = y_ * ns.x + ns.yyyy;
    vec4 h = 1.0 - abs(x) - abs(y);

    vec4 b0 = vec4(x.xy, y.xy);
    vec4 b1 = vec4(x.zw, y.zw);

    vec4 s0 = floor(b0)*2.0 + 1.0;
    vec4 s1 = floor(b1)*2.0 + 1.0;
    vec4 sh = -step(h, vec4(0.0));

    vec4 a0 = b0.xzyw + s0.xzyw*sh.xxyy;
    vec4 a1 = b1.xzyw + s1.xzyw*sh.zzww;

    vec3 p0 = vec3(a0.xy, h.x);
    vec3 p1 = vec3(a0.zw, h.y);
    vec3 p2 = vec3(a1.xy, h.z);
    vec3 p3 = vec3(a1.zw, h.w);

    vec4 norm = taylorInvSqrt(vec4(dot(p0,p0), dot(p1,p1), dot(p2,p2), dot(p3,p3)));
    p0 *= norm.x;
    p1 *= norm.y;
    p2 *= norm.z;
    p3 *= norm.w;

    vec4 m = max(0.6 - vec4(dot(x0,x0), dot(x1,x1), dot(x2,x2), dot(x3,x3)), 0.0);
    m = m * m;
    return 42.0 * dot(m*m, vec4(dot(p0,x0), dot(p1,x1), dot(p2,x2), dot(p3,x3)));
}

// --- Fractal Brownian Motion ---
float fbm(vec2 p, int octaves) {
    float value = 0.0;
    float amp = 0.5;
    float freq = 1.0;
    for (int i = 0; i < 6; i++) {
        if (i >= octaves) break;
        value += amp * snoise(vec3(p * freq, uTime * 0.3 * uSpeed));
        amp *= 0.5;
        freq *= 2.0;
    }
    return value * 0.5 + 0.5;
}

vec3 palette(float t, int set) {
    vec3 c1, c2, c3, c4;
    if (set == 0) {
        // Radial gradient inspired: base #1e3a8a, mid #3a7bd5, bright #00d2ff
        c1 = vec3(0.118, 0.227, 0.541);  // #1e3a8a
        c2 = vec3(0.227, 0.482, 0.835);  // #3a7bd5
        c3 = vec3(0.000, 0.824, 1.000);  // #00d2ff
        c4 = vec3(0.000, 0.824, 1.000);  // #00d2ff
    } else if (set == 1) {
        c1 = vec3(0.039, 0.086, 0.157);
        c2 = vec3(0.051, 0.169, 0.271);
        c3 = vec3(0.102, 0.357, 0.478);
        c4 = vec3(0.239, 0.839, 0.816);
    } else {
        c1 = vec3(0.102, 0.039, 0.180);
        c2 = vec3(0.239, 0.102, 0.369);
        c3 = vec3(0.545, 0.184, 0.369);
        c4 = vec3(0.914, 0.659, 0.271);
    }

    if (t < 0.33)
        return mix(c1, c2, t / 0.33);
    else if (t < 0.66)
        return mix(c2, c3, (t - 0.33) / 0.33);
    else
        return mix(c3, c4, (t - 0.66) / 0.34);
}

void main() {
    vec2 uv = floor(vUv * uResolution / uPixelScale) * uPixelScale / uResolution;

    // Turbulent displacement — 2D vector field for organic swirl
    vec2 displ = vec2(
        fbm(uv * 1.5 + vec2(0.0, 0.0), 4),
        fbm(uv * 1.5 + vec2(100.0, 100.0), 4)
    ) * 0.35;
    vec2 distorted = uv + displ;

    float n = fbm(distorted * 2.0, 5);
    vec3 color = palette(n, uPaletteSet);
    color = floor(color * 6.0) / 6.0;

    gl_FragColor = vec4(color, 1.0);
}
