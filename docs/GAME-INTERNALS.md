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
| `0x0C301F9D`, `0x0C30249D` | u8 | power stock of the left and right side, 0 to 5 | written and seen to work |
| `0x0C303A80`, `0x0C303B00` | u8 | 1 while the computer plays the left / right side | six modes, both sides |
| `0x0C2FC087` | u8 | 1 in a player's game, 0 in the attract demo | observed |
| `0x0C2FC08A` | u8 | story episode, from 0 | observed for five episodes |
| `0x0C2FC092` | u8 | 1 while the fighters can move | observed |
| `0x0C2FC093` | u8 | 1 round running (from the introductions on), 2 round over | observed |
| `0x0C2FC0B4` | u8 | rounds the player has won in this match | 1, 2 in won matches; stayed 0 in a lost one |
| `0x0C2FC0B5` | u8 | the same for player 2 (or the computer) | 1, 2 in a lost match |
| `0x0C2FC090` | u8 | becomes 1 when the ending starts | three story runs; never in a lost one |
| `0x0C2FC089` | u8 | 1 in a tournament | observed |
| `0x0C2FC3BC` | u8 | matches the player has won | counts up when a match is won; stayed 0 in a lost one |
| `0x0C2FC0AC`, `0x0C2FC0AD` | u8 | how the first and second won rounds ended | changes with each win; the codes are not decoded |

## Unlocks

Read from the code (Ghidra) and checked in play, 2026-12-24.

| Address | Meaning |
|---|---|
| `0x0C300FD4`, 0x100 bytes | the system save, as it goes to the memory card (scrambled with a random seed there) |
| `0x0C301014` (save + 0x40), u16 | characters earned; `0x0C030CAC` adds to it after a story clear, from the table at `0x0C18327C` |
| `0x0C301016` (save + 0x42), u16 | endings seen; also what the ending gallery shows |
| `0x0C2FBF02`, u16 | working copy of save + 0x40, made by `0x0C02083E` after a load, a story clear or an option change. Never copied back |
| `0x0C2FC120`, u16 | characters from the other players' cards |

`0x0C033136` (r4 character) and `0x0C033126` (r4 bits) answer "is it unlocked" from the working copy, for every select screen. The attract demo picks its fighters with it too.

| Bit | Character (id) | Bit | Character (id) |
|---|---|---|---|
| 0 | none: the seventh school's story, after an ending with each of the other six | 7 | Demon Hyo (27), when all endings are seen |
| 1 | Wild Daigo (28) | 8 | Hinata's second version (42) |
| 2 | Powered Akira (17) | 9 | Shoma's second version (44) |
| 3 | Vatsu (29) | 10 | Boman's second version (49) |
| 4 | Kurow (15) | 11 | Roy (7) |
| 5 | Hyo (16) | 12 | Tiffany (8) |
| 6 | Burning Batsu (26) | | |

Bits 8-10 also come after 16 finished Arcade runs, story or free (counter at save + 0x44, `0x0C030DC4`; from the code, not played). The second versions have no cell of their own: hold Start while choosing the character.

The "All characters" switch (`src/unlock.cpp`) sets bits 1-12 of the working copy every vblank and touches nothing else. Off again, it copies the saved word back, as the game does. Achievement rules that read the working copy get the saved word. Checked: an autosave with the switch on and one with it off hold the same 0x100 bytes.

## Special meter

A match starts with 3 of 5 power; a team-up takes 2. Training has its own refill.

The "Unlimited special meter" switch (`src/meter.cpp`) writes 5 to the power stock of every side a human plays, each vblank, while `0x0C2FC087` and `0x0C2FC092` are 1. The computer flags are only complete by then: outside story they are set in the frame the fighters start to move, not during the introductions.

Checked on 2026-12-31 with scripted players: story on either controller, versus, training, and league with a player against the computer keep the human side at 5. The computer's side, a league match between two computers and the attract demo have the same values as with the switch off. In one versus match, eight team-ups in a row came out, against one with the switch off.
