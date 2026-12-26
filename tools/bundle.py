# SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
# SPDX-License-Identifier: MIT
#
# The app repository package brings CorsixTH's own files along (MIT: its Lua
# scripts, bitmaps, campaigns and levels), as "assets": the launcher downloads
# them to /sd/apps/com.annejan.themehospital/CorsixTH/, where main/main.c
# looks first. The game data of Theme Hospital never comes along.
#
# The launcher puts source_file into the download URL as it is, in a buffer of
# 256 bytes (tanmatsu-launcher main/app_management.c, 98acfb4). So a source
# name has only URL-safe characters: a space or ' in a CorsixTH name becomes
# _ there. target_file keeps the real name.
#
# Usage:
#   python3 tools/bundle.py                 # write the asset list into metadata/metadata.json
#   python3 tools/bundle.py <app folder>    # also copy the files to <app folder>/
#   python3 tools/bundle.py --list          # print the file names under CorsixTH/, one a line
#   python3 tools/bundle.py --dirs          # print the folders under CorsixTH/, parents first
import json
import os
import re
import shutil
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CORSIXTH = os.path.join(ROOT, "components/corsixth/CorsixTH/CorsixTH")
METADATA = os.path.join(ROOT, "metadata/metadata.json")
PARTS = ["CorsixTH.lua", "Lua", "Bitmap", "Campaigns", "Levels", "Graphics"]

# Files of those parts that the game never opens on the badge: they stay out
# of the package (NOTES.md, "Asset trim"). Whole-name patterns.
SKIP = [
    # The sources of the sprite sheets and pictures: the game reads only the
    # .dat, .tab, .pal and .pl8 files made from them.
    r"Bitmap/.*\.bmp",
    # The tools that make those files, and their notes.
    r"Bitmap/.*\.spec",
    r"Bitmap/.*\.lua",
    r"Bitmap/readme\.txt",
    # The font for the first messages is compiled into the binary
    # (Src/bootstrap.cpp); only its palette is read from the card.
    r"Bitmap/bootstrap_font\.(dat|tab)",
    # Menu backgrounds for a picture of 720 lines or more; the badge draws 480.
    # Lua/ui.lua takes mainmenu480 when one of these is not there. Their
    # palettes stay: Lua/graphics.lua loads all three by name.
    r"Bitmap/mainmenu(720|1080)\.dat",
]


def files():
    out = []
    for part in PARTS:
        path = os.path.join(CORSIXTH, part)
        if os.path.isfile(path):
            out.append(part)
            continue
        for dirpath, _, names in os.walk(path):
            for n in names:
                out.append(os.path.relpath(os.path.join(dirpath, n), CORSIXTH))
    return sorted(n for n in out if not any(re.fullmatch(p, n) for p in SKIP))


def source_name(name):
    return "CorsixTH/" + re.sub(r"[^A-Za-z0-9._/-]", "_", name)


def main():
    names = files()
    if sys.argv[1:] == ["--list"]:
        print("\n".join(names))
        return
    if sys.argv[1:] == ["--dirs"]:
        dirs = set()
        for n in names:
            d = os.path.dirname(n)
            while d:
                dirs.add(d)
                d = os.path.dirname(d)
        print("\n".join(sorted(dirs, key=lambda d: (d.count("/"), d))))
        return
    sources = [source_name(n) for n in names]
    if len(set(s.lower() for s in sources)) != len(sources):
        sys.exit("two files get the same source name")
    with open(METADATA) as f:
        metadata = json.load(f)
    metadata["application"][0]["assets"] = [
        {"source_file": s, "target_file": "CorsixTH/" + n} for s, n in zip(sources, names)
    ]
    with open(METADATA, "w") as f:
        json.dump(metadata, f, indent=2, ensure_ascii=False)
        f.write("\n")
    size = sum(os.path.getsize(os.path.join(CORSIXTH, n)) for n in names)
    print(f"{len(names)} assets, {size} bytes, in {os.path.relpath(METADATA, ROOT)}")

    if len(sys.argv) > 1:
        out = os.path.join(sys.argv[1], "CorsixTH")
        if os.path.isdir(out):
            shutil.rmtree(out)
        for s, n in zip(sources, names):
            target = os.path.join(sys.argv[1], s)
            os.makedirs(os.path.dirname(target), exist_ok=True)
            shutil.copyfile(os.path.join(CORSIXTH, n), target)
        print(f"copied to {out}")


if __name__ == "__main__":
    main()
