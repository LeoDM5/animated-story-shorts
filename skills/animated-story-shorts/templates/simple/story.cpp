// Your story starts here. Edit in this order: script.tsv, shots.hpp (camera), places.hpp (sets), characters.hpp, sound.hpp.
#include "historia.hpp"
#include "shots.hpp"
#include "sound.hpp"
Historia historia() {
  // new character: copy one from the cast and change the clothes, the hat or the hair
  // EL()["inventor"] = Personagem(personagem("ruiva")).veste(terno({"#FFD868", "#F2B32E", "#C98A18", "#80520C"})).usa("cartola");
  return {.nq = NQ, .clipes = cenas(), .emendas = trocas(), .som = audio::som};
}
