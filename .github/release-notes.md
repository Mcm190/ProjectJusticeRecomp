Project Justice (Dreamcast, USA) as a native Windows and Linux program. You need your own disc dump; no game code or data is included.

**New in 1.1.0**

- **All characters**, in the Mods tab of the PC options (L3 + R3): makes every hidden character selectable. It is off by default and never changes your memory card, so switching it off leaves only what you have earned.

Updating from 1.0.0: the game is built from your disc once more. Your settings and memory card stay.

**Getting started**

- **Windows:** unzip and run `ProjectJusticeRecomp.exe`.
- **Linux:** `chmod +x` the AppImage and run it.

The first start asks for your disc image (`.cue`, `.gdi`, `.chd` or `.cdi`) and builds the game from it, once. That takes about 90 seconds on a 16-thread PC, longer on slower ones and possibly much longer on Windows. It needs 1.5 GB of free space and a graphics card with Vulkan.

Press both stick buttons (L3 + R3) in game for the PC options:

- 1x to 8x resolution, windowed or fullscreen
- widescreen and ultrawide up to 32:9, with the HUD in the middle or at the edges
- 120 fps with blended in-between frames, on displays faster than 60 Hz
- controller profiles for four players, rumble and volume
- all hidden characters, without unlocking them

**Known issues**

- Building the real game on a Windows PC has not been tested yet; that step has only been run there with a small stand-in program. If it fails, `setup.log` in the game's data folder says why.
- The Windows version's setup does not work under Wine or Proton. On Linux, use the AppImage.
- RecompLauncher support and achievements are included but have not been tried inside the launcher.
- Testing so far was mostly by scripted players, including a full story run to the credits.
