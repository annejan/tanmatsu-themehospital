#!/usr/bin/env bash
# Writes LICENSE and metadata/LICENSE (the file that goes with the app): which part of the app is under which
# licence, then every licence text. Run after a change of parts:  tools/make-license.sh
# SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
# SPDX-License-Identifier: MIT
set -euo pipefail
cd "$(dirname "$0")/.."
sep() { printf '\n==============================================================================\n%s\n==============================================================================\n\n' "$1"; }
{
cat <<'TXT'
Theme Hospital for Tanmatsu
===========================

Theme Hospital for Tanmatsu is CorsixTH (https://github.com/CorsixTH/CorsixTH),
an open source reimplementation of Theme Hospital (Bullfrog Productions, 1997),
on the Tanmatsu badge. It needs the data of the original game, which is not part
of the app. The parts of the app have these licences; the texts follow below.

1. CorsixTH (components/corsixth/CorsixTH, a git submodule: annejan/CorsixTH,
   based on the why2025 branch of sebastius/CorsixTH, which adds the software
   renderer for ESP32-P4 badges) is copyright the CorsixTH contributors, under
   the MIT licence. Its licence file, below, also covers the libraries the app
   builds in: Lua, LPeg, LuaFileSystem and FreeType. The app does not use its
   FFmpeg, SDL, whereami, Tracy or font code. The app repository package also
   brings CorsixTH's Lua scripts, bitmaps, campaigns and levels, under the
   same licence.

2. ymfm (components/opl/ymfm, a git submodule) is copyright (c) 2021 Aaron
   Giles, under the BSD 3-clause licence. The app uses its YMF262 (OPL3).

3. The Tanmatsu port: main, components/thsdl, components/opl (but ymfm),
   components/corsixth, components/lua, components/lpeg, components/lfs, the
   build files and tools. Copyright (c) 2026 Anne Jan Brouwer, and the why-th
   app (sebastius/why2025-tanmatsu) by Sebastian and contributors, under the
   MIT licence; main/crash.c and main/crash.h (from tanmatsu-lara) under the
   BSD 2-clause licence.

4. tanmatsu-port-kit (port-kit, a git submodule; the app uses tpk_badge_hid and
   tpk_sdlog) is copyright (c) 2026 Anne Jan Brouwer. The SPDX header of each
   file gives its licence: MIT, BSD-2-Clause, or Unlicense OR CC0-1.0.

5. The badge support package badgeteam/badge-bsp is copyright (c) 2025
   Nicolai Electronics and (c) 2024 Orange-Murker, under the MIT licence;
   pax-gfx (robotman2412/pax-gfx) is copyright (c) 2021-2026 Julian Scheffers,
   under the MIT licence.

6. ESP-IDF (Espressif Systems) is under the Apache License, version 2.0.
TXT
sep "CorsixTH (with Lua, LPeg, LuaFileSystem and FreeType)"; cat LICENSES/CorsixTH.txt
sep "ymfm: BSD 3-Clause License"; cat LICENSES/BSD-3-Clause.ymfm.txt
sep "MIT License (the port, badge-bsp, pax-gfx, port-kit)"; cat LICENSES/MIT.txt
sep "BSD 2-Clause License (main/crash.c, port-kit)"; cat LICENSES/BSD-2-Clause.txt
sep "Unlicense (port-kit)"; cat LICENSES/Unlicense.txt
sep "Apache License 2.0 (ESP-IDF)"; cat LICENSES/Apache-2.0.txt
} > LICENSE
cp LICENSE metadata/LICENSE
