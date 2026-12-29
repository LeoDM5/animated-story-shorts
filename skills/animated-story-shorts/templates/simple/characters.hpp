// characters.hpp : who appears and what they do. One function per scene. Characters are 2D drawings inside the 3D world.
#pragma once
#include "historia.hpp"
// Ator(name in the cast, path, gestures, expressions, first frame, last frame, options)
//   path:        V3 to stand still, or {{frame, {x, y}}, ...} to walk
//   gestures:    {frame, G()...}   E and D = left and right hand (out, height; negative goes up)   r = where the body turns, in degrees (0 = camera)
//               inc = leans sideways   ag = crouches   pula = jumps   cab = tilts the head   ramp = frames the gesture takes
//   expressions: {frame, "name"}   hard switch, with a small bounce
//   olhar:       {frame, point in the world or nullptr}   where they look: the eyes go first, then the head
inline void cena_A(Quadro& Q, int q) {
  static const Ator farmer("fazend", V3(0, .5, 0),
      {{0, G().E(-.42, .90).D(.42, .90).r(10)}, {18, G().E(-.62, -.35).D(.62, -.35).inc(-3)}, {34, G().E(-.50, .30).D(.70, -.55).cab(5)},
       {62, G().D(.86, -.20).r(-24).inc(4)}, {84, G().E(-.72, -.50).D(.72, -.50).pula(.14).ramp(4)}, {90, G().pula(0).ag(.12)}, {108, G().E(-.42, .60).D(.42, .60).ag(0)}},
      {{0, "neutral"}, {12, "shocked"}, {34, "talk"}, {62, "wow"}, {84, "yell"}, {108, "doubt"}}, 0, 140,
      Op().U(.64).sem(2).olhar({{0, nullptr}, {58, V3(2.4, 5, 1.6)}, {82, nullptr}}));
  pinta(Q, q, farmer);
  exclama(Q, q, {.55, .5, 2.05}, 12);                                              // exclamation mark that pops up
}
/// laughing: up and down, leaning from side to side
inline Gestos laughing(int q0, Gestos g) { for (int i = 0; i < 9; i++) g[q0 + i * 9] = G().E(-.40, .15).D(.40, .15).ag(i % 2 ? .16 : .02).inc(i % 2 ? 5 : -5).ramp(5); return g; }
inline void cena_B(Quadro& Q, int q) {
  const V3 behind{.15, 4.2, 1.6};
  static const Ator a("riso2", V3(-.72, .7, 0), laughing(138, {{131, G().r(20)}, {226, G().E(-.42, .8).D(.42, .8).ag(0).inc(0).r(160)}}),
      {{131, "happy"}, {214, "doubt"}, {232, "shocked"}}, 131, 269, Op().U(.62).sem(3).olhar({{131, nullptr}, {222, behind}}));
  static const Ator b("riso3", V3(.92, .8, 0), laughing(142, {{131, G().r(-20)}, {230, G().E(-.42, .8).D(.42, .8).ag(0).inc(0).r(-160)}}),
      {{131, "happy"}, {218, "doubt"}, {236, "scared"}}, 131, 269, Op().U(.62).sem(5).olhar({{131, nullptr}, {226, behind}}));
  static const Emu emu(V3(.15, 4.0, 0), {{131, G().cab(0, .3).inc(10)}, {200, G().cab(0, 0).inc(0)}, {224, G().cab(-.05, -.16).inc(-6)}},
      {{131, CaraEmu().pu(.022)}, {222, CaraEmu().olho("feliz")}}, 131, 269, OpEmu().U(.70).dir(-1).sem(2));
  pinta(Q, q, emu, a, b);
  exclama(Q, q, {.15, 4.0, 2.9}, 222, "?", "#FFD23E", 1.2, 40);
  titulo(Q, q, 142, 176, "HA HA!", V3(0, .7, 2.25), 130, "#FFFFFF");
}
