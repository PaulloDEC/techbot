<img width="817" height="161" alt="techbot_logo" src="https://github.com/user-attachments/assets/c5611e52-1a18-4718-9926-dda3906753e1" />

# Techbot - An Enhanced PC Port of "Duke Nukem"

**AI Disclosure: Pretty much the entire project was created by Claude AI. Widescreen-enhanced backdrop artwork and custom HUDs are the exception.**

Techbot is a native, modern PC version of the original **Duke Nukem**, Apogee's 1991 DOS platformer. It's named after Dr. Proton's robot henchmen, and runs all three episodes directly on Windows and Linux. Play the game the classic way, or take advantage of widescreen, smooth motion, controller support, quicksaves and custom levels.

It also comes with **[Shrapnel](#shrapnel---a-modern-level-editor-for-duke-nukem)**, a brand new level editor for making your own levels and episodes.

**Jump to:** [Getting started](#getting-started) · [What's new](#whats-new) · [Shrapnel, the level editor](#shrapnel---a-modern-level-editor-for-duke-nukem) · [Under the hood](#under-the-hood)

| | | |
| :---: | :---: | :---: |
| <img width="3840" height="2160" alt="Screenshot (21)" src="https://github.com/user-attachments/assets/948b3aab-d7c7-4187-815e-73f2da19bf20" /> | <img width="3840" height="2160" alt="Screenshot (22)" src="https://github.com/user-attachments/assets/a434daa6-bed2-4371-a1fd-d3ceaf4331a1" /> | <img width="3840" height="2160" alt="Screenshot (23)" src="https://github.com/user-attachments/assets/83e6a2dc-1be3-4d45-af7c-fb6bb2e99d8d" /> |
| *Re-experience the 1991 classic* | *Loads of new control and visual options* | *A more accessible way to play* |

## Getting started

One download includes both Techbot and Shrapnel.

**You'll need:**

- A 64-bit Windows or Linux PC
- Your own copy of Duke Nukem **version 2.0**, with any or all of its three episodes. This is the version that calls itself "Duke Nukum" on screen. Other versions probably won't work.

No game data is included.

1. **Find your Duke Nukem folder**: the one with `DN1.EXE`, `DN2.EXE` or `DN3.EXE` in it. All three episodes can share one folder.
2. **Download the latest release** for your system from the [Releases](../../releases) page.
3. **Unzip everything into your Duke Nukem folder.**
4. **Run `techbot.exe`** (Windows) or `techbot` (Linux) to play, or `shrapnel.exe` / `shrapnel` to make levels.

The new features need the game mode to be set to **Enhanced**. In version 1.0.2 and earlier, a new install starts in **Original** mode, so switch it over in the options. Techbot never changes the original game's program or data files.

**Linux:** SDL2 needs to be installed (`sudo apt install libsdl2-2.0-0` on Ubuntu and Pop!_OS). The build needs a system from around Ubuntu 22.04 or newer. **Steam Deck** hasn't been tested yet.

**If it doesn't start:**

- **"No DN1.EXE, DN2.EXE or DN3.EXE found"** means Techbot isn't in the game folder, or your copy isn't version 2.0. The supported files are exactly 54,688 bytes (`DN1.EXE`), 54,595 bytes (`DN2.EXE`) and 54,439 bytes (`DN3.EXE`).
- **A missing `VCRUNTIME140.dll` or `MSVCP140.dll`** means Windows needs Microsoft's free Visual C++ Redistributable (x64).
- For anything else, look in `TECHBOT.LOG` in the game folder.

## What's new

**Original mode** plays exactly like the DOS game. **Enhanced mode** adds everything below, and most of it can be adjusted to taste.

**The big ones**

- **Widescreen.** Play in 4:3, 16:9 or an ultrawide view that fills your display, with backdrops extended by hand, by a human.
- **Smooth motion.** In-between frames at up to your display's full refresh rate, while the game runs at its original speed.
- **Modern controls.** Full controller support, including menus and name entry, with keys and buttons you can remap. On-screen prompts show your controller's own button names.
- **Quicksave and quickload.** Save anywhere, with F5 and F9 or the bumpers. The original's hallway saves are still there too.
- **Custom levels and episodes.** Play levels made in Shrapnel, straight from the main menu.

| <img width="550" alt="Duke Nukem in Techbot, comparing the HUD options" src="https://github.com/user-attachments/assets/daafa249-1587-47f8-a6c4-5528030ee3fc" /> |
| :---: |
| *Play your way with various HUD and aspect-ratio options* |

**Also included**

- Four HUD styles: Classic, Slim Overlay, Slim Fixed or Off (Tab toggles it as you play)
- Three sound styles: Classic, Improved (sounds can overlap) or Wacky (it's bad, but too funny not to keep)
- Switching between episodes without leaving the game
- Cursor-driven menus, with the original letter keys still working
- Volume control, crisp scaling, high-DPI support and Alt+Enter for fullscreen
- Support for patches to the original levels, made in Shrapnel

**To play custom levels**, put `.LEV` and `.EPI` files in the `LEVELS` folder inside your game folder, then choose **U)ser levels** on the main menu. Patches (`.PAT`) go in the `PATCHES` folder.

## Good to know

- In the wider views, enemies in the extra space are awake and active, which changes the game slightly.
- Smooth motion adds a little display delay, up to about 60 milliseconds. Turn it off for the snappiest response.
- There's one quicksave slot per episode.
- A few full-screen pictures don't have widescreen versions, so they appear in 4:3.
- Settings and saves live in the game folder, so keep it somewhere writable (not Program Files).
- **Found a bug?** Please [open an issue](../../issues) and attach `TECHBOT.LOG`. If Techbot crashed on Windows, `TECHBOT.DMP` helps too.

---

<img width="945" height="161" alt="shrapnel_logo" src="https://github.com/user-attachments/assets/97191597-e546-453d-98e5-d58d6cc2727a" />

# Shrapnel - A Modern Level Editor for "Duke Nukem"

**AI Disclosure: Pretty much the entire project was created by Claude AI. The logo and the example level are the exceptions.**

Shrapnel is Techbot's companion: a brand new level editor, named after the game's first episode, *Shrapnel City*. Edit the existing levels, or build entirely new levels and episodes, in a clean, modern interface. It's built on the same code as Techbot, so what you see in the editor is exactly what the game will draw.

| | | |
| :---: | :---: | :---: |
| <img width="3840" height="2040" alt="shrap_1" src="https://github.com/user-attachments/assets/2d0a5e28-6a2d-481c-9582-df86cf562876" /> | <img width="3840" height="2040" alt="Screenshot 2026-12-26 201005" src="https://github.com/user-attachments/assets/bb7a66f9-fc1e-4b5f-8f9a-edce58550bd6" /> | <img width="3840" height="2040" alt="Screenshot 2026-12-26 201035" src="https://github.com/user-attachments/assets/66dd6d33-7854-4244-be2a-2e423e8442b6" /> |
| *Modern, user-friendly interface* | *Explore the game's original levels* | *Learn from the included sample level* |

## Making your first level

If you've set up Techbot, Shrapnel is already in your game folder.

1. **Run `shrapnel.exe`** (Windows) or `shrapnel` (Linux).
2. **Choose "New level"** under **Techbot Compatible** and pick an episode's art. You'll start with a small room that already has a player start and an exit. To look around something finished first, choose **"Open the example level"** instead.
3. **Press F4** to play from wherever your mouse is, right inside the editor, or **Ctrl+F5** to play the level in Techbot.
4. **Press Ctrl+S** and save it in the `LEVELS` folder inside your game folder. It then appears in Techbot under **U)ser levels**.

**Linux:** the Open and Save windows also need `zenity` to be installed.

## What it can do

**The big ones**

- **Drawn by the game itself.** Tiles, backdrops and all 94 actors appear exactly as they do in the game.
- **Instant playtesting.** Play from anywhere in the level without leaving the editor, then come straight back.
- **Level checking.** Shrapnel looks for missing exits, locks without keys and other problems, and explains each one.
- **Reachability.** It can show where Duke can get to, where he'd get stuck, and one way to the exit.
- **Whole episodes.** Reorder levels by drag and drop, choose backdrops (including your own pictures), and write Dr. Proton's messages and the ending.
- **Techbot or DOS.** Make levels and episodes for Techbot, or an episode that the original DOS game can play.

**Also included**

- Painstakingly named, grouped and searchable tiles
- Select, Move, Magic select, Pencil, Eraser, Line, Rectangle, Fill and Pick tools
- Cut, copy, paste, flips, find and replace, layer protection and full undo history
- Patches that change the original levels without touching your game files
- Prefabs: save a piece of a level and use it again
- Dark and light themes, your choice of accent colour and an adjustable interface size
- Remappable keyboard shortcuts
- A guided tour, and autosave every two minutes

## Current status

- Shrapnel is at version 0.5.0 and still in development. Bug reports are very welcome in [the same place as Techbot's](../../issues). Attach the level if you can.
- Levels are always 128 x 90 tiles, the same as in the original game.
- DOS episodes always have ten levels, with the backdrops, notes and ending fixed by the original program.
- There aren't any ready-made prefabs yet, but you can make your own.
- Quicksave and quickload are off while playtesting inside the editor.

---

# Under the hood

Everything below is for the curious. You don't need any of it to play, or to make levels.

## How Techbot was made

### Taking it apart

`DN1.EXE` is a compressed 16-bit DOS program written in Turbo C. It was unpacked, then disassembled with purpose-built tools that follow the code from its starting point. Some routines, such as those for the enemies, are only reached through a list the game builds as it runs, so the tools had to learn to find those too.

Episodes 2 and 3 turned out to be the same program with different text and data, so understanding one meant understanding all three.

### Rebuilding it

A converter turned the disassembly into rough C, and every function was then rewritten as readable, structured C with proper names. SDL2 handles the window, sound and controllers.

The game's drawing code runs on an exact emulation of the EGA graphics card it was written for. Graphics, levels, sounds, text and tables are read from your own copy of the game, including from inside the EXE itself.

### Checking it against the original

The **original** program runs in an emulated DOS PC, and Techbot plays the same input beside it. After every frame, a tool compares every game variable, the whole level map and every pixel on screen.

- Episode 1's built-in demo matches for all 2,635 frames, and the demos for Episodes 2 and 3 match too.
- Levels are also played with random input in both versions and compared in the same way.

The title screens, story pages and endings can't be covered by this method, so they were checked against the disassembly by hand. The full results are in [`docs/VERIFICATION.md`](docs/VERIFICATION.md), and the original bugs that were deliberately kept are in [`docs/QUIRKS.md`](docs/QUIRKS.md).

### The new parts

Techbot's enhancements are built around that verified core, which stays untouched in Original mode.

- **Smooth motion** draws in-between pictures from the positions of everything in the game at each step.
- **Widescreen art** is stored only as the differences from the original pictures, so none of the game's own artwork is distributed.
- **Quicksave** takes a snapshot of the entire game. A test saves, plays on and goes back, to check that everything replays identically.

## How Shrapnel was made

Shrapnel is written in C++17 with Dear ImGui on SDL2, and Techbot's decompiled game code is compiled straight into it. That's the key design choice. Shrapnel doesn't have its own idea of what a tile, an actor or a jump looks like: it asks the game.

- **Drawing.** The map is drawn by the game's own drawing code.
- **Playtesting.** The real game runs inside the editor's window, on the map you're editing. Nothing has to be saved first.
- **Reachability.** The search runs the game's own movement code, frame by frame, to find everywhere Duke can get to.
- **Checks.** These are built on the same rules the game uses.

A self-test draws every original level both ways and compares the pixels, saves and reloads every type of file, tries every tool against undo and redo, and runs the checks on deliberately broken levels.

## For developers

On Windows, with Visual Studio 2022 and the SDL2 VC package:

```
cmake -B build -A x64 -DCMAKE_PREFIX_PATH=C:/libs/SDL2-2.30.9
cmake --build build --config Release
build\Release\techbot.exe --dir C:\games\duke1
build\Release\shrapnel.exe --dir C:\games\duke1
```

On Linux, run `make`, then `./build/techbot --dir <game folder>` or `./build/shrapnel --dir <game folder>`. Add `--selftest` to Shrapnel's command to run its self-test. Full instructions, and every feature in detail, are in [BUILDING.md](BUILDING.md).

| Path | Contents |
| --- | --- |
| `src/` | The decompiled game and Techbot's enhancements, shared with Shrapnel |
| `shrapnel/` | The level editor |
| `widescreen/` | The widescreen art |
| `resources/` | Icon, version info and Slim HUD art |
| `tools/` | Unpacker, disassembler, emulator, comparison tools and release scripts |
| `docs/` | File formats, function map, quirks, test results and the annotated disassembly |

A file-by-file guide is in [`docs/SOURCE_LAYOUT.md`](docs/SOURCE_LAYOUT.md).

## Credits

- **Duke Nukem** (1991) by Todd Replogle, Allen H. Blum III, George Broussard, Scott Miller and Jim Norwood, published by Apogee Software.
- **Techbot and Shrapnel:** Built with Claude AI, guided and tested by PaulloDEC.

## Licence

Techbot and Shrapnel's own code is released under the [MIT licence](LICENSE). PaulloDEC's own artwork is released under [CC0](https://creativecommons.org/publicdomain/zero/1.0/), so you can use it however you like.

Both programs use SDL2 (zlib licence) and stb_image (public domain). Shrapnel also uses Dear ImGui (MIT), miniz (MIT), and the fonts Inter (SIL Open Font License 1.1) and Material Symbols Rounded (Apache License 2.0).

Neither licence covers the original game or its data, which belong to their respective owners. This is an unofficial fan project, not affiliated with or endorsed by them.
