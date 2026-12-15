#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (c) 2026 FerienBSD aka Marcel Sauder
# Erzeugt fonts.h: VLW-Smooth-Fonts (Processing-Format, 8 Bit Alpha) als C-Array fuer LovyanGFX.
# Aufruf: python3 make_vlw.py [Pfad zur TTF]   (Standard: DejaVu Sans Bold)
import struct, sys
from PIL import Image, ImageDraw, ImageFont

TTF = sys.argv[1] if len(sys.argv) > 1 else "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"
SIZES = (16, 28)
CHARS = [chr(c) for c in range(32, 127)] + list("äöüÄÖÜ°éèà")

def build(px):
    f = ImageFont.truetype(TTF, px)
    asc, desc = f.getmetrics()
    glyphs, bitmaps = [], []
    for ch in CHARS:
        l, t, r, b = f.getbbox(ch, anchor="ls")
        w, h = max(r - l, 0), max(b - t, 0)
        adv = int(round(f.getlength(ch)))
        if w and h:
            im = Image.new("L", (w, h), 0)
            ImageDraw.Draw(im).text((-l, -t), ch, font=f, fill=255, anchor="ls")
            data = im.tobytes()
        else:
            data = b""
        glyphs.append((ord(ch), h, w, adv, -t, l, 0))
        bitmaps.append(data)
    out = struct.pack(">6I", len(CHARS), 11, px, 0, asc, desc)
    for g in glyphs:
        out += struct.pack(">7i", *g)
    return out + b"".join(bitmaps)

with open("fonts.h", "w") as fh:
    fh.write("// SPDX-License-Identifier: GPL-3.0-only\n// Erzeugt von make_vlw.py, nicht von Hand aendern.\n#pragma once\n#include <stdint.h>\n")
    for px in SIZES:
        d = build(px)
        fh.write(f"\n// {px} px, {len(d)} Bytes\nstatic const uint8_t vlw{px}[] = {{\n")
        for i in range(0, len(d), 24):
            fh.write("  " + ",".join(str(x) for x in d[i:i+24]) + ",\n")
        fh.write("};\n")
        print(px, "px:", len(d), "Bytes")
