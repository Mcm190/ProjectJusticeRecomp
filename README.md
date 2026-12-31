# Project Justice Recompiled

A static recompilation of **Project Justice** (Rival Schools 2, Capcom, 2000) for the Dreamcast, running natively on Windows and Linux. The game's SH-4 code is translated to C++ and compiled for your PC, on your PC, from your own disc.

![Batsu and Akira about to fight in the school courtyard](docs/images/fight-courtyard.jpg)

**No game code or data is in this repository or in any build of it.** You need your own dump of Project Justice (USA), T-1219N.

## Download 

Get the latest version from [Releases](../../releases/latest).

- **Windows:** unzip the `.zip` and run `ProjectJusticeRecomp.exe`.
- **Linux:** `chmod +x` the AppImage and run it.

Choose your disc image (USA, (NTSC-U v1.001)`.cue`, `.gdi`, `.chd` or `.cdi`) when it asks. It builds the game from it once: about 90 seconds on a 16-thread PC, longer on slower ones and possibly much longer on Windows. You need a graphics card with Vulkan and 1.5 GB of free space for the build. See the [known issues](#known-issues).

## Screenshots 

Ultrawide widens the view instead of stretching it. The HUD keeps its proportions, in the middle or out at the edges.

![A team-up attack at 21:9](docs/images/ultrawide-21x9.jpg)

![A fight at 32:9](docs/images/ultrawide-32x9.jpg)

Pressing both stick buttons (L3 + R3) opens the PC options at any time:

![Graphics options: resolution, aspect ratio, window mode, frame rate and HUD layout](docs/images/options-graphics.jpg)

![Controls options: four players](docs/images/options-controls.jpg)

![A team-up technique](docs/images/team-up.jpg)

![A fight in the amusement park](docs/images/amusement-park.jpg)

![The fighter select screen in Free Mode](docs/images/fighter-select.jpg) 

![A story scene](docs/images/story.jpg)

![The versus screen](docs/images/versus.jpg)

![The game's mode select](docs/images/mode-select.jpg)

The first start asks for your disc and builds the game from it:

![The launcher](docs/images/launcher.jpg)

![The game being built](docs/images/setup.jpg)

## Features

- Native game code. The console's graphics and sound chips are emulated around it, with a Vulkan renderer.
- 1x to 8x resolution, and any window shape up to 32:9. Menus and other 2D screens stay 4:3.
- The game's own 60 fps, or 120 with blended in-between frames on displays of 120 Hz or more.
- Four players, controller profiles, rumble, and keyboard.
- Memory card saves.
- All hidden characters without unlocking them, if you want: Mods, "All characters" in the PC options. It never changes your memory card, so switching it off leaves what you earned.
- Unlimited special meter, in the same place: human players never run out of power for specials and team-ups.
- [Portable](#keeping-everything-in-one-folder), if you want: saves, settings and everything else in one folder.
- `--prepare`, a setup step without a window, for launchers.

The Dreamcast has no programmable shaders, so there are none to translate: its fixed graphics functions are reproduced by the renderer's own.

## Keeping everything in one folder

Normally your save, settings and the built game are kept in your user folder. Start the game with `--data` and a folder, and it keeps them there instead: save (`vmu_a1.bin`), settings, controls, the built game, textures and mods.

**Windows:** make a text file next to `ProjectJusticeRecomp.exe`, name it `Portable.bat`, put these two lines in it, and start the game with it from then on:

```bat
cd /d "%~dp0"
start "" ProjectJusticeRecomp.exe --data data
```

**Linux:** the same as a script next to the AppImage, made executable:

```sh
#!/bin/sh
cd "$(dirname "$0")" && exec ./ProjectJusticeRecomp-*.AppImage --data data
```

To take an existing save along, copy `vmu_a1.bin` from `%APPDATA%\dreamcomp\projectjustice` (Linux: `~/.config/dreamcomp/projectjustice`) into the new `data` folder. The folder can be moved or copied. If the disc image is no longer where it was, the game says so: choose it again with Load Game.

## Building from source

You need CMake, Ninja, a C++20 compiler, SDL3, the Vulkan headers and loader, and `glslangValidator` or `glslc`.

```sh
tools/fetch_zig.sh linux
cmake -S . -B build-host -G Ninja -DCMAKE_BUILD_TYPE=Release -DPJ_ZIG_DIR="$PWD/build/zig"
cmake --build build-host
build-host/game/ProjectJusticeRecomp
```

Choose your disc image (`.cue`, `.gdi`, `.chd` or `.cdi`) in the window, or drop it there. The first start then builds the game: about 80 seconds with 16 threads, longer with fewer.

For Windows, cross-compiled from Linux:

```sh
tools/fetch_win_deps.sh && tools/fetch_zig.sh windows
cmake -S . -B build-win -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_TOOLCHAIN_FILE=cmake/zig-windows.cmake -DPJ_ZIG_DIR="$PWD/build/zig-windows"
cmake --build build-win
```

## Known issues

- RecompLauncher: the setup and settings file ([recomplauncher.json](recomplauncher.json)) and ten achievements ([tools/achievements.json](tools/achievements.json)) are written and tested on their own, but not yet inside the launcher.
- A real Windows PC with the real game: the Windows build has been played by test bots under Wine, with a game library built on Linux. CI runs the setup step on Windows with a small stand-in program.
- Setup of the Windows version under Wine or Proton. The game runs there, but the bundled compiler stops with `manifest_create Unexpected`, because Wine lacks part of `NtLockFile`. On Linux, use the Linux version.
- Playing the whole game by hand. Testing so far is scripted play in all eight modes, plus long automatic story runs.

## How it works

| Folder | What |
|---|---|
| `src/` | the port: setup, widescreen, settings |
| `gamelib/` | the glue compiled together with your game's code |
| `game/` | the translator's configuration for this disc |
| `dreamcomp/` | the framework: SH-4 translator, console hardware, renderer, launcher |
| `lib/` | the Recomp Achievements library |
| `tools/` | toolchain downloads, packaging and test bots |

Facts about the game itself are in [docs/GAME-INTERNALS.md](docs/GAME-INTERNALS.md).

## Credits and licence

Built on [dreamcomp](https://github.com/danielgomesvieira2000/dreamcomp) and dream-recomp by phobos665, which includes parts of [Flycast](https://github.com/flyinghead/flycast). Licensed under the GPL, version 2 ([LICENSE](LICENSE)). Third-party parts are listed in [dreamcomp/THIRD_PARTY_NOTICES.md](dreamcomp/THIRD_PARTY_NOTICES.md).

Project Justice is a trademark and copyright of Capcom. This is an unofficial fan project, not affiliated with or endorsed by Capcom or Sega. Screenshots are shown for identification only.

Achievements use [Recomp Achievements](lib/recomp_achievements) with rcheevos and cJSON. The licences of everything in the packages are in [licenses/](licenses).
