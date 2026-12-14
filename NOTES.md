# NOTES: Theme Hospital (CorsixTH) on the Tanmatsu

## The human's answers (2026-12-14)
- Engine: CorsixTH with sebastius's fork (branch `why2025`: RGB565 software renderer, sounds from the card on
  demand, a cursor the platform draws). Start from why-th (sebastius/why2025-tanmatsu `apps/why-th`, be56e31).
- Own repository (tanmatsu-themehospital), not a fork of why2025-tanmatsu. Fixes and speed-ups that are
  not about the Tanmatsu go back to sebastius as pull requests (CorsixTH fork, why2025-tanmatsu).
- Game data: GOG installer `setup_theme_hospital_v3_(28027).exe`, extracted with innoextract. Put on the
  card with a card reader.

## Decisions
- Data on the card, same layout as why-th, so one card works for both:
  `/sd/th/hospital/` (DATA, DATAM, LEVELS, QDATA, QDATAM, SOUND/DATA, SOUND/MIDI), `/sd/th/CorsixTH/`
  (CorsixTH.lua, Lua, Bitmap, Campaigns, Levels, Graphics from the fork), `/sd/th/config/` (written by
  the game), `/sd/th/log.txt` (SD log).
- Submodules pinned at why-th's commits: CorsixTH 10ee507, Lua 1ab3208, LPeg 73a9693, LuaFileSystem 7c6e1b0.
  port-kit: annejan/tanmatsu-port-kit ae58c7b, only `tpk_badge_hid` and `tpk_sdlog` (the app stays MIT).
- Crash record: tanmatsu-lara `main/crash.c` (BSD-2-Clause, a1c7817), not tpk_crashlog (GPL).
- BSP: badge-bsp =2.0.3 from the registry. why-th's `bsp_display_get_rotation()` (WHY2025 BSP only) becomes
  `bsp_display_get_default_rotation()`.
- Video: 640x480 RGB565, PPA rotates to the panel at scale 1 (800x480 landscape: 80 px black left and right).
- Tasks: game on core 0 (`th`, 64 KB internal stack); present, input, audio on core 1 (from why-th).
- L2 cache 256 KB (sdkconfigs/tanmatsu); why-th keeps 2 x 20 KB draw bands in internal RAM.

## Badge protocol
- Claim with `badge_claim` (sd_folders: `th`), install with `appfs_install`, release after.

## Builds
| # | Commit | What changed | Result |
|---|---|---|---|
| 1 | 8584292 | why-th on badge-bsp 2.0.3, SD log, crash record | Plays (human: sound effects work, looks good, feels OK). First frame 16 s after start; menu 27-28 fps; first level 16-22 fps (why-th on the WHY2025: ~15.5). Free PSRAM fell to 2017 KB in the level after 2 min: memory is the risk. Exit with Fn+Esc clean. |

## AppFS
- 2026-12-14: OpenDUNE (com.annejan.opendune) deleted for room, the human's choice. Theme Hospital: 28 pages.

## Lessons for the skill
- A sibling port of the same game for another ESP32-P4 badge (why-th for the WHY2025) built for the
  Tanmatsu on its first try: one BSP call (`bsp_display_get_rotation`) was the only difference from badge-bsp
  2.0.3. Source: main/platform.c. Badge: no. Belongs: port-game other-ports.md.
- CorsixTH's first level runs faster on the Tanmatsu (16-22 fps) than on the WHY2025 (~15.5 fps) with the
  same code; the Tanmatsu's PSRAM runs at 200 MHz against 150. Source: /sd/th/log.txt of build 1. Badge: yes.
  Belongs: port-game storage-memory.md.
