# The style in numbers

Vertical video, 1080 × 1920, 30 frames per second. Sizes in "heads" use `U`, the size of the head in meters (about 0.62).

## Character

| Item | Standard |
|---|---|
| Head | white oval, wider than tall (about 1.27 : 1), 16 to 18% of the screen height in a medium shot |
| Skin | white, but it takes the color of the light. Cold shadow only at the edge |
| Outline | plum brown, never pure black. Thick on the shadow side, thin on the light side (2 to 7% of the head width) |
| Face | eyes, eyebrows and mouth are separate parts. Hard switch, with a short bounce |
| Body | capsule in a bright color with a soft gradient. One piece of clothing that identifies them: hat, sash, belt |
| Arms and legs | thin line, with real elbows and knees. Glove hands, small feet |
| Shadow | soft contact patch under the feet, plus the shadow cast by the sun. Without it, they float |

**Main character color:** each story has one color that isn't in the background (Fred: yellow. Otis: red. The emu major: blue).

## World

- Always three layers: a detailed object close to the lens, the action in the middle, the landscape behind.
- Something alive in every scene: a plant in the wind, a windmill, dust, a flag, people moving.
- Worn materials: scratched wood, cracked earth, rough stone. The engine already does it.
- Colors get paler far away (`ar` in the `tons`, in `shots.hpp`). The background never competes with the character.
- Light comes from one side only, and it tells the time: day at the start, late afternoon for a defeat.

## Camera

- It moves all the time, never at constant speed: slow start, acceleration, long brake.
- One move per idea, and it **arrives on the important word**. Start 6 to 20 frames before it.
- Change the angle: from above, from below, from behind, around. Two frontal scenes in a row look flat.
- Lens between 1000 (wide) and 1500 (tight). Close to a character: 1.5 to 3 m. Wide shot: 6 to 12 m.
- `fo` is the focus distance. The best effect is focus leaving the front object and finding the character.
- `treme` is a hit: use it for a fall, a shot, a door. Strength from 0.01 to 0.07.
- Scene change with an object that crosses the lens, in the direction the camera was already going.

## Expression and gesture

- One expression change every 1 or 2 s, on the word that changes the meaning.
- A gesture gets ready first (pulls back about 6 frames), happens fast, then settles.
- People who listen react too. A still crowd kills the scene.
- Blinking is automatic. Eyes move 4 to 6 frames before the head.

## Captions

- One to three words at a time, white, black outline, center of the screen, baseline at y = 1376. Above the Shorts and Reels buttons.
- They change at the start of the word. Small words stick to the next one. The `voice` command does it for you.

## Sound

- Voice first: the `sound` command brings the film to −14 LUFS and lowers the music when someone speaks.
- An effect lands on the frame of an action we can see. No visible action, no effect.
- The music changes with the story: light for the mockery, tense for the turn, full for the proof. One second of silence before the strongest moment is worth more than an effect.

## What breaks the style

A still camera. Movement at constant speed. A black, even outline around everything. A 3D character. An empty background. A scene with nothing close to the lens. Colored captions, or captions at the bottom. Explaining before showing.
