---
name: animated-story-shorts
description: Makes Shorts, Reels and TikToks from absurd true stories, with flat 2D characters in a painted 3D world (white oval head, dark brown outline, camera that never stops, word-by-word captions). Everything is C++ code, with no Blender, no video generator and no credits. Includes the engine, a cast, sets, music and three full stories (the 1904 marathon, Otis's elevator, the emu war). Use when someone asks for an animated short, an animated story, a faceless story video, "2D character in a 3D world", "Ricks Clips style", "make one like the marathon short", wants a true story that sounds fake to turn into a video, wants to change the character, set, camera or voice of a story made with this skill, or wants to render or fix a scene.
---

# Animated Story Shorts

`SKILL_DIR` is the folder of this file. One command does everything: `"SKILL_DIR/story.sh"` (on Windows, `story.bat`). Run it with nothing to see the list. It compiles the story by itself when something changes.

The style is locked and measured. Your job is the story, the places, the gestures and the camera. **Don't change the engine, the outline, the captions or the light** unless the person asks.

Read before you draw: `references/STYLE.md` (the style in numbers) and `references/PARTS.md` (everything that already exists, and what the Portuguese names in the engine mean). For the script: `references/STORY.md`. For movement: `references/MOTION.md`.

Talk to the person in their language. Scripts are in English unless they ask for something else.

## Steps

Show the result and wait for a yes at each step marked ✋.

1. **Computer.** `story.sh check`. It only needs a C++ compiler and FFmpeg. If something is missing, say what it is, that it's free, and ask before installing it.
2. **Story ✋.** Find absurd true stories, with a source for each, or use the one the person brings. Check names, dates and numbers in the source. Attack the idea first: say where people would get bored, and why. Then write the script with `references/STORY.md`.
3. **Project.** `story.sh new NAME`. The `simple` template is short and commented: it's the best starting point. `--from marathon`, `--from otis` and `--from emus` are full stories: look inside them to copy a gesture, an object or a camera move.
4. **Voice ✋.** Write `script.tsv`, one sentence per line. Ask the person to record it with their own voice, quickly and without long pauses. Then `story.sh voice NAME recording.m4a`. It prints the frame of every word: use those numbers to place the camera, the expressions and the effects. Put the `NQ` it gives you in `shots.hpp`. Before there is a voice, the captions are the template's: write yours in `sound/captions.tsv` (first frame, last frame and text, separated by tabs). The `voice` command rewrites that file. For a script in Portuguese, set `STORY_LANG=pt`.
5. **Scenes ✋.** One idea per scene, 2 to 5 s. Show the list first: what we see, the expression, the camera move. Then write in this order: `shots.hpp` (camera and scene changes), `places.hpp` (sets), `characters.hpp`, `sound.hpp`.
6. **Proof ✋.** `story.sh proof NAME A:20,60 B:150`, then **open the image `proof.jpg`**. Also ask for the frame of each scene change. Go through the list below, fix the three weakest things, and do it again. It takes seconds; the full film takes much longer.
7. **Draft ✋.** `story.sh measure NAME`, `story.sh sound NAME` and `story.sh draft NAME`. Check it in sheets of frames, especially the scene changes.
8. **Final.** `story.sh final NAME`. One bad scene? `--only B` redoes just that one.

Long renders: run them in the background. If one crashes, the same command picks up where it stopped. A render uses the whole computer: to keep part of it free, put `CORES=6` before the command.

## Look at the proof and answer

- Can you understand the scene with no sound, on a phone?
- Does the main character have a color that isn't in the background? Is the head away from the top edge and from the captions (y around 1376)?
- Is there something close to the lens, something in the middle and something far away? Is anything alive (plant, flag, smoke, people)?
- Does the hand really touch the object? Are the feet on the ground? Is anyone blocking the lens or the main character?
- Does the camera come from a different angle than in the previous scene? Is every sign complete and readable?

## Rules that don't change

- **Characters are always 2D drawings** inside the 3D set. Never model a character in 3D.
- **The camera never stops**, and it arrives on the important word. `story.sh measure` points out still moments.
- **Eyes first, then the head** (`olhar`). Expressions switch hard and are exaggerated: the screen is small.
- **A scene change** is an object passing close to the lens (`trocas`), not a fade or a hard cut.
- **Show before you explain.** The reason comes after the picture.
- **Only true stories are told as true.** Keep the sources next to the project, in `sources.md`.
- **One typeface from start to finish.** On a Mac, titles and signs use the system's Rockwell; without it, Archivo Black, which is included. Finish the film on the computer you started it on.
- **Don't copy anyone.** A style can inspire you; another channel's script, characters, frames and audio can't be reused.

## When something goes wrong

| Sign | Likely cause | What to do |
|---|---|---|
| Huge blurry person in front | they are in the camera's path | move the person or the camera point; for a crowd, use `turma`, which removes whoever blocks the lens |
| Feet floating or sinking | `z` of the path doesn't match the floor | a raised floor goes in the path: `(x, y, z)` |
| Everything is the same color | main character has the color of the background | change their clothes in the cast (see `PARTS.md`) |
| Arm goes through the body | hand placed too close to the chest | move `E` or `D` away, or fix the hand to the object with `liE`/`liD` |
| Very slow | final render too early | go back to `proof`; close other heavy apps |
| No space left | finished frames take about 1.5 GB | once approved, ask before deleting the `_work` folder of the story |
| It doesn't compile | wrong name or comma in the story | the command shows the file, the line and the reason; fix the story, not the engine |

## The engine

The files are in `cpp/`, one per subject: `mundo.hpp` (set parts and paints), `foto.hpp` (light and shadow), `natureza.hpp`, `verde.hpp`, `joias.hpp`, `industria.hpp`, `boneco.hpp` (drawing and cast), `ator.hpp` (movement), `bicho.hpp`, `efeitos.hpp`, `som.hpp`, `voz.hpp`, `legenda.hpp`. Names and comments are in Portuguese. The start of each file has an example.

A new part belongs to the story: write it in the project's `places.hpp` or `characters.hpp`.

Engine, cast, sets and the Otis and emu stories by LABS (github.com/paullabs). Keep the LICENSE and this credit in any copy.
