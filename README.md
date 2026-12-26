# Theme Hospital for Tanmatsu

Bullfrog's 1997 hospital game on the Tanmatsu badge. It uses
[CorsixTH](https://github.com/CorsixTH/CorsixTH) 0.70.3 (MIT), the open source engine for Theme Hospital, in
the fork [sebastius/CorsixTH](https://github.com/sebastius/CorsixTH/tree/why2025) (branch `why2025`). The
fork adds a software renderer (RGB565, no SDL renderer or OpenGL), reads sounds from the card when they are
needed, and lets the platform draw the cursor.
The submodule is [annejan/CorsixTH](https://github.com/annejan/CorsixTH/tree/tanmatsu-menu-background): that branch
with one change more, a main menu that takes the 640x480 background when a larger one is not installed.

This port starts from Sebastian's
[why-th](https://github.com/sebastius/why2025-tanmatsu/tree/main/apps/why-th) for the WHY2025 badge. It adds
the Tanmatsu BSP, music, about 6-9 MB more free memory, drawing on both cores, the SD log and the crash record
of the other Tanmatsu ports.

Release: [v0.1.0](https://github.com/annejan/tanmatsu-themehospital/releases/tag/v0.1.0). Also in the
badge's app store ([pull request 314](https://github.com/Nicolai-Electronics/app-repository/pull/314), merged).

Status: playable. Measured on the badge: about 30 frames a second in the first level, with music and sound.
Both cores draw the frame; the second one also runs the music. The game is drawn at 640x480 and scaled to the panel 1:1, with black bars left and right.

Music: the game's MIDI songs on an emulated OPL3 (Yamaha YMF262), with the game's own AdLib instruments, as on a
Sound Blaster 16. The emulator is [ymfm](https://github.com/aaronsgiles/ymfm). It runs on the second core and
takes about 40% of that core.

## Game data

You need the original game. The GOG version works: extract the installer with `innoextract`. This
repository does not contain any part of the game.

| On the SD card | What |
|---|---|
| `/th/hospital/` | From the original game: `DATA`, `DATAM`, `LEVELS`, `QDATA`, `QDATAM`, `SOUND/DATA`, `SOUND/MIDI`, `SOUND/SAMPLE.AD` (the music's instruments) |
| `/apps/com.annejan.themehospital/CorsixTH/` | CorsixTH's own files. An install from the app repository to the SD card puts them here; `make install-bundle` does the same over badgelink |
| `/th/CorsixTH/` | Or copy them here by hand, from `components/corsixth/CorsixTH/CorsixTH/`: `CorsixTH.lua`, `Lua`, `Bitmap`, `Campaigns`, `Levels`, `Graphics`. The app's folder comes first when both have them |
| `/th/config/CorsixTH/` | Written by the game: `config.txt` (made on the first start) and `Saves/` |
| `/th/log.txt` | The log of the last run (`log.old.txt`: the run before it) |

Without the game data or CorsixTH's files, the app shows what to copy where, and returns to the launcher on a
key.

## Controls

| Key | Action |
|---|---|
| USB mouse | As on a PC |
| Arrow keys | Move the pointer (faster while held) |
| Enter / Backspace | Left / right mouse button |
| Fn + arrow keys | Scroll the hospital |
| Fn + Esc | Go back to the launcher |
| Volume keys | Volume, 5% a press (kept in `/th/volume.txt`; 60% at the first start) |

## Building

```
git submodule update --init
make build DEVICE=tanmatsu
make install DEVICE=tanmatsu    # badgelink AppFS upload
make install-bundle             # CorsixTH's files to /sd/apps/com.annejan.themehospital/CorsixTH (about 9 MB)
make run DEVICE=tanmatsu
```

`python3 tools/bundle.py` writes CorsixTH's files as `assets` into `metadata/metadata.json`;
`python3 tools/bundle.py <app folder>` also copies them into a checkout of the app repository.
It leaves out what the game never opens on the badge: the sources of the pictures, the tools that make them
and the menu backgrounds for 720 and 1080 lines (`SKIP` in the script).

ESP-IDF v6.0.2. `host/` builds the same code as a PC program for tests without the badge (see the comments
in `host/CMakeLists.txt`).

## Licence

The port is MIT, as CorsixTH and why-th (`main/crash.c` and `main/crash.h`: BSD-2-Clause). The app also
contains ymfm (BSD-3-Clause), Lua, LPeg, LuaFileSystem, FreeType, the badge support package, pax-gfx and
ESP-IDF. `LICENSE` lists which part is under which licence and has every licence text;
`tools/make-license.sh` writes it. The app repository package also brings CorsixTH's own files (MIT); never any
part of Theme Hospital itself.
