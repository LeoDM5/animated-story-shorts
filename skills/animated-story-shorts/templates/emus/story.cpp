// The Great Emu War (Australia, 1932). A full 40 s story by LABS, ready to study. Inner comments are the original Portuguese ones.
//   shots.hpp       camera, focus, sun and scene changes
//   places.hpp      the set of each scene
//   characters.hpp  who appears, what they do and the effects
//   sound.hpp       music and effects
#include "historia.hpp"
#include "shots.hpp"
#include "places.hpp"
#include "characters.hpp"
#include "sound.hpp"
Historia historia() { Historia h; h.nq = 1200; h.clipes = cenas_dos_emus(); h.emendas = EMENDAS_EMUS; h.som = audio::som; return h; }
