// places.hpp : the sets of the 1904 marathon. Meters; the ground is z = 0; the runners go towards +x.
#pragma once
#include "historia.hpp"
const V3 SOL{-.62, .50, -.62};
inline const vector<string> PISTE{"#A98A62", "#C9AB7E", "#E2C99E", "#F3E2BE"}, PRE{"#6E8A42", "#8CA854", "#AEC46A", "#CBD98C"}, CENDREE{"#A8623E", "#C67E50", "#DE9E6C", "#F0C092"};
inline const vector<string> VERT{"#5E8E3E", "#7AAA4C", "#4A7434", "#9CC05E"};
inline void ciel(Mundo& m, double rot = 20, bool soir = false) {
  if (soir) { m.ceu("ceu4_por", {.amb = "#8A6AD0", .forca = .80, .rot = rot, .chao = "#C9724E"}); m.sol({-.55, .62, -.42}, 4.2, "#FFC08A"); }
  else { m.ceu("ceu4_dia", {.amb = "#7C94F4", .forca = .64, .rot = rot, .chao = "#B8A070"}); m.sol(SOL, 4.7, "#FFE6BE"); }
  m.chapa(-900, -900, 900, 900, -.01, chao4(PRE, {.racha = 0, .nevoa = {"#BFD0C8", 60, 700, .75}}));
  serra(m, "#7FA2B0", 900, 46, 0, 360, 4); serra(m, "#6E9A84", 520, 24, 0, 360, 5);
}
inline void herbe(Mundo& m, array<double, 4> a, int n, int seed, function<bool(double, double)> fora = nullptr, double h = .16) {
  Sorte r(uint64_t(seed) + 11); vector<V3> P; vector<double> H; for (int i = 0; i < n; i++) { double x = r.entre(a[0], a[1]), y = r.entre(a[2], a[3]); if (fora && fora(x, y)) continue; P.push_back({x, y, 0}); H.push_back(r.entre(h * .5, h * 1.5) * limita(std::hypot(x, y) / 18, 1., 2.)); }
  capim(m, P, H, seed, VERT, {6, 12});
}
inline void cailloux(Mundo& m, array<double, 4> a, int n, int seed = 3) { Sorte r(uint64_t(seed) + 21); vector<V3> P; vector<double> t; for (int i = 0; i < n; i++) { P.push_back({r.entre(a[0], a[1]), r.entre(a[2], a[3]), -.004}); t.push_back(r.entre(.012, .055)); } pedras(m, P, t, seed, {.pal = {"#B09070", "#CDB08A", "#8E7258", "#E2CCA8"}}); }
/// dirt road along x, with wheel tracks
inline void route(Mundo& m, double x0, double x1, double y0 = -2.6, double y1 = 2.4) {
  m.chapa(x0, y0, x1, y1, .004, chao4(PISTE, {.racha = .12, .nevoa = {"#E8D8B8", 60, 500, .6}})); auto o = mat("#B3946A", {.rug = .98}); for (double y : {-.55, .95}) m.caixa({x1 - x0, .20, .006}, {(x0 + x1) / 2, y, .006}, o, {.bis = 0});
}
/// open 1904 car: hood, bench, mudguards, brass lamps. Drives towards +x
struct Auto { Caminhao c; };
inline Auto automobile(Mundo& m, const string& cor = "#1F8A70", No* pai = nullptr) {
  No *v = m.vazio({}, pai), *k = m.vazio({}, v); auto t = mat(cor, {.rug = .34, .esp = .65}), n = mat("#143C36", {.rug = .5, .esp = .5}), lt = mat("#E8B84A", {.rug = .24, .met = .8, .esp = .9}), cu = mat("#7A2E2A", {.rug = .55, .esp = .45}), pr = mat("#2A2730", {.rug = .5}), lz = mat("#FFF0B8", {.emi = .8});
  for (int s : {1, -1}) m.caixa({3.3, .10, .12}, {.05, s * .40, .58}, pr, {.pai = k});
  m.caixa({1.75, 1.10, .10}, {-.45, 0, .68}, n, {.bis = .02, .pai = k});                                             // floor
  m.caixa({.95, .74, .46}, {1.05, 0, .92}, t, {.bis = .10, .pai = k}); m.caixa({.06, .66, .48}, {1.55, 0, .92}, lt, {.bis = .03, .pai = k}); for (int i = 0; i < 6; i++) m.caixa({.03, .02, .38}, {1.585, -.25 + i * .10, .92}, pr, {.bis = 0, .pai = k}); for (int i = 0; i < 5; i++) for (int s : {-1, 1}) m.caixa({.05, .012, .22}, {.78 + i * .11, s * .376, .92}, n, {.bis = 0, .pai = k});
  m.caixa({.08, 1.06, .52}, {.50, 0, .98}, t, {.r = {0, -.18, 0}, .bis = .03, .pai = k});                             // dashboard
  for (double x : {-.20, -1.10}) { m.caixa({.62, 1.08, .26}, {x, 0, .86}, t, {.bis = .05, .pai = k}); m.caixa({.60, 1.00, .14}, {x, 0, 1.05}, cu, {.bis = .06, .pai = k}); m.caixa({.13, 1.04, .46}, {x - .33, 0, 1.24}, cu, {.r = {0, -.14, 0}, .bis = .06, .pai = k}); for (int s : {-1, 1}) m.tubo({{x - .32, s * .55, 1.30}, {x - .05, s * .57, 1.26}, {x + .22, s * .56, 1.02}}, .035, lt, {.pai = k, .n = 8}); }
  m.tubo({{.50, .24, 1.05}, {.18, .24, 1.42}}, .022, lt, {.pai = k, .n = 8}); { vector<V3> R; for (double a : faixa(0, 2 * PI, 22)) R.push_back({.16 + .09 * std::cos(a), .24 + .20 * std::sin(a), 1.44 + .16 * std::cos(a) * .7}); m.tubo(R, .020, pr, {.pai = k, .n = 8}); }
  for (int s : {-1, 1}) { m.torno({{.02, -.08}, {.09, -.05}, {.12, .05}, {.12, .08}}, {1.56, s * .50, 1.02}, lt, {.r = {0, PI / 2, 0}, .pai = k, .n = 22}); m.cil(.105, .02, {1.62, s * .50, 1.02}, lz, {.r = {0, PI / 2, 0}, .pai = k, .n = 22}); }
  Caminhao c{v, k, {}}; for (double x : {1.28, -1.12}) for (int s : {-1, 1}) { No* a = m.vazio({}, v); a->l = lugar({x, s * .72, .44}, {0, 0, PI / 2}); c.rodas.push_back(roda(m, {}, .44, .12, a)); vector<pair<V3, V3>> P; for (double w : faixa(-.05, PI * .92, 12)) P.push_back({{x + std::cos(w) * .56, s * .74, .47 + std::sin(w) * .54}, {0, 1, 0}}); m.varre({{-.13, -.015}, {.13, -.015}, {.13, .015}, {-.13, .015}}, P, t, {.pai = k, .liso = 2}); }
  for (int s : {-1, 1}) m.caixa({1.35, .22, .04}, {.08, s * .74, .50}, pr, {.pai = k}); return {c};
}
/// wooden stands: dir = +1 at the back (y > 0), the crowd looks towards -y
constexpr double GR0 = 4.6, GRP = 1.0, GRH = .46;       // first row, depth, height
inline void gradins(Mundo& m, double x0, double x1, int rangs = 6) {
  auto b = TB("#D8A878", 1.7), f = TB("#A87850", 1.4), p = MD(); double L = x1 - x0, c = (x0 + x1) / 2;
  for (int i = 0; i < rangs; i++) { double y = GR0 + i * GRP, z = GRH * (i + 1); m.caixa({L, GRP, .08}, {c, y + GRP / 2, z}, b, {.bis = .01, .eixo = 0}); m.caixa({L, .05, GRH}, {c, y, z - GRH / 2}, f, {.bis = .005, .eixo = 0}); }
  double yf = GR0 + rangs * GRP, zt = GRH * rangs + 3.1; for (double x : passos(x0, x1 + .1, 3.2)) { m.caixa({.16, .16, zt}, {x, yf, zt / 2}, p, {.bis = .02}); m.caixa({.12, .12, zt - .3}, {x, GR0 + .3, (zt - .3) / 2}, p, {.bis = .02}); }
  m.caixa({L + 1.2, rangs * GRP + 1.4, .12}, {c, GR0 + rangs * GRP / 2 - .1, zt + .02}, mtex("verde_ond", {.5, .5}, {.alt = "verde_ond_alt", .fb = .5, .rug = .6, .tinta = "#C8503C", .mul = 1.6}), {.r = {.045, 0, 0}, .bis = .02});
  m.caixa({L + 1.2, .08, .42}, {c, GR0 - .72, zt - .22}, TB("#F4E6CC", 1.9), {.bis = .02, .eixo = 0});
  m.caixa({L, .09, .10}, {c, GR0 - .35, 1.0}, p, {.eixo = 0}); for (double x : passos(x0, x1 + .1, 1.6)) m.caixa({.09, .09, 1.0}, {x, GR0 - .35, .5}, p, {.bis = .01});
}
/// finish line: two poles, a banner, flags. The line is at x = xa, runners come from -x
inline void arrivee(Mundo& m, double xa, const string& mot, double dir = 1, const string& fond = "#F6EEDC", const string& encre = "#C8372E") {
  auto p = MD(); for (double y : {-2.3, 3.2}) { m.caixa({.20, .20, 3.9}, {xa, y, 1.95}, p, {.bis = .03}); m.torno({{.001, 0}, {.13, .06}, {.15, .16}, {.10, .28}, {.001, .32}}, {xa, y, 3.9}, FD(), {.n = 16}); }
  m.caixa({.05, 5.3, .86}, {xa, .45, 3.35}, LONA(fond, .8, 1.7), {.bis = .01}); m.letreiro(mot, {xa - .06 * dir, .45, 3.35}, 4.5, encre, {.r = {0, 0, -PI / 2 * dir}}, .58); m.caixa({.22, 5.3, .008}, {xa, .45, .012}, mat("#FFFFFF", {.rug = .9}), {.bis = 0});
}
inline void stade(Mundo& m, double xa, const string& mot = "FINISH", double dir = 1, bool soir = false) {
  ciel(m, 40, soir); m.chapa(-60, -3.4, 60, 3.9, .004, chao4(CENDREE, {.racha = 0, .nevoa = {"#E8C8A8", 60, 500, .6}})); auto b = mat("#FFFFFF", {.rug = .95}); for (double y : {-3.3, -1.5, 2.0, 3.8}) m.caixa({120, .07, .006}, {0, y, .010}, b, {.bis = 0});
  gradins(m, -16, 16); arrivee(m, xa, mot, dir); for (double y : {4.05}) for (int i = 0; i < 4; i++) paris::bandeiras(m, {-16. + i * 8, y - .3, 5.1}, {-8. + i * 8, y - .3, 5.1}, 12, {"#C8372E", "#FFFFFF", "#2F5FB0"});
  cailloux(m, {-8, 8, -3.2, 3.6}, 700); herbe(m, {-24, 24, -26, -3.7}, 1300, 4); for (int i = 0; i < 7; i++) arv(m, {-26. + i * 8.6, -22. - (i % 2) * 5, 0}, 1.9, i + 3); for (int i = 0; i < 5; i++) arv(m, {-34. + i * 17, 24. + (i % 2) * 4, 0}, 2.4, i + 20);
}
inline void campagne(Mundo& m, double x0, double x1, double rot, int seed) {
  ciel(m, rot); route(m, x0 - 60, x1 + 60); cailloux(m, {x0, x1, -4, 4}, int((x1 - x0) * 65), seed); auto hors = [](double, double y) { return y > -2.9 && y < 2.7; }; herbe(m, {x0 - 25, x1 + 25, 2.7, 60}, int(1500 + (x1 - x0) * 22), seed); herbe(m, {x0, x1, -9, -2.9}, int((x1 - x0) * 12), seed + 1, hors, .20);
  cerca(m, {x0 - 30, 4.6, 0}, {x1 + 30, 4.6, 0}, 2.4, 1.15, seed); Sorte r(uint64_t(seed) + 77); for (double x = x0 - 24; x < x1 + 30; x += r.entre(6, 11)) arv(m, {x, r.entre(9, 26), 0}, r.entre(1.7, 2.5), int(x * 7) % 40 + 40); casa(m, {x0 + 6, 24, 0}, 1.2, .25, "#F0E2C8", "#B2452E"); if (x1 - x0 > 30) casa(m, {x0 + 44, 28, 0}, 1.3, -.2, "#D8E2E8", "#4A6A8A");
}
