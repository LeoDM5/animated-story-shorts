// shots.hpp : the scenes, the camera and the change from one to the next. 30 frames per second.
#pragma once
#include "places.hpp"
#include "characters.hpp"
const int NQ = 270;                        // length of the film in frames (9 s). The "voice" command gives you the right number for your recording

// Camera key: {frame, where the camera is, where it looks, lens}     x = right, y = depth, z = height, in meters
// fo: distance of what is in focus, over time. Scenes overlap by about 10 frames at the change.
inline vector<Clipe> cenas() {
  Tons tons{.csombra = "#7A3A5E", .esc = "#8A5A98", .luz = "#FFE2AE", .ar = {"#F4B98C", 30, 420, .42}, .florada = .24, .vinheta = .20};
  return {
      {.nome = "A", .q0 = 0, .q1 = 140,
       .cam = {{0, {-1.7, -1.9, .55}, {-.5, .2, .8}, 1080}, {34, {-1.1, -2.3, 1.0}, {0, .5, 1.25}, 1230}, {84, {1.5, -2.0, 1.5}, {.05, .5, 1.25}, 1280}, {140, {2.6, -2.9, 3.0}, {.2, 2.4, .9}, 1180}},
       .sol = SOL, .tons = tons, .fo = {{0, 1.6}, {26, 2.6}, {90, 2.8}, {140, 5.0}}, .mundo = lugar_A, .cena = cena_A},
      {.nome = "B", .q0 = 131, .q1 = 269,
       .cam = {{131, {-2.8, -2.4, 1.3}, {-.1, .6, 1.15}, 1200}, {176, {-.6, -3.0, .85}, {.05, .6, 1.25}, 1260}, {214, {.5, -1.9, 1.7}, {.1, 2.6, 1.25}, 1230}, {269, {.05, .5, 1.75}, {.12, 4.0, 1.45}, 1330}},
       .sol = SOL, .tons = tons, .treme = {{222, .02, 5}}, .fo = {{131, 3.4}, {190, 3.0}, {222, 5.6}, {269, 3.6}}, .mundo = lugar_B, .cena = cena_B},
  };
}
// scene change: an object passes close to the lens. {from, to, frame, direction x, direction y, object}
// objects: tronco tronco2 (trunks) trigo (wheat) caixotes (crates) sacos (sacks) barris (barrels) coluna (column) cortina (curtain) trelica (lattice) poste (pole), sideways | viga (beam) tijolo (brick), top to bottom
inline vector<Emenda> trocas() { return {{"A", "B", 136, 1, 0, "tronco"}}; }
