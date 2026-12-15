// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 FerienBSD aka Marcel Sauder
// Schriften: SMOOTH_FONTS 1 = geglaettete VLW-Schriften (fonts_vlw.h), 0 = eingebaute Bitmap-Fonts wie bisher.
// fontSmall() ersetzt Font2 (etwa 16 px), fontBig() ersetzt Font4 (etwa 26 px), fontStd() fuer die Ziffernfonts 6, 7, 8.
// Einstellbar in secrets.h (vor diesem Include). UNGETESTET.
#pragma once
#ifndef SMOOTH_FONTS
#define SMOOTH_FONTS 1
#endif

#if SMOOTH_FONTS
#include "fonts_vlw.h"
static const uint8_t* g_vlw = nullptr;   // aktuell geladener VLW-Font
static void fontVlw(const uint8_t* d) {
  if (g_vlw == d) return;
  tft.loadFont(d);
  g_vlw = d;
}
static void fontStd(const lgfx::IFont* f) {
  if (g_vlw) { tft.unloadFont(); g_vlw = nullptr; }
  tft.setFont(f);
}
static inline void fontSmall() { fontVlw(vlw16); }
static inline void fontBig()   { fontVlw(vlw28); }
#else
static void fontStd(const lgfx::IFont* f) { tft.setFont(f); }
static inline void fontSmall() { tft.setFont(&lgfx::fonts::Font2); }
static inline void fontBig()   { tft.setFont(&lgfx::fonts::Font4); }
#endif
