// Otis cuts the rope (New York, 1854). A full 40 s story by LABS, ready to study. Inner comments are the original Portuguese ones.
//   shots.hpp       camera, scene changes and everything that moves
//   places.hpp      the sets
//   characters.hpp  who appears, gestures, expressions and effects
//   sound.hpp       music and effects
// Sources: https://en.wikipedia.org/wiki/Elisha_Otis and https://www.guinnessworldrecords.com/world-records/72451-first-safety-elevator-lift
#include "historia.hpp"
#include "shots.hpp"
#include "characters.hpp"
#include "places.hpp"
#include "sound.hpp"
Historia historia() { return {.nq = NQ_OTIS, .clipes = cenas_otis(), .emendas = trocas_otis(), .som = audio::som}; }
