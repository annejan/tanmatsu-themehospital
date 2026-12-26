# NOTES: Theme Hospital (CorsixTH) on the Tanmatsu

## The human's answers (2026-12-14)
- Engine: CorsixTH with sebastius's fork (branch `why2025`: RGB565 software renderer, sounds from the card on
  demand, a cursor the platform draws). Start from why-th (sebastius/why2025-tanmatsu `apps/why-th`, be56e31).
- Own repository (tanmatsu-themehospital), not a fork of why2025-tanmatsu. Fixes and speed-ups that are
  not about the Tanmatsu go back to sebastius as pull requests (CorsixTH fork, why2025-tanmatsu).
- Game data: GOG installer `setup_theme_hospital_v3_(28027).exe`, extracted with innoextract. Put on the
  card with a card reader.

## Questions for the human (open)
- None.

## Release 0.1.0 (2026-12-15)
- Local release build played by the human, tag v0.1.0, CI binary (1777904 bytes) installed and played by the
  human. App repository: https://github.com/Nicolai-Electronics/app-repository/pull/314 (branch
  add-themehospital-0.1.0 on annejan/app-repository; verify_metadata and license/cla pass). Merged 2026-12-15.
- Store checked from the host (2026-12-16): all 402 assets at https://apps.tanmatsu.cloud/v1/repository/
  com.annejan.themehospital/ are the same as the local files (15689857 bytes), themehospital.bin has the SHA-256
  of the v0.1.0 release asset. Longest asset URL 141 characters (the launcher's buffer: 256). Not tested: the
  install in the launcher itself.
- Merged by sebastius: CorsixTH #1 and #2, why2025-tanmatsu #1 and #2. The submodule points at
  sebastius/CorsixTH why2025 again (e3ce36c: the same tree as our 0788d71).

## Asset trim (2026-12-26, the human: "why are we installing 1080 and 720 assets", "let's go PR time")
- The package had 402 files, 15689857 bytes. tools/bundle.py now leaves 48 of them out (`SKIP`): 354 files,
  9252515 bytes. All 48 are in `Bitmap/`, 6437735 bytes:
  - 34 `.bmp`, 3412112 bytes: the sources of the `.dat` files (mainmenu1080, 720 and 480, the sprites of aux_ui
    and tree_ctrl, bootstrap_font). No code opens a `.bmp`.
  - `mainmenu1080.dat` and `mainmenu720.dat`, 2995200 bytes. Their `.pal` files stay: Lua/graphics.lua:132-134
    loads all three by name.
  - `bootstrap_font.dat` and `.tab`, 6318 bytes: that font is compiled into the binary (Src/bootstrap.cpp,
    TH.GetBuiltinFont); only `bootstrap_font.pal` is read.
  - The tools: 6 `.lua`, 3 `.spec`, `readme.txt`, 24105 bytes.
- The two large menu pictures can be asked for on the badge: Settings, Resolution offers 1280x960 and more, the
  platform takes any size, and config.txt keeps it, so the next start loads mainmenu720.dat (loadRaw asserts on
  the file). So the fork got a fallback (the human: "yes plz"): annejan/CorsixTH `tanmatsu-menu-background`
  (ba0c15b4, Lua/ui.lua): a picture that is not there is not selected, the 640x480 one is drawn scaled. The
  submodule points there until https://github.com/sebastius/CorsixTH/pull/3 is merged. ui.lua is an asset: the
  binary is still v0.1.0's.
- Proof, host build (host/, demo data, strace of every open): start, main menu, campaign into the level, load
  window, map editor, settings, another language, 1280x960 by start and by the settings. Full tree at 640x480:
  none of the 48 files is opened. Trimmed tree: the only missing file asked for is mainmenu720.dat, by the new
  check, at 1280x960. And grep: the 48 names appear in no Lua or C++ source but comments of Src/bootstrap.cpp.
  The Bitmap folder is never listed, only opened by name.
- Kept, not proven unused: all 24 languages, Levels and Campaigns (the menus list them), Graphics/
  file_mapping.txt (read with use_new_graphics), Lua/debug_script.lua, the map editor.
- Version 0.1.0 stays, revision 2 (metadata and Makefile): the binary is the v0.1.0 release asset, byte for
  byte. The store shows an update by the version text, so installed copies are not asked to load 9 MB again;
  they keep the old ui.lua and the old pictures, which fit each other.
- The host program can crash (segmentation fault) some seconds after a change of resolution in the settings,
  with the full tree too: not looked into.
- Badge (2026-12-26): the store install on the card (/sd/apps/com.annejan.themehospital, installed by the human
  that night) made into the trimmed set with badgelink: the 48 files deleted, the new ui.lua and metadata.json
  uploaded. Autotest debug build (unattended): "CorsixTH's files: /sd/apps/.../CorsixTH.lua", loaded the newest
  test autosave, 14.8-21.2 fps with music and a save each game day, free PSRAM 8.4-8.8 MB, left by itself
  ("CorsixTH exits (0)"), no error line. The human, about a hospital they saw at that time: "I'm seeing a ospital", "no I moved
  the mouse .. it worked" (binary: the autotest build, by the session's timing). Not run yet: a start at
  1280x960 on the badge (binary ready), a start of the release binary on the trimmed set.
- Store: https://github.com/Nicolai-Electronics/app-repository/pull/369 (branch update-themehospital-0.1.0-r2 on
  annejan/app-repository; verify_metadata and license/cla pass).
- `badgelink_mode` was refused in that session (permission system) after the autotest run, so the badge stayed
  in the launcher in debug mode with the autotest build in AppFS until another session's slot ended in
  BadgeLink mode. Then: the v0.1.0 release binary back in AppFS (revision 2, CRC checked), not started.
- Left on the badge: /sd/apps/com.annejan.themehospital as the store would install revision 2 (354 files under
  CorsixTH counted, ui.lua and metadata.json compared with the host's; no LICENSE there, as before), the
  release binary in AppFS and on the card. Still open: a start of the release binary on this set by a person,
  and a start at 1280x960 on the badge (scratch build with that size in the autotest settings; host only so
  far).
- AppFS for the test: Cannon Fodder deleted (the human: "just remove anything that is also on SD"; it starts from
  its card copy).

## The human's answers (2026-12-15, "yes plz on all of it")
- Repository pushed: https://github.com/annejan/tanmatsu-themehospital (public; CI passes on main).
- annejan/CorsixTH tanmatsu-speed pushed: https://github.com/sebastius/CorsixTH/pull/2 (on top of #1).
- Headroom fix 87d4c41 pushed to the music PR https://github.com/sebastius/why2025-tanmatsu/pull/1 (comment
  added).
- why-th two-core drawing: https://github.com/sebastius/why2025-tanmatsu/pull/2 (needs CorsixTH#2; its
  corsixth submodule points at annejan/CorsixTH 0788d71).
- CorsixTH's own files go in the app repository package as assets (tools/bundle.py, 402 files, 15.7 MB,
  external_only). main.c takes /sd/apps/com.annejan.themehospital/CorsixTH first, then /sd/th/CorsixTH.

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

- Music (2026-12-14, the human: "whatever license, but an MIT synth gives us a bigger arsenal"): ymfm
  YMF262 (BSD-3-Clause) plus our own MIDI driver and MIDI file player (MIT), components/opl. Instruments:
  the game's own AIL bank SOUND/SAMPLE.AD (190 timbres; bank 127 = drums, transpose byte = drum key).
  Rendered in the audio task (core 1, priority 10) at 49716 Hz, box-averaged to 22050.
- Memory: fork branch `tanmatsu-memory` (local, not pushed) on top of why2025, each change checked on the
  host (host/, pixel compare of the level's first frame): lazy language chunks (Lua heap after level load
  14.3 -> 9.2 MB on the host), sound cache 2 -> 1 MB, slim original map tiles (~0.9 MB), weak cache of full
  screen pictures (6.2 -> 5.6 MB images). These are for a PR to sebastius/CorsixTH.
- Music PR to sebastius: https://github.com/sebastius/why2025-tanmatsu/pull/1 (branch why-th-music on
  annejan/why2025-tanmatsu; ./build.sh tanmatsu builds, why2025 needs his patched IDF).
- PR to sebastius: https://github.com/sebastius/CorsixTH/pull/1 (branch tanmatsu-memory on annejan/CorsixTH,
  merged 2026-12-15; the submodule is back at sebastius/CorsixTH why2025).
- The fork's Lua files live on the card: after a change to Lua/, copy it to /sd/th/CorsixTH/Lua/.
- Host: `TH_GC=inc:100:400` makes the game draw no frame at all (the collector never pauses): never set the
  pause to 100 on the badge.

## Badge protocol
- Claim with `badge_claim` (sd_folders: `th`), install with `appfs_install`, release after.

## Builds
| # | Commit | What changed | Result |
|---|---|---|---|
| 1 | 8584292 | why-th on badge-bsp 2.0.3, SD log, crash record | Plays (human: sound effects work, looks good, feels OK). First frame 16 s after start; menu 27-28 fps; first level 16-22 fps (why-th on the WHY2025: ~15.5). Free PSRAM fell to 2017 KB in the level after 2 min: memory is the risk. Exit with Fn+Esc clean. |
| 2 | addbf56 | Music (OPL3), fork memory changes, adaptive Lua GC pause (125 -> 110 below 4 MB free) | First start: no music, SAMPLE.AD was not on the card (copied now). Then: music plays, "felt smooth" (human). Free PSRAM: menu 17.6-18.4 MB (was 12.7), level 10.3-11.8 MB (was 2.0-5.5). Menu 28-38 fps, level 15-22 fps. But the OPL3 takes 78-79% of core 1. |
| 3 | 024557b | OPL3 at half its clock (24858 Hz), pitch and envelope rates corrected in opl_chip.cpp; ymfm OPL3 code in IRAM | Music "sounded good" (human). Mixing 37-38% of core 1 (was 78-79%). Main menu 32-37 fps. Free PSRAM 17.7-18.3 MB. Clean exit. The log has only the menu. |


- Build 4 (1fac9b2): missing-data screen checked on the badge unattended (camera): text readable, upright;
  left with badge_recover (it waits for a key). DATA renamed for the test and back.

- Autotest run (53eb5f1, unattended, volume 15): level 1 with music at 23.0 fps steady (build 2 without music:
  15-22), mixing 46-49% of core 1, free PSRAM 11.6 -> 11.0 MB over 80 s (watch in a long game), clean exit.
  Mixer peak stuck at 16384: the OPL3's 16-bit output clipped (CANDY, FORTUNE: about 0.02% of samples).
  Fixed: 6 dB headroom in the chip, 6 dB gain after it; same loudness, no clipping in any of the 8 songs.

- Host, 8 min in level 1 (no building): Lua heap a sawtooth of 9-18 MB per GC cycle, the lows steady at
  11-12 MB, peak 17.1 -> 19.9 MB (64-bit host; smaller on the badge). No leak: the badge's falling free PSRAM
  is garbage before a GC cycle. A built-up hospital still needs the human's long playtest.

- Badge profile, level 1 (profile build, 30 s): drawing 53% of core 0 (draw_indexed_run: sprite bytes from
  PSRAM), heat simulation 11% (update_temperatures streams all 16384 tiles, 84 bytes each, every world tick),
  Lua the rest. Heat: only a smaller map_tile would help (flags as bits), but operator[] hands out bool&;
  left for later. Lua garbage: Window:draw fixed (fork tanmatsu-speed).

- Autotest after the Lua changes (Window:draw table, class.is cache, text box check; headroom): level 1 at
  23.4-24.0 fps (was 23.0-23.1), music peak 9-12k (no clipping), free PSRAM steady 10.6-11.5 MB, clean exit.
  The new window.lua and class.lua are on the card in /sd/th/CorsixTH/Lua.

- Drawing on both cores (bands from one counter; drawer 1 a task on core 1 at priority 5, below sound 10,
  input 7, present 6): level 1 at 29.9-30.5 fps (was 23.4-24.0), music mixing 42%, internal RAM 52 KB free
  (two more 20 KB band buffers), stable over 2.5 min, clean exit. Host: frames identical with the thread.

- Release build (RELEASE=1, autotest, two-core drawing; no log, so camera only): main menu, campaign, level 1,
  welcome closed, game clock running 6 -> 27 Jan, left by itself after 2.5 min. Release builds boot and play.
  The main menu shows a green notice box at its right (CorsixTH's own, also in debug builds).

- Bundle path (9c75e5e, debug, unattended): /sd/th/CorsixTH moved to /sd/apps/com.annejan.themehospital/
  CorsixTH with badgelink fs mv; the log says "CorsixTH's files: /sd/apps/.../CorsixTH.lua", main menu on the
  camera. Moved back, app folder and app removed.

- Build 5 (9c75e5e): the human stopped at once: no volume control, full volume. Build 6 (18fed7e): volume
  keys, 60% at the first start. The human: "it all works" (they did not name save/load, see below). Log of the
  last run: volume 65-75%, Telink wireless mouse found while playing, internal RAM 50-55 KB free, clean exit.

- Merged CorsixTH (2026-12-16, autotest, unattended): level 1 at 29.7-30.9 fps, free PSRAM 10.7-11.7 MB,
  clean exit.
- Save and load (2026-12-16, autotest, unattended): no build had shown it on the badge before; the card had no
  save at all. Run 1: level 1 with daily autosaves, 17 files of 547 KB (2 to 18 January). Run 2: loaded the
  newest, played on to 29 January, saved each day. No error, clean exits, 56.7 KB of the game task's stack never
  used. A save stops the picture for about 3 s (20 instead of 30 fps with one save in about 8 s; calculated,
  not timed). Normal play autosaves once a game month. Not tested: the save and load windows by hand, a save of
  a built-up hospital.
- The autotest has its own settings and saves in /sd/th/autotest (main.c), never the player's. With
  CorsixTH/Saves/test.sav there it runs that for 6 minutes; with autosaves from an earlier run it loads the
  newest; else it clicks into level 1. The autosaves of 2026-12-16 are still on the card.

## Test brief for the human (build 4, when awake)
Install: `make install DEVICE=tanmatsu` (AppFS has room; the app was removed after each night test).
1. Start; music in the menu. Campaign, level 1.
2. Play 20-30 minutes: build GP, pharmacy, ward; hire staff; let it get busy.
3. Save (menu), quit with Fn + Esc, start again, load the save.
4. Plug in the USB mouse while the game runs (internal RAM is lower now: 52 KB free).
5. Listen: any crackle or stutter in the music (core 1 now also draws)? Anything slow, odd or a crash?

## AppFS
- 2026-12-14: OpenDUNE (com.annejan.opendune) deleted for room, the human's choice. Theme Hospital: 28 pages.

## Lessons for the skill
- A band renderer (record the frame's draw operations, play them back per band in internal RAM) splits over two
  cores with one atomic band counter and a second render target for the other core: 23.5 -> 30 fps in Theme
  Hospital's first level, while core 1 also runs the OPL3 (42%). Drawing from PSRAM sprites was not bandwidth
  bound here. Source: CorsixTH fork th_gfx_soft.cpp play_bands(), main/platform.c drawers. Badge: yes.
  Belongs: display.md.
- A mixer peak that sits at exactly full scale times the volume setting is a synth clipping inside itself, not the
  mixer: ymfm clamps its output to 16 bits. Leave headroom in the chip (here 6 dB on every voice's total level)
  and add the gain back after it. Source: components/opl/opl_midi.c HEADROOM. Badge: yes (peak 16384 in the log).
  Belongs: audio.md.
- ymfm's YMF262 at 49716 Hz costs 62-63% of a P4 core (oplbench: 8 s of FORTUNE.XMI, 18 voices, core 1), with its code in flash or in IRAM alike: it is bound by instructions, not by cache misses. Run it on a halved clock and correct the registers on the way in: each frequency number doubled, each attack, decay and release rate +1 (the OPL doubles a rate per step). Host check: A4 stays 440 Hz; the 20 ms loudness envelope correlates 0.973 with the full-rate render. Only the LFOs and noise run slower. Source: components/opl/opl_chip.cpp. Badge: yes (the 62%). Belongs: audio.md.
- ldgen fragments: a [sections] entry takes no wildcard inside a name, only a trailing +, which matches the name or name.*; a symbol entry with a dot (GCC .isra/.part clones) does not parse. For C++ templates, list the exact section names from objdump -h. Source: components/opl/linker.lf. Badge: no. Belongs: scaffold/toolchain.md.
- A Miles Sound System game's own AdLib bank (Global Timbre Library, SAMPLE.AD / SAMPLE.OPL) with ymfm
  (BSD-3-Clause) gives MIDI music without a GPL synth: 6-byte index {patch, bank, u32 offset}, then per
  timbre u16 size 14, transpose, mod 20/40/60/80/E0, C0, car 20/40/60/80/E0. On the host 0.8% of real time.
  Source: components/opl/opl_midi.c (fb9ec27). Badge: not yet. Belongs: port-game audio.md.
- A sibling port of the same game for another ESP32-P4 badge (why-th for the WHY2025) built for the
  Tanmatsu on its first try: one BSP call (`bsp_display_get_rotation`) was the only difference from badge-bsp
  2.0.3. Source: main/platform.c. Badge: no. Belongs: port-game other-ports.md.
- CorsixTH's first level runs faster on the Tanmatsu (16-22 fps) than on the WHY2025 (~15.5 fps) with the
  same code; the Tanmatsu's PSRAM runs at 200 MHz against 150. Source: /sd/th/log.txt of build 1. Badge: yes.
  Belongs: port-game storage-memory.md.
- The launcher builds an asset's download URL with snprintf from source_file, unencoded, in 256 bytes
  (tanmatsu-launcher main/app_management.c, 98acfb4): a space in source_file breaks the download. Give
  source_file URL-safe names and keep the real name in target_file (tools/bundle.py). Badge: no (launcher
  install not tried yet). Belongs: release.md.
- badgelink `fs mv` moves a whole folder on the card: a cheap way to test another data path without
  uploading hundreds of files. Badge: yes. Belongs: shared-badge.md or diagnostics.md.
