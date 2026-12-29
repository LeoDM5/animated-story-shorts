// shots.hpp : 1904 marathon. When, where and how the camera moves.
#pragma once
#include "historia.hpp"
#include "marks.hpp"
#include "places.hpp"
inline double xA(double q) { return 4.6 * (q + 30) / 30; }
inline double xC(double q) { return 4.2 * (q - C0) / 30; }
inline double xE(double q) { return 5.6 * (q - E0) / 30; }
inline double xF(double q) { double t = (q - F0) / 30., a = (BREAKS + 4 - F0) / 30.; return t < a ? 5.0 * (t - a) : 5.0 * .30 * (1 - std::exp(-(t - a) / .30)); }   // the car rolls to a stop on its own
inline double xD(double q) { double t = limita((q - CRAMP) / double(GETIN - CRAMP), 0., 1.); return -10.5 + 8.6 * (1 - std::pow(1 - t, 2.2)); }
constexpr int cB = B0 - 5, cC = C0 - 4, cD = D0 - 5, cE = E0 - 5, cF = F0 - 5, cG = G0 - 5, cH = H0 - 5, cI = I0 - 5, cJ = J0 - 5, cK = K0 - 5;
constexpr int RC = 9;   // scenes overlap during the change
inline Tons tons_jour() { return {.csombra = "#5A3A6E", .esc = "#7A6296", .luz = "#FFF0C8", .ar = {"#CFE0EA", 30, 420, .42}, .florada = .24, .vinheta = .20}; }
inline Tons tons_soir() { Tons t = tons_jour(); t.csombra = "#5A2350"; t.luz = "#FFD08A"; t.ar = {"#FFC49A", 25, 300, .50}; t.amb = {1.f, .94f, .92f}; return t; }
#define SC(X) void lugar_##X(Mundo&); void cena_##X(Quadro&, int);
SC(A) SC(B) SC(C) SC(D) SC(E) SC(F) SC(G) SC(H) SC(I) SC(J) SC(K)
#undef SC
inline vector<Clipe> cenas() {
  const Tons D = tons_jour(), P = tons_soir(); const V3 SP{-.55, .62, -.42};
  return {
      // 1 he seems to be running; the camera pulls back: he is standing in a car
      {.nome = "A", .q0 = 0, .q1 = cB + RC, .cam = {{0, {-.35, -1.66, 2.48}, {-1.05, 0, 2.74}, 1640}, {CARR - 12, {-1.65, -1.70, 2.54}, {-1.05, 0, 2.74}, 1640}, {CARR + 14, {1.3, -5.0, 1.55}, {-.35, 0, 1.45}, 1300}, {cB + RC, {2.6, -4.7, 1.30}, {-.20, 0, 1.42}, 1270}}, .sol = SOL, .tons = D, .segue = [](double q) { return V3(xA(q), 0, 0); }, .fo = {{0, 1.8}, {CARR - 12, 1.9}, {CARR + 12, 5.6}, {cB, 6.2}}, .mundo = lugar_A, .cena = cena_A},
      // 2 the start: 1904, 32 runners, the heat, the empty cup
      {.nome = "B", .q0 = cB - RC, .q1 = cC + RC, .cam = {{cB - RC, {8.6, -5.8, 6.4}, {-1, 1.6, 1.2}, 1080}, {B32 + 8, {6.6, -2.4, 3.6}, {-1.0, .3, .8}, 1150}, {B90 + 4, {4.6, -2.7, .85}, {.9, -.5, 1.30}, 1150}, {BWAT + 4, {3.45, -1.75, 1.45}, {1.0, -.55, 1.22}, 1200}, {cC + RC, {2.9, -2.4, 1.20}, {1.0, -.55, 1.14}, 1250}}, .sol = SOL, .tons = D, .fo = {{cB - RC, 9}, {B32 + 8, 7}, {B90, 4.4}, {BWAT + 4, 2.8}}, .mundo = lugar_B, .cena = cena_B},
      // 3 the car drives by, everybody eats dust
      {.nome = "C", .q0 = cC - RC, .q1 = cD + RC, .cam = {{cC - RC, {5.4, -2.8, .75}, {.7, 0, .95}, 1300}, {DUST - 14, {2.2, -4.4, 1.3}, {-1.0, 0, .85}, 1230}, {DUST + 14, {-2.6, -3.5, 1.30}, {-4.6, -.4, .95}, 1250}, {cD + RC, {-3.4, -2.9, 1.10}, {-4.8, -.7, 1.02}, 1280}}, .sol = SOL, .tons = D, .segue = [](double q) { return V3(xC(q), 0, 0); }, .fo = {{cC - RC, 5}, {DUST, 4.6}, {DUST + 20, 3.6}}, .mundo = lugar_C, .cena = cena_C},
      // 4 mile nine sign, cramps, he gets in the car
      {.nome = "D", .q0 = cD - RC, .q1 = cE + RC, .cam = {{cD - RC, {-.4, -4.0, .80}, {-3.0, -.8, 1.05}, 1280}, {CRAMP, {1.2, -3.9, 1.00}, {-.05, -.8, .92}, 1380}, {QUITS, {.35, -3.7, 1.10}, {-.10, -.9, .88}, 1420}, {GETIN + 4, {-.7, -5.2, 1.4}, {-1.4, 0, 1.0}, 1300}, {cE + RC, {.7, -4.9, 1.8}, {-1.9, 0, 1.25}, 1330}}, .sol = SOL, .tons = D, .treme = {{CRAMP + 6, .016, 6}}, .fo = {{cD - RC, 2.7}, {CRAMP, 3.4}, {GETIN, 5.2}, {cE, 5.6}}, .mundo = lugar_D, .cena = cena_D},
      // 5 eleven miles by car: he waves at the crowd, then at the runners he passes
      {.nome = "E", .q0 = cE - RC, .q1 = cF + RC, .cam = {{cE - RC, {-4.4, -4.5, 1.2}, {-.5, .3, 1.30}, 1330}, {WAVES + 6, {-.6, -4.4, 1.35}, {-.75, .4, 1.42}, 1400}, {RUNP - 4, {3.4, -4.6, 1.7}, {-.3, 0, 1.22}, 1300}, {cF + RC, {4.0, -5.0, 2.2}, {-.9, -.7, .98}, 1350}}, .sol = SOL, .tons = D, .segue = [](double q) { return V3(xE(q), 0, 0); }, .fo = {{cE - RC, 5.6}, {RUNP, 5.2}}, .mundo = lugar_E, .cena = cena_E},
      // 6 the car breaks down, he jumps out and goes on foot
      {.nome = "F", .q0 = cF - RC, .q1 = cG + RC, .cam = {{cF - RC, {4.7, -4.6, 1.1}, {-.8, 0, .98}, 1330}, {BREAKS + 8, {2.9, -5.0, 1.35}, {.9, 0, 1.12}, 1330}, {OUT + 6, {1.0, -5.6, 1.6}, {1.2, -.4, 1.05}, 1330}, {JOGS + 8, {1.0, -5.0, 1.4}, {2.4, -.9, 1.0}, 1330}, {cG + RC, {1.6, -4.8, 2.0}, {5.6, -.8, .95}, 1400}}, .sol = SOL, .tons = D, .treme = {{BREAKS + 3, .05, 9}}, .fo = {{cF - RC, 6}, {BREAKS + 8, 4.0}, {OUT + 6, 5.4}, {cG, 6.4}}, .mundo = lugar_F, .cena = cena_F},
      // 7 the stadium, the tape
      {.nome = "G", .q0 = cG - RC, .q1 = cH + RC, .cam = {{cG - RC, {5.0, 1.9, 2.5}, {-1.0, .9, 1.2}, 1180}, {G0 + 16, {5.8, -1.4, 2.0}, {-.6, .5, 1.35}, 1200}, {FIRSTB + 4, {6.4, -2.0, 1.75}, {2.0, .4, 1.30}, 1330}, {cH + RC, {6.7, -.7, 1.6}, {3.2, .45, 1.32}, 1330}}, .sol = SOL, .tons = D, .fo = {{cG - RC, 6}, {FIRSTB, 5.4}, {cH, 3.8}}, .mundo = lugar_G, .cena = cena_G},
      // 8 the medal, then the shout
      {.nome = "H", .q0 = cH - RC, .q1 = cI + RC, .cam = {{cH - RC, {-3.2, -4.2, 1.2}, {.2, .5, 1.28}, 1330}, {MEDAL + 4, {-.35, -2.6, 1.70}, {.38, .4, 1.55}, 1480}, {SOMEB + 6, {.3, -2.9, 1.9}, {.8, .6, 1.62}, 1350}, {YELLS + 2, {2.5, .4, 1.70}, {3.6, 4.8, 1.75}, 1560}, {cI + RC, {2.8, 1.5, 1.80}, {3.6, 5.0, 1.80}, 1500}}, .sol = SOL, .tons = D, .treme = {{YELLS + 1, .014, 8}}, .fo = {{cH - RC, 5.8}, {MEDAL, 2.9}, {SOMEB + 6, 3.6}, {YELLS + 2, 5.0}, {cI, 4.0}}, .mundo = lugar_H, .cena = cena_H},
      // 9 "it was a joke", then the ban
      {.nome = "I", .q0 = cI - RC, .q1 = cJ + RC, .cam = {{cI - RC, {1.9, -2.7, 1.45}, {.1, .5, 1.75}, 1150}, {JOKE + 10, {-.7, -2.7, 1.85}, {.05, .5, 1.72}, 1180}, {BAN + 6, {-2.0, -3.9, 1.25}, {.3, .5, 1.55}, 1150}, {cJ + RC, {-.6, -5.0, 2.3}, {.2, .5, 1.45}, 1180}}, .sol = SOL, .tons = D, .treme = {{BAN + 11, .05, 9}}, .fo = {{cI - RC, 3.6}, {JOKE + 10, 3.3}, {BAN + 6, 5.0}}, .mundo = lugar_I, .cena = cena_I},
      // 10 the real winner, held up by his helpers
      {.nome = "J", .q0 = cJ - RC, .q1 = cK + RC, .cam = {{cJ - RC, {5.0, -2.7, .85}, {-1.0, .3, 1.15}, 1180}, {BRANDY + 6, {3.0, -3.0, 1.2}, {.2, .2, 1.25}, 1280}, {STRY - 2, {2.0, -2.9, 1.45}, {.75, .1, 1.35}, 1300}, {STRY + 16, {2.55, -3.0, .85}, {1.30, -.5, .50}, 1250}, {cK + RC, {2.0, -2.9, .62}, {1.40, -.8, .36}, 1300}}, .sol = SOL, .tons = D, .fo = {{cJ - RC, 6.2}, {BRANDY + 6, 4.2}, {STRY - 2, 3.0}, {STRY + 14, 2.0}, {cK, 1.8}}, .mundo = lugar_J, .cena = cena_J},
      // 11 Boston, a year later, on foot
      {.nome = "K", .q0 = cK - RC, .q1 = NQ, .cam = {{cK - RC, {-10.1, -2.9, 1.35}, {-11.75, -.1, 1.38}, 1330}, {LIFT + 10, {-9.5, -2.9, 1.6}, {-11.75, -.1, 1.36}, 1330}, {BOST + 14, {-1.0, -4.4, 1.2}, {-5.2, .1, 1.35}, 1200}, {WON + 10, {6.6, -3.4, 1.0}, {2.5, 0, 1.40}, 1180}, {FOOT, {6.6, -4.4, 1.35}, {3.45, .1, 1.18}, 1300}, {NQ, {5.0, -5.4, 1.7}, {3.35, .1, 1.08}, 1360}}, .sol = SP, .tons = P, .fo = {{cK - RC, 2.8}, {LIFT + 10, 3.2}, {BOST + 14, 6}, {FOOT, 5.4}}, .mundo = lugar_K, .cena = cena_K},
  };
}
inline vector<Emenda> trocas() { return {{"A", "B", cB, 1, 0, "tronco"}, {"B", "C", cC, -1, 0, "barris"}, {"C", "D", cD, -1, 0, "tronco2"}, {"D", "E", cE, 1, 0, "tronco"}, {"E", "F", cF, 1, 0, "tronco2"}, {"F", "G", cG, 1, 0, "poste"}, {"G", "H", cH, 1, 0, "coluna"}, {"H", "I", cI, -1, 0, "poste"}, {"I", "J", cJ, 1, 0, "coluna"}, {"J", "K", cK, -1, 0, "caixotes"}}; }
