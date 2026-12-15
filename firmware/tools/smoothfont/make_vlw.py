#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (c) 2026 FerienBSD aka Marcel Sauder
# Erzeugt bandampel/fonts_vlw.h: VLW-Smooth-Fonts (Processing-Format, 8 Bit Alpha) als C-Array.
# Aufruf im Ordner firmware/tools/smoothfont:  python3 make_vlw.py [TTF]  (Pillow noetig)
# Standard: DejaVu Sans Condensed Bold (freie Lizenz, Bitstream Vera). Groessen 16 px (klein) und 28 px (gross).
import os, struct, sys
from PIL import Image, ImageDraw, ImageFont

TTF = sys.argv[1] if len(sys.argv) > 1 else "/usr/share/fonts/truetype/dejavu/DejaVuSansCondensed-Bold.ttf"
SIZES = (16, 28)
CHARS = [chr(c) for c in range(32, 127)] + list("äöüÄÖÜß°±µéèàç–")
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "bandampel", "fonts_vlw.h")

def build(px):
    f = ImageFont.truetype(TTF, px)
    asc, desc = f.getmetrics()
    glyphs, bitmaps = [], []
    for ch in CHARS:
        l, t, r, b = f.getbbox(ch, anchor="ls")
        w, h = max(r - l, 0), max(b - t, 0)
        adv = int(round(f.getlength(ch)))
        data = b""
        if w and h:
            im = Image.new("L", (w, h), 0)
            ImageDraw.Draw(im).text((-l, -t), ch, font=f, fill=255, anchor="ls")
            data = im.tobytes()
        glyphs.append((ord(ch), h, w, adv, -t, l, 0))
        bitmaps.append(data)
    out = struct.pack(">6I", len(CHARS), 11, px, 0, asc, desc)
    for g in glyphs:
        out += struct.pack(">7i", *g)
    return out + b"".join(bitmaps)

with open(OUT, "w") as fh:
    fh.write("// SPDX-License-Identifier: GPL-3.0-only\n// Erzeugt von firmware/tools/smoothfont/make_vlw.py, nicht von Hand aendern.\n#pragma once\n#include <stdint.h>\n")
    for px in SIZES:
        d = build(px)
        fh.write(f"\n// {px} px, {len(d)} Bytes\nstatic const uint8_t vlw{px}[] = {{\n")
        for i in range(0, len(d), 24):
            fh.write("  " + ",".join(str(x) for x in d[i:i+24]) + ",\n")
        fh.write("};\n")
        print(px, "px:", len(d), "Bytes")
