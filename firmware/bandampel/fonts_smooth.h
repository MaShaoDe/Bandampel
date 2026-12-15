// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 FerienBSD aka Marcel Sauder
// Schriften: SMOOTH_FONTS 1 = geglaettete VLW-Schriften (fonts_vlw.h), 0 = eingebaute Bitmap-Fonts wie bisher.
// fontSmall() ersetzt Font2 (etwa 16 px), fontBig() ersetzt Font4 (etwa 26 px), fontStd() fuer die Ziffernfonts 6, 7, 8.
// Vorgabe: 1 bei PANEL_BIG (4 Zoll), 0 beim CYD. Einstellbar in secrets.h (vor diesem Include). Am 4 Zoll UNGETESTET.
#pragma once
#ifndef SMOOTH_FONTS
#if PANEL_BIG
#define SMOOTH_FONTS 1   // 4 Zoll und groesser: geglaettet
#else
#define SMOOTH_FONTS 0   // CYD 2,8 Zoll: alte Schriften, der Platz reicht fuer die geglaettete Schrift nicht
#endif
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
