# Project Justice (USA) internals

Disc T-1219N V1.001. `1ST_READ.BIN`: 3,011,944 bytes, SHA-1 `02b51d3b4993396721b66eb4602dd267d243d5f5`, linked at `0x0C010000`.

## Projection

`0x0C148CC0` (r4 field of view, fr4 aspect, fr5 near, fr6 far) sets the only 3D projection. All six callers pass 7464, 4/3, 3, 100000, once per scene. The port multiplies the aspect (`src/widescreen.cpp`). Scenery is complete to 32:9 in the stages looked at.

## 2D pieces

In 1,800 captured frames over six modes, 2D pieces were always hardware sprites (PCW type 5) or polygons with packed colour (PCW bits 4-5 = 0), and 3D polygons never were. `HudRule::is_2d` uses this. Depth does not work here: each letter of a string has its own, slightly different depth.

## Fade from the previous picture

Some cuts fade out the last picture: one render goes to `FB_W_SOF1 = 0x01712000` (bit 24: texture memory), then a full-screen sprite shows it (RGB565, 640 wide, texture `0x712000`). The engine writes just these renders to video memory (`write_texture` in `boot_main.cpp`).

## Memory

| Address | Size | Meaning | Confidence |
|---|---|---|---|
| `0x0C301ED2`, `0x0C3023D2` | u16 | health of players 1 and 2, full = 200 (player structs are 0x500 apart) | written and seen to work |
| `0x0C301F9D`, `0x0C30249D` | u8 | power stock | matches the screen |
| `0x0C2FC087` | u8 | 1 in a player's game, 0 in the attract demo | observed |
| `0x0C2FC08A` | u8 | story episode, from 0 | observed for five episodes |
| `0x0C2FC093` | u8 | 1 round running, 2 round over | observed |
| `0x0C2FC0B4` | u8 | rounds the player has won in this match | 1, 2 in won matches; stayed 0 in a lost one |
| `0x0C2FC0B5` | u8 | the same for player 2 (or the computer) | 1, 2 in a lost match |
| `0x0C2FC090` | u8 | becomes 1 when the ending starts | three story runs; never in a lost one |
| `0x0C2FC089` | u8 | 1 in a tournament | observed |
| `0x0C2FC3BC` | u8 | matches the player has won | counts up when a match is won; stayed 0 in a lost one |
| `0x0C2FC0AC`, `0x0C2FC0AD` | u8 | how the first and second won rounds ended | changes with each win; the codes are not decoded |
