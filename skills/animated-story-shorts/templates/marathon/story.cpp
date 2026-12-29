// The 1904 Olympic marathon (Fred Lorz). 11 scenes, 57 s. The story made in the leoreal.ai video. Sources: sources.md. Engine and style: LABS, github.com/paullabs.
#include "historia.hpp"
#include "scenery.hpp"
#include "sound.hpp"
Historia historia() { elenco(); Historia h; h.nq = NQ; h.clipes = cenas(); h.emendas = trocas(); h.som = audio::som; return h; }
