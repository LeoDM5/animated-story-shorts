# The prompts

In the order you need them. Copy one, paste it in Claude (Code tab), and change what's in capital letters.

These prompts build a style from scratch. If you want the look from the video right away, use the [skill](README.md#install-the-skill).

## 1. Find an idea

**See what works**

```text
Look for other faceless animation channels with videos above 10 million views. Tell me what they share.
```

**Find a story**

```text
Find 10 absurd true stories, with a source for each. I'll pick one.
```

A good story passes three tests. The first sentence is already crazy. Something goes wrong along the way. Nobody sees the ending coming.

## 2. Write the script

**Learn the shape.** Paste the transcripts of 2 or 3 shorts you like under this prompt.

```text
Here are transcripts of shorts I like. Chart the tension of each story, line by line, and explain the shape. Don't reuse their sentences.
```

**Write it**

```text
Write a script of about one minute for YOUR STORY. Start with the craziest moment, calm down for one line to give the place and the year, then make every line worse than the one before, until an ending nobody sees coming. Short sentences, spoken English. Every sentence must be something we can draw.
```

**Test it**

```text
Attack this idea before we animate it. Where would people get bored, and why?
```

Then read the script out loud and change every line you'd never say in real life.

## 3. Set up your computer

```text
Check if this computer has a C++ compiler and FFmpeg. If something is missing, tell me what and ask before installing it. Then run a 2-second test video.
```

## 4. Define the style

Put 10 screenshots of the style you want in your folder first.

```text
Study these images and write STYLE.md using numbers: colors, line widths, light direction, camera moves. Learn the style only: do not reuse any character, outfit or scene.
```

## 5. One picture first

```text
Following STYLE.md, draw one 1080x1920 frame in C++ with YOUR CHARACTER, our own original character, in YOUR PLACE. Flat 2D character, simple 3D world, toon shading, one light source, a shadow on the ground. Put it next to one of my screenshots and list what's different.
```

**Fix one thing at a time.** A real photo helps a lot.

```text
The road is too orange. Match this real photo from 1904.
```

**Save your library**

```text
Approved. Save every character and every object in its own file, so we can reuse them in every video.
```

## 6. Expressions

```text
Make a character sheet: front and three-quarter view, 6 expressions: neutral, happy, angry, scared, sad, smug. Eyes, eyebrows and mouth must be separate parts, so we can mix them.
```

## 7. Scenes and voice

Record your voice, or use [Voicebox](https://voicebox.sh), which is free and runs on your computer. Name the file `voice.wav` and put it in your folder.

```text
Transcribe voice.wav with a timestamp for every word. Split it into 2 to 3 second scenes: what we see, the character's expression, the camera move. Show me the list before you animate.
```

## 8. Animate a draft

```text
Animate the first 15 seconds in C++ at half size, timed to the voice, with captions near the middle of the screen. Use easing on every movement: the character, the objects and the camera. The camera never fully stops. The character blinks every few seconds, his eyes move before his head, and reactions are exaggerated.
```

**Let Claude check its own work.** Do this twice.

```text
Look at the frames, pick the three weakest things, and fix them.
```

## 9. Render

```text
First, time one scene in a normal build. Then build in optimized mode, use every CPU core, and time the same scene again. Render each scene to its own file.
```

```text
Export at 1080x1920, 30 fps, with natural sound effects and music much lower than the voice.
```

## 10. Turn it into a skill

```text
Turn everything we did into a skill: the style, the library, the expressions and all my corrections.
```

## Change the style

Keep your script and your voice, and put 10 new screenshots in the folder.

```text
Study these 10 screenshots and write a new STYLE.md.
```

---

Several of these steps are adapted from the [prompts by LABS](https://github.com/paullabs/historias-em-codigo/blob/main/PROMPTS.md).
