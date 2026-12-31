Project Justice (Dreamcast, USA) as a native Windows and Linux program. You need your own disc dump; no game code or data is included.

**New in 1.2.0**

- **Unlimited special meter**, in the Mods tab of the PC options (L3 + R3): human players always have full power for specials and team-ups, in every mode. The computer's meter is left alone. Off by default. (#4)
- **Everything in one folder:** started with `--data` and a folder, the game now keeps your controls there too, next to the save, settings and built game. [How to set it up](https://github.com/Mcm190/ProjectJusticeRecomp#keeping-everything-in-one-folder). (#4)

**New in 1.1.1**

- **Fixed: the game ran slowly, with crackling and distorted sound**, on displays between 60 and 120 Hz (75 and 100 Hz, for example). It showed two pictures per frame there, more than such a display can take, and waited for it. In-between frames are now only used from 120 Hz up.
- When a display or PC can't keep up, the game now leaves pictures out instead of slowing down. This also covers 50 Hz displays and "120" chosen on a 60 Hz one. (#2)

**New in 1.1.0**

- **All characters**, in the Mods tab of the PC options (L3 + R3): makes every hidden character selectable. It is off by default and never changes your memory card, so switching it off leaves only what you have earned.

Updating: the game is built from your disc once more. Your settings and memory card stay.

**Getting started**

- **Windows:** unzip and run `ProjectJusticeRecomp.exe`.
- **Linux:** `chmod +x` the AppImage and run it.

The first start asks for your disc image (`.cue`, `.gdi`, `.chd` or `.cdi`) and builds the game from it, once. That takes about 90 seconds on a 16-thread PC, longer on slower ones and possibly much longer on Windows. It needs 1.5 GB of free space and a graphics card with Vulkan.

Press both stick buttons (L3 + R3) in game for the PC options:

- 1x to 8x resolution, windowed or fullscreen
- widescreen and ultrawide up to 32:9, with the HUD in the middle or at the edges
- 120 fps with blended in-between frames, on displays of 120 Hz or more
- controller profiles for four players, rumble and volume
- all hidden characters, without unlocking them, and unlimited special meter

**Known issues**

- Building the real game on a Windows PC has not been tested yet; that step has only been run there with a small stand-in program. If it fails, `setup.log` in the game's data folder says why.
- The Windows version's setup does not work under Wine or Proton. On Linux, use the AppImage.
- RecompLauncher support and achievements are included but have not been tried inside the launcher.
- Testing so far was mostly by scripted players, including a full story run to the credits.
