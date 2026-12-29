// sound.hpp : music (small fairground band, 120 beats per minute) and effects, all computed. No sound taken from anywhere else.
#pragma once
#include <som.hpp>
#include "marks.hpp"
namespace audio {
inline void pas(Efeitos& X, double q0, double q1, double g, double passo_ = 6, double lado = 0, int sem = 0) { int i = sem; for (double q = q0; q < q1; q += passo_, i++) X(passo(i % 40, 150 + 20 * (i % 3)), q, g, lado + (i % 2 ? .08 : -.08)); }
inline void foule(Efeitos& X, double q0, double q1, double g, int sem) { X.amb(gente_((q1 - q0) / 30 + .1, 26, sem), q0, q1, g); }
inline void efeitos(Efeitos& X) {
  // A
  foule(X, 0, B0, -25, 1); X(viva(2.4, 1), 0, -20); X(motor((B0 - CARR) / 30. + 1.2, 24, 1, {22, 28, 26, 28}), CARR - 10, -15, .1); X(zunido(.35, 500, 1900), CARR - 8, -13); X(pop(420, 1100), CARR + 6, -13); X(tinido(980, .25, 1), CARR + 22, -20, .2);
  // B
  foule(X, B0, C0, -28, 2); X(pop(300, 900), Y1904, -10); X(baque(.4, 60, 1), Y1904, -12); X.amb(cigarra((C0 - B90) / 30. + .2, 3), B90 - 10, C0, -31); X(madeira(900, .1, 2), BWAT + 8, -16); X(estalo(900, 1700, .07), BWAT + 24, -12);
  // C
  X(motor((D0 - C0) / 30. + .3, 28, 2, {30, 34, 32, 26}), C0 - 5, -14, .2); X(rolar((D0 - C0) / 30., 3, 60, 260), C0, -20); X(passa(1.2, .5, 250, 1500, .8, 3), DUST - 22, -13); for (int i = 0; i < 6; i++) { X(baforada(.2, i), DUST + 2 + i * 8, -11, i % 2 ? .3 : -.3); X(norm(pf(branco(.16, i + 5), 350, 1600)), DUST + 3 + i * 8, -17, i % 2 ? .3 : -.3); } pas(X, C0, D0, -23, 5, -.2, 3);
  // D
  X.amb(norm(vento((E0 - D0) / 30. + .2, 4)), D0, E0, -28); pas(X, D0, CRAMP + 2, -16, 6, 0, 9); X(boing(.5, 210), CRAMP, -11); X(baque(.4, 58, 3), CRAMP + 6, -10); X(gemido(.7, 170, 1.2, 2, .5), CRAMP + 10, -17); X(motor((E0 - CRAMP) / 30., 18, 3, {24, 20, 14, 14, 16, 24}), CRAMP, -20, -.2); X(zunido(.3, 700, 1900), GETIN - 1, -13); X(baque(.4, 55, 4), GETIN + 15, -10, -.2); X(madeira(300, .25, 4), GETIN + 16, -14, -.2);
  // E
  X(motor((F0 - E0) / 30. + .3, 28, 4, {28, 34, 36, 34}), E0 - 5, -16); foule(X, E0, F0, -23, 5); X(viva(2.0, 5), WAVES, -15); X(aplauso(2.2, 3), WAVES + 6, -20); for (int k : {8, 15}) X(tinido(760, .25, k), RUNP + k, -15, .3); X(passa(.7, .35, 300, 1500, .7, 7), RUNP + 10, -16);
  // F
  X(motor((BREAKS - F0) / 30. + .15, 28, 5, {32, 28, 20, 34, 12}), F0 - 5, -14); X(explode(1.0, 3), BREAKS + 2, -7); X(vapor(2.2, 5, .02, .35), BREAKS + 5, -17, .1); X(assobio_cai(.7, 800, 260), BREAKS + 10, -20); for (int i = 0; i < 3; i++) X(tinido(1500 - 200 * i, .2, i), BREAKS + 12 + i * 5, -21); X(zunido(.3, 700, 1900), OUT, -14); X(baque(.35, 60, 6), OUT + 15, -11); pas(X, JOGS, G0, -15, 6, .2, 5); X.amb(norm(vento((G0 - F0) / 30. + .2, 8)), F0, G0, -29);
  // G
  foule(X, G0, H0, -20, 7); X(viva(2.8, 7, 44), G0 - 3, -11); X(aplauso(3.2, 7), G0, -17); X(norm(passa(.3, .1, 900, 4000, .6, 2)), FIRSTB + 1, -14); X(viva(2.0, 9, 44), FIRSTB, -11); X(prato(1.4, .01, 3), FIRSTB + 1, -20); X(brilho_(), FIRSTB + 6, -18);
  // H
  foule(X, H0, YELLS, -26, 8); X(aplauso(2.4, 9), H0, -21); pas(X, H0, MEDAL - 12, -23, 9, -.2, 2); X(brilho_({"G6", "C7", "E7"}), MEDAL, -15); X(zunido(.35, 700, 2600), SOMEB + 14, -13, .3); X(espanto(1.2, 4), YELLS + 5, -12); X(baque(.6, 45, 8), YELLS + 1, -11);
  // I
  X(risada(1.1, 2, 190), JOKE - 2, -18); foule(X, I0, J0, -27, 10); X(gemido(1.2, 120, 1.1, 6, .5), JOKE + 14, -21); X(zunido(.16, 1800, 500), BAN + 5, -12); X(baque(.7, 44, 9), BAN + 11, -4); X(madeira(160, .4, 3), BAN + 11, -7); X(baque(.4, 60, 10), BAN + 21, -12);
  // J
  foule(X, J0, K0, -28, 11); pas(X, J0, STRY, -18, 11, .1, 4); X(tinido(1900, .3, 5), BRANDY + 1, -16); for (int i = 0; i < 4; i++) X(estalo(260, 520, .08), BRANDY + 10 + i * 6, -13); X(tinido(2300, .4, 6), STRY, -14); X(grasnido(.16, 720, 2), RAT - 4, -17); X(grasnido(.12, 860, 3), RAT + 4, -18); X(assobio_cai(.4, 1500, 500), RAT + 16, -16); X(baque(.25, 90, 11), RAT + 27, -13);
  // K
  X(estalo(500, 200, .1), LIFT + 3, -10); X(assobio_cai(.7, 900, 250), LIFT + 6, -18); X(baque(.4, 60, 12), LIFT + 24, -12); X(viva(1.0, 12), LIFT + 8, -22); X(pop(300, 900), BOST, -11); pas(X, BOST - 10, WON + 8, -16, 6, 0, 7); foule(X, BOST, NQ, -24, 12); X(viva(2.6, 13, 44), WON + 4, -12); X(aplauso(2.8, 13), WON + 8, -18); X(prato(1.4, .01, 5), WON + 11, -20); X(motor(2.2, 20, 7, {26, 22, 16, 14, 14}), FOOT - 34, -20, -.3); for (int k : {-2, 5}) X(tinido(760, .25, k + 9), FOOT + k, -17, -.3); X(pop(400, 1000), FOOT + 27, -14);
}
inline void som(Mesa& M) {
  M.pancadas = {{double(CARR + 6), 3, .3}, {double(BREAKS + 2), 6, .5}, {double(YELLS), 9, .7}, {double(BAN + 11), 6, .5}}; M.cam = -10; efeitos(M.X);
  auto& m = M.musica(15, 0); typedef pair<const char*, const char*> Ac; const Ac C_{"C3", "E4 G4 C5"}, F_{"F2", "F4 A4 C5"}, G_{"G2", "F4 G4 B4"}, Am{"A2", "E4 A4 C5"}, Dm{"D3", "F4 A4 D5"}, E_{"E3", "E4 G#4 B4"};
  auto marche = [&](double b0, int nb, vector<Ac> CH, double g = 0, bool leve = false) {
    for (int i = 0; i < nb; i++) { auto& c = CH[size_t(i / 4) % CH.size()]; int r = mid(c.first), k = (r > 47 ? r - 12 : r) + (i % 2 ? 7 : 0); double b = b0 + i; m.toca("baixo", baixo, b, k, .6, como(.9, -12 + g, 0, -26)); if (!leve) m.toca("sopro", fagote, b, k, .5, como(1, -14 + g, 0, -18)); m.ac("dedo", leve ? pizz : banjo, b + .5, c.second, .3, como(.8, -17 + g, .2)); m.toca("perc", bumbo, b, {}, 0, como(i % 2 ? .5 : .85, -15 + g, 0, -24)); if (!leve) for (double x : {0., .5, .75}) m.toca("perc", caixa_, b + x, {}, 0, como(x == 0 ? .7 : .45, -20 + g, .12, -18).sem((i * 4 + int(x * 4)) % 5)); }
  };
  auto n = [&](int a, int z) { return max(1, int(std::lround((z - a) / 15.))); };
  double b = m.bi(4); marche(b, n(4, Y1904 - 6), {C_, G_, C_}); m.mel("sopro", assobio, b, "G4:.5! C5:.5 E5:.5 G5:.5 A5:.5! G5:.5 E5:1 F5:.5 D5:.5 G4:1 C5:1!", como(1, -19, .15, -10));
  b = m.bi(Y1904); marche(b, n(Y1904, D0), {C_, F_, G_, C_, Am, F_, G_}, -1, true); m.mel("cel", celesta, b, "G5:.5 E5:.5 C5:1 A5:.5 F5:.5 C5:1 B4:.5 D5:.5 G5:1 E5:1 C5:1", como(1, -19, .2)); m.mel("sopro", fagote, m.bi(BWAT), "A3:.5 G#3:.5 G3:.5 F#3:1", como(1, -13));
  b = m.bi(D0 + 3); marche(b, n(D0 + 3, CRAMP - 6), {Am}, -3, true); { const pair<const char*, double> D[] = {{"E4", .5}, {"D#4", .5}, {"D4", .5}, {"C#4", 1.2}}; for (int i = 0; i < 4; i++) m.toca("sopro", metal_, m.b(CRAMP + 6) + i * .5, D[i].first, D[i].second, como(.9, -15, .2, -10)); }
  b = m.bi(GETIN); m.mel("dedo", pizz, b, "C4:.5 E4:.5 G4:.5 E4:.5 D4:.5 F4:.5 G4:.5 B4:.5", como(1, -10, .15));
  b = m.bi(E0); marche(b, n(E0, BREAKS - 4), {C_, C_, F_, G_}); m.mel("sopro", assobio, b, "G5:.25! G5:.25 G5:.5 C6:.5! B5:.25 A5:.25 G5:.5 E5:.5 A5:.25 A5:.25 A5:.5 B5:.5! A5:.25 B5:.25 C6:.5! G5:.5 E5:.5 G5:.5 A5:.5 C6:.5 B5:.5 G5:.5", como(1, -18, .15, -12)); m.mudo.push_back({double(BREAKS), double(BREAKS + 14)});
  b = m.bi(BREAKS + 20); m.mel("sopro", fagote, b, "E3:.5 D#3:.5 D3:1 G3:.5 A3:.5 B3:.5 D4:.5", como(1, -12)); m.rufo(JOGS, G0 - 2, -17);
  b = m.bi(G0); m.prato(G0, 1.6, .04, -17); marche(b, n(G0, SOMEB), {C_, F_, G_, C_, F_, C_, G_}, 1); m.mel("sopro", metal_, b, "G4:.5! C5:.5 E5:.5 G5:1! E5:.5 A5:1! G5:.5 F5:.5 E5:1! D5:.5 G4:.5 C5:1.5! -:.5 E5:.5 D5:.5 C5:.5 D5:.5 E5:1", como(1, -14, .2, -11)); m.rufo(SOMEB, YELLS - 5, -19);
  m.ac("cordas", arco, m.b(YELLS + 4), "C3 F#3 C4 D#4", 1.6, como(.9, -13, 0, -8).corte(1700).at(.02).so(.7));
  b = m.bi(I0 + 6); m.mel("dedo", pizz, b, "E4:.5 G4:.5 E4:.5 C#4:.5 D4:.5 F4:.5", como(1, -12)); m.ac("sopro", metal_, m.b(BAN + 11), "C3 D#3 F#3 C4", .8, como(1.1, -12, 0, -9)); m.toca("perc", timpano, m.b(BAN + 11), "C2", 1.4, 1.1, -8);
  b = m.bi(J0); { const Ac W[] = {Am, Dm, E_, Am}; int N = n(J0, RAT); for (int i = 0; i < N; i++) { auto& c = W[(i / 3) % 4]; int r = mid(c.first); m.toca("baixo", baixo, b + i, r < 48 ? r : r - 12, .5, 1., -11); m.ac("dedo", pizz, b + i + .5, c.second, .25, como(.8, -17, .2)); } m.mel("sopro", fagote, b, "A3:1 C4:.5 D#4:.5 E4:1.5 D#4:.5 D4:.5 C4:.5 B3:1 G#3:1 A3:1 C4:.5 B3:.5 A3:1", como(1, -13)); } m.mel("cel", celesta, m.b(RAT + 2), "D#6:.5 D6:.5 C#6:.5 C6:1", como(1, -18));
  b = m.bi(K0 + 2); m.ac("cordas", arco, b, "C3 G3 E4", 2, como(.8, -15, 0, -7).corte(1700).at(.3).so(.7)); b = m.bi(LIFT + 26); marche(b, n(LIFT + 26, FOOT - 8), {C_, F_, G_}, 1); m.mel("sopro", metal_, b, "G4:.5 C5:.5! E5:.5 G5:.5! A5:.5 G5:.5 F5:.5 A5:.5! G5:.5 B5:.5 D5:.5 G5:.5 C6:1!", como(1, -13, .2, -11)); m.mel("sopro", assobio, b, "E5:.5 G5:.5 C6:1 C6:1 A5:1 B5:1 D6:1", como(1, -20, -.2, -11));
  b = m.b(FOOT + 30); m.ac("sopro", metal_, b, "C3 G3 C4 E4 G4 C5", .3, como(1, -13)); m.ac("sopro", metal_, b + .75, "C3 G3 C4 E4 G4 C5", 1.1, como(1.2, -12, 0, -9)); m.toca("perc", timpano, b + .75, "C3", 1.5, 1.2, -8); m.toca("perc", bumbo, b + .75, {}, 0, 1.2, -8);
}
}
