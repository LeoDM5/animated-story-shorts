# Continuous movement: the curve in numbers

A guide for Claude (or another AI) to animate a camera and objects without looking robotic. It works for C++, JavaScript, Blender, After Effects or CSS. Translated from the [guide by LABS](https://github.com/paullabs/historias-em-codigo/blob/main/docs/movimento.md).

## The rule

    value(t) = start value + drift × t + sum of each move × curve((t − start) ÷ length)

Each move adds what it changes. So one can start **before** the other ends, and the camera never stops.

1. Nothing moves at constant speed. Every move starts slowly, speeds up and brakes for a long time.
2. The next move starts 0.3 to 1.3 s before the previous one ends. If it starts at the end, speed drops to zero and the picture freezes.
3. The move **arrives** on the important word. Keep the arrival time and only bring the start forward.
4. After the last move, leave a slow drift (3 s or more, small).
5. To check, take the lowest speed between two peaks and divide it by the smaller of the two peaks. Between 10% and 85%, it's continuous. Under 10%, it almost stops.
6. Zoom changes by multiplication: add to the logarithm of the zoom, not to the zoom.

## The curves

| Name | cubic-bezier | Use it for |
|---|---|---|
| **Peak** (default) | 0.825, 0, 0.15, 1 | a camera that changes framing, an object that changes place |
| Soft peak | 0.695, 0, 0.29, 1 | camera push, moves joined together |
| Long brake | 0.35, 0, 0, 1 | an object, a word or a number coming in |
| Late start | 1, 0, 0.75, 1 | leaving the scene |
| Geo | 0.37, 0, 0.33, 0.98 | long drift, background |

**Bounce (spring):** it goes past the target, comes back and settles. Expressions and icons go 8 to 14% past, with 2 or 3 swings; text, 4 to 6%; camera, 3% at most, with 1 swing.

## In C++

```cpp
#include <cmath>
#include <vector>
// time curve, same as cubic-bezier(x1, y1, x2, y2)
float bezier(float x, float x1, float y1, float x2, float y2) {
  if (x <= 0) return 0; if (x >= 1) return 1;
  float a = 0, b = 1;
  for (int i = 0; i < 24; i++) { float u = (a + b) / 2, q = 1 - u; (3*x1*u*q*q + 3*x2*u*u*q + u*u*u < x ? a : b) = u; }
  float u = (a + b) / 2, q = 1 - u; return 3*y1*u*q*q + 3*y2*u*u*q + u*u*u;
}
float peak(float x)      { return bezier(x, .825f, 0, .15f, 1); }
float softPeak(float x) { return bezier(x, .695f, 0, .29f, 1); }
float bounce(float x, float over = .12f, float swings = 2) {
  if (x <= 0) return 0; if (x >= 1) return 1;
  const float c = .42f; if (x < c) { float u = x / c; return (1 + over) * u*u*(3 - 2*u); }
  float u = (x - c) / (1 - c); return 1 + over * std::cos(u * 3.14159f * (swings + .5f)) * std::pow(1 - u, 2.2f);
}
struct Move { float start, length, amount; float (*curve)(float); };
struct Track { float from, drift; std::vector<Move> m;
  float operator()(float t) const { float v = from + drift * t; for (auto& k : m) v += k.amount * k.curve((t - k.start) / k.length); return v; } };

// camera: goes right, moves in before it arrives, and keeps drifting
Track camX   { 0, 4,    { { 0.0f, 2.0f, 300, peak }, { 1.3f, 2.2f, -120, softPeak } } };
Track logZoom{ 0, .01f, { { 1.2f, 1.8f, .45f, peak } } };   // zoom = exp(logZoom(t))
```

## Don't

- Don't use constant speed, or an "ease-out" that already starts at full speed.
- Don't start one move exactly where another ends.
- Don't move two big things in opposite directions at the same time.
- Don't leave the camera still for more than a second.
