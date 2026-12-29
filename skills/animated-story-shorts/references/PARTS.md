# Ready-made parts

Look here before you make something new. The four templates (`templates/simple`, `marathon`, `otis`, `emus`) show almost all of these in use: search for the name with `grep`. The start of each file in `cpp/` has an example.

The engine was written in Portuguese, so function names stay in Portuguese. The words you will meet the most: `cena` scene, `quadro` frame, `lugar` place, `mundo` world, `chao` ground, `ceu` sky, `sol` sun, `luz` light, `caixa` box, `pinta` paint, `olhar` look, `segue` follow, `treme` shake, `fala` speech, `boca` mouth, `troca` or `emenda` scene change.

## Characters (`characters.hpp`)

![cast](cast.jpg)

```cpp
inline void cena_A(Quadro& Q, int q) {
  static const Ator otis("otis",                                   // name in the cast
      {{0, {0, 0}}, {60, {2, 0}}},                                 // path in meters: {frame, {x, y[, z]}}. Walks by itself, with the right step
      {{0, G().E(-.42, .9).D(.42, .9)}, {40, G().D(.7, -.6).inc(-4)}},   // gestures
      {{0, "neutral"}, {40, "yell"}},                              // expressions
      0, 120, Op().U(.62).olhar({{0, nullptr}, {35, V3(3, 5, 2)}}));
  pinta(Q, q, otis);                                               // several at once: pinta(Q, q, a, b, crowd)
}
```

The actor is `static`: it's created once and used for every frame. Don't use `Q` or `q` while creating it.

| Gesture | What it does |
|---|---|
| `E`, `D` | left and right hand: (out, height). Negative height goes up. `(.42, .9)` is a relaxed arm; `(.7, -.6)` is a hand up. Three numbers = (out, forward, up) |
| `r` | where the body turns, in degrees: 0 = camera, 90 = right, 180 = back to us |
| `inc`, `fr`, `to` | lean sideways, lean forward, twist the chest |
| `cab`, `vira`, `s` | head: tilt, turn, raise |
| `ag`, `pula` | crouch (0 to 1) and jump (height in heads) |
| `ramp` | how many frames the gesture takes (default 5). The frame of a gesture is when it **starts** |

More options, in `Op()`: `treme` (fear), `frente` and `tras` (function that draws an object in the hand, in front or behind), `liE` and `liD` (fix a hand to a point in the world), `base` (moves with something, like a truck), `apaga` (fades the color of an extra), `fala(q0, q1)` with the `talk` or `yell` expression (the mouth follows the voice).

**Expressions:** neutral, calm, happy, smile, proud, smug, angry, furious, yell, shocked, scared, sad, tired, doubt, focused, wow, pout, confused, talk, order. The original Portuguese names work too. To mix parts: `Cara("angry").b("dentes")` gives angry eyebrows with a happy mouth.

![expressions](expressions.jpg)

**New character:** add it to the cast inside `historia()`, in `story.cpp`, before the `return`. Don't touch the engine:

```cpp
EL()["inventor"] = Personagem(personagem("ruiva")).veste(terno({"#FFD868", "#F2B32E", "#C98A18", "#80520C"})).usa("cartola");
// colors: highlight, main color, shadow, inner outline
```

Clothes: `terno` (suit), `casaca` (tailcoat), `casaca_v`, `simples` (plain), `macacao` (overalls), `avental` (apron), `listra` (stripes), `vestido` (dress), `farda` and `unif` (uniforms), `xadrez` (checked), `xale` (shawl). Hats (`.usa("name")`): `coco`, `coco2`, `cocom` (bowlers), `cartola` (top hat), `aba`, `slouch`, `panama`, `palheta`, `palheta2` (straw), `plana`, `plana2` (flat caps), `capazul`, `quepe`, `quepev` (uniform caps), `touca` (bonnet), `coque` (hair bun). Hair: `.cabelo("#color", "#shadow")`. A runner's kit with a number is in `templates/marathon/characters.hpp` (`maillot`).

**Crowd:** `turma(*Q.P, names, positions, q0, q1, expressions, Tu().festa(q0, q1))`. Everyone has their own rhythm, and anyone who would block the lens leaves by themselves.

**Animals:** `Emu` and `bando` (flock), in `cpp/bicho.hpp`. For another animal, use the emu as a model. There is a rat in `templates/marathon/characters.hpp`.

**Objects in the hand:** `cpp/objetos.hpp` (hammer, mug, horn, sandwich, coffee...). They are drawn inside `frente`.

## 2D effects

| Function | What it does |
|---|---|
| `titulo(Q, q, q0, q1, "BOOM!", V3(x, y, z), 190, "#FFD23E")` | big word that pops: size in px and color at the end. With `V2{540, 420}` it stays fixed on the screen |
| `exclama(Q, q, {x, y, z}, q0, "!", "#E8322E", 1, 26)` | shock or doubt above someone: color, size and duration at the end |
| `poeira(Q, q, V3(x, y, z), size, q0, 7, Po().cor({"#8A6A58", "#C8A488", "#F0DCC4"}))` | dust from the ground, a step, a fall. The default color is sunlit earth: change it at night |
| `confete`, `moedas`, `lagrimas`, `suor` | celebration, money, crying, sweat |
| `Q.estrela(x, y, radius, color)`, `Q.brilho(x, y, radius, color)` | impact star and glow |
| `Q.pinta([&](Canvas& c) { ... })` | any drawing on the screen, in 1080 × 1920 px |
| `parede(Q, q, P, U, drawing, box)` | drawing stuck on a wall, follows the perspective |

## Places and 3D objects (`places.hpp`)

Every part takes the `Mundo& m`. Options go in braces, by name: `m.caixa({3, 2, .2}, {0, 0, .1}, paint, {.r = {0, 0, .3}, .eixo = 0})`.

**The order of the options matters** (the compiler refuses them out of order). For parts: `r` (rotation), `bis` (bevel), `pai` (parent), `uvm`, `eixo` (axis), `n` (sides), `r2`, `liso`, `tampa`, `contorno`. In `mat`: `rug` (roughness), `met` (metal), `emi` (own glow), `esp`, `cor_emi`. In `mtex`: `alt`, `fb`, `rug`, `esp`, `tinta`, `mul`, `emi`, `alfa`, `nevoa` (fog).

| File | What's inside |
|---|---|
| `mundo.hpp` | `m.ceu`, `m.sol`, `m.luz`; `m.caixa` (box), `m.cil` (cylinder), `m.torno` (lathe), `m.tubo` (tube), `m.varre` (sweep), `m.prisma`, `m.juntas`, `m.malha` (mesh), `m.chapa` (ground), `m.corda` (rope), `m.letreiro` (3D letters), `m.tela` (panel with a drawing that changes), `m.contorna`. Paints: `mat` (color), `mtex` (texture), `tinta3` (smooth), `mdesenho` (drawn on the spot) |
| `natureza.hpp` | `chao4` (cracked earth), `mesa` (flat-top mountain), `serra` (mountain range), `estrato`, `pedras` (stones), `moitas` (bushes), `cerca` (fence), `casa` (house), `acende` (house windows on), `cata` (windmill), `caixote` (crate), `metralha` (machine gun), `caminhao` + `move_cam` (truck), `cai` (object that falls and bounces), `passaros` (birds) |
| `verde.hpp` | `arvore` (tree), `capim` (grass), `trigo` (wheat), with wind |
| `industria.hpp` | `palacio` (iron and glass hall), `elevador3`, `palco3` (stage), `barril`, `predio` (building), `poste` (lamp post), `canteiro`, `arv` |
| `interior.hpp` | `galeria`, `quadros` (paintings), `moldura` (frame), `porta` (door), `banco` (bench), `cama` (bed), `bau` (chest), `corda` |
| `paris.hpp` | with `paris::` in front: `torre` (Eiffel Tower), `predio`, `cidade` (city), `sena` (the Seine), `dirigivel` (airship), `bandeiras` (flags), `nuvens` (clouds) |
| `joias.hpp` | detailed objects for close to the lens: `binoculo`, `lampiao` (lantern), `cantil` (flask), `chapeu` (hat), `medalha`, `relogio` (watch), `chave` (key), `cadeado` (padlock), `engrenagem` (gear), `helice` (propeller), `lupa` (magnifier), `moedas` (coins), `camera_antiga` (old camera), `rolo_corda`, `flor`, `frente` (plants close to the lens) |
| `templates/marathon/places.hpp` | dirt road, open 1904 car, wooden stands, finish line |

**How to call the most used ones** (meters, rotation in radians; `p` is the point on the ground):

```cpp
casa(m, p, size, turn, "#wall", "#roof");              // 6 x 4 m, porch to the front (-y).  acende(m, casa(...)) turns the windows on
caixote(m, p, {.7, .45, .42}, turn, parent);           // width, depth, height
barril(m, p, parent, size);                            // 0.68 m tall
lampiao(m, p, {}, size);                               // {} = no rotation. Lights up what's around it
arvore(m, p, size, seed);   cerca(m, from, to);   cata(m, p, height, 0, speed);
trigo(m, {x0, x1, y0, y1}, stalks, seed);              // 26000 stalks = full field
capim(m, {p1, p2}, {.4, .5}, seed);                    // points, and the height of each tuft
pedras(m, points, radii, seed);                        // many at once
frente(m, "trigo", {{x, y, height}, ...});             // plants close to the lens: "trigo" (wheat), "seco" (dry) or "verde" (green)
engrenagem(m, p, radius, teeth);   helice(m, p, turn, size, parent);   chapeu(m, p, turn, size, "#color");
predio(m, p, width, depth, height, "arranha", "#color", roof_type);
m.letreiro("WORD", p, width);                          // 3D letters, facing the front
m.luz(p, strength, "#color", radius, casts_shadow, parent);   // lamp: 20 to 50 close, 100 to 200 in a hall
```

Close to the lens and out of focus, choose shapes that are easy to recognize (lantern, crate, binoculars, hat). A blurry coil of rope becomes a strange stain.

Skies in `tex/`: `ceu4_dia` (day), `ceu4_por` (sunset), `ceu4_noite` (night), `ceu4_ny`, `ceu4_paris`. Textures are the `.webp` files in the same folder, used by name without the extension. Your own image works too: give the full path.

**Night:** `m.ceu("ceu4_noite", {.amb = "#5468F0", .forca = .95, .chao = "#5A5A9C"});`, `m.sol(direction, 2.0, "#B8CCFF");`, `chao4` in purple tones with blue fog, windows with `acende` and a warm `m.luz` (40 to 90) near the actors. In the `tons`, a blue `ar`. **Late afternoon:** see scene I of the emus, or scene K of the marathon. **Indoors:** see scenes B and C of Otis.

**Moving object:** every object accepts a function of the frame. `object->move = [](double q) { return lugar({q * .02, 0, 0}, {0, 0, q * .1}); };` (place and rotation). An `m.vazio()` groups several parts: pass `.pai = group` and move only the group. To show or hide, `object->vis = [](double q) { return q >= 60; };`.

## Camera and scene changes (`shots.hpp`)

A key is `{frame, where it is, where it looks, lens, roll}`. The camera joins the keys in one path, without stopping. `segue` makes it follow something that moves; `treme` is the hit; `fo` moves the focus; `ab` opens or closes the blur.

`{"A", "B", frame, direction x, direction y, "object"}` changes scene with an object that crosses the lens. The direction is the camera's: `1, 0` goes right, and the object passes the other way. Both scenes must exist 9 frames before and after the change. Sideways: `tronco`, `tronco2` (trunks), `trigo` (wheat), `caixotes` (crates), `sacos` (sacks), `barris` (barrels), `coluna` (column), `cortina` (curtain), `trelica` (lattice), `poste` (post). Top to bottom: `viga` (beam), `tijolo` (brick).

## Sound (`sound.hpp`)

`M.X(sound, frame, volume in dB, side)` puts an effect on the frame of the action. `M.musica(frames per beat, first frame)` opens the music. Effects: `baque` (thud), `passo` (step), `madeira` (wood), `tinido` (clink), `pop`, `estalo` (snap), `vento` (wind), `motor`, `aplauso` (applause), `viva` (cheer), `vapor` (steam), `assobio_cai` (falling whistle). Instruments: `pizz`, `baixo` (bass), `banjo`, `assobio` (whistling), `fagote` (bassoon), `metal_` (brass), `celesta`, `arco` (bow), `bumbo` (bass drum), `caixa_` (snare), `timpano`. Everything is in `cpp/som.hpp`.

Make a new effect from the basic pieces: `gera` (a formula over time), `branco` (noise), `pf` (keeps one band of sound) and `norm` (sets the volume):

```cpp
Som propeller = norm(pf(branco(1.2, 1), 120, 900).cada([](double t) { return .5 + .5 * std::sin(2 * PI * 13 * t); }));   // noise that pulses 13 times per second
M.X(propeller, 120, -16, .2);
```
