<img src="docs/img/icon.png" alt="Animated Story Shorts icon" width="128">

# Animated Story Shorts

The free skill and prompts from my YouTube video on making animated shorts with Claude. No video generator, no credits.

| <img src="docs/img/headless-chicken.jpg" alt="A farmer and his headless chicken" width="250"> | <img src="docs/img/eiffel-tower.jpg" alt="A con man selling the Eiffel Tower" width="250"> | <img src="docs/img/marathon-car.jpg" alt="A marathon runner riding in a car" width="250"> |
|:---:|:---:|:---:|
| **18 months, no head** | **Sold the Eiffel Tower** | **Won by riding in a car** |

Three true stories from the video, all drawn in code. Here are the characters you get:

![The 37 characters](docs/img/cast.jpg)

![The 20 expressions](docs/img/expressions.jpg)

| What you want | Where |
|---|---|
| **The prompts from the video** | [PROMPTS.md](PROMPTS.md) |
| **The skill** | [How to install it](#install-the-skill) |
| **The story structure** | [STORY.md](skills/animated-story-shorts/references/STORY.md) |

## Two ways to use this

- **With the prompts.** You follow the video step by step and build your own style from scratch.
- **With the skill.** The look is ready: flat 2D characters in a 3D world. It comes with 37 characters, 20 expressions, sets, camera, captions, music and three full stories to study.

**The three full stories inside the skill:** the marathon, Otis and the emu war.

![Fred Lorz, the runner who came by car](docs/img/marathon.jpg)
![Otis, the man who cut his own rope](docs/img/otis.jpg)
![The war against the emus](docs/img/emus.jpg)

## Install the skill

You need Claude with a paid plan, a C++ compiler and FFmpeg. The last two are free.

**The easy way.** Open the Claude app, go to the Code tab, make an empty folder and paste this:

```text
Install the skill from this repository: https://github.com/LeoDM5/animated-story-shorts. Check if this computer has a C++ compiler and FFmpeg. If something is missing, tell me what and ask before installing it. Then make a proof image of the simple template and show it to me.
```

**With commands**, in Claude Code:

```bash
claude plugin marketplace add LeoDM5/animated-story-shorts
```

```bash
claude plugin install animated-story-shorts@animated-story-shorts --scope user
```

Then close Claude and open it again.

## Make your first short

```text
Use the animated-story-shorts skill. Find 10 absurd true stories, with a source for each. I'll pick one.
```

Claude writes the script, waits for your voice recording, builds the scenes, shows you proof images, and only then renders. If one scene looks bad, it redoes just that one.

## Good to know

- Tested on a Mac. The Windows and Linux commands are included but not tested yet.
- The final render is the slow part. In our test on a Mac with 8 of its 12 cores, the 9-second sample took 18 minutes at full size (about 4 seconds per frame). Work with proofs and drafts first. If a render stops, the same command picks up where it left off.
- Word timing works out of the box in English. For more accuracy, install [whisper.cpp](https://github.com/ggml-org/whisper.cpp), which is free.
- Claude can get facts wrong. Check your story before you post it.

## Credit

This is a modified version of [Histórias em código](https://github.com/paullabs/historias-em-codigo) by **[LABS](https://github.com/paullabs)**, who made the engine, the characters, the sets and the Otis and emu stories. Go watch [their video](https://www.youtube.com/watch?v=bcSQOIU7Jrk).

What I changed: everything you read and type is in English, the voice timing understands English, and I added my marathon story, my prompts and the story structure. Inside the engine, the function names and code comments are still in Portuguese. [PARTS.md](skills/animated-story-shorts/references/PARTS.md) explains them.

The style is inspired by story channels like [Ricks Clips](https://www.youtube.com/@RicksClips3000). None of their videos, frames, audio or characters are in here. Learn from the style, and tell your own stories.

You can use this for your videos, including monetized ones. You can't sell it. See the [LICENSE](LICENSE).
