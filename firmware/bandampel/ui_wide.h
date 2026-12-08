// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 FerienBSD aka Marcel Sauder
// Layout fuer grosse Displays (480 x 320, UI_WIDE 1). Der CYD (320 x 240) benutzt diese Datei nicht.
// Jede Seite hat hier eine eigene Zeichenfunktion mit Namen wDraw..., die Aufteilung ist fuer 480 x 320 gerechnet.
// Seiten ohne eigene wDraw-Funktion zeigen vorerst das alte Layout (320 x 240) oben links. UNGETESTET.
#pragma once
#if UI_WIDE

static const int WW = 480;       // Breite
static const int WH = 320;       // Hoehe
static const int W_HDR = 28;     // Kopfzeile 0 bis 27
static const int W_FTR = 26;     // Fusszeile ab WH - 26

// ---------------- Kopfzeile, Uhr, Fusszeile ----------------
static void wDrawClock() {
  tft.fillRect(300, 0, WW - 300, W_HDR, COL_HDR);
  struct tm t;
  char loc[8] = "--:--";
  char utc[10] = "";
  if (getLocalTime(&t, 0) && t.tm_year > 120) {
    strftime(loc, sizeof(loc), "%H:%M", &t);
    time_t now = time(nullptr);
    struct tm u;
    gmtime_r(&now, &u);
    strftime(utc, sizeof(utc), "%H:%MZ", &u);
  }
  tft.setFont(&lgfx::fonts::Font2);
  tft.setTextColor(COL_DIM, COL_HDR);
  int wu = tft.textWidth(utc);
  tft.drawString(utc, WW - 8 - wu, 7);
  tft.setFont(&lgfx::fonts::Font4);
  tft.setTextColor(COL_TEXT, COL_HDR);
  int wl = tft.textWidth(loc);
  tft.drawString(loc, WW - 8 - wu - (wu ? 8 : 0) - wl, 1);
}

static void wDrawHeader() {
  tft.fillRect(0, 0, WW, W_HDR, COL_HDR);
  tft.setFont(&lgfx::fonts::Font4);
  tft.setTextColor(COL_TEXT, COL_HDR);
  const char* cs = cfg.callsign.length() ? cfg.callsign.c_str() : "BANDAMPEL";
  tft.drawString(cs, 8, 1);
  int x = 8 + tft.textWidth(cs) + 12;
  tft.setFont(&lgfx::fonts::Font2);
  tft.setTextColor(COL_YELLOW, COL_HDR);
  const char* nm = PAGE_NAMES[pageIds[page]];
  if (x + tft.textWidth(nm) <= 296) tft.drawString(nm, x, 7);
  wDrawClock();
}

static void wDrawFooter() {
  const int fy = WH - W_FTR;
  tft.fillRect(0, fy, WW, W_FTR, COL_BG);
  tft.setFont(&lgfx::fonts::Font2);
  tft.setTextColor(COL_DIM, COL_BG);
  String left = statusMsg;
  if (haveData) { String a = dataAgeText(); left = a.length() ? String("Daten vor ") + a : String("Daten OK"); }
  if (left.length() > 30) left = left.substring(0, 30);
  tft.drawString(left, 8, fy + 5);
  tft.setTextColor(autoMode ? COL_DIM : COL_YELLOW, COL_BG);
  tft.drawString(autoMode ? "AUTO" : "HALT", 320, fy + 5);
  bool ok = (WiFi.status() == WL_CONNECTED);
  drawWifiIcon(392, fy + 17, ok, ok ? WiFi.RSSI() : 0);
  tft.setTextColor(COL_DIM, COL_BG);
  char pg[8];
  snprintf(pg, sizeof(pg), "%d/%d", page + 1, pageCount);
  tft.drawString(pg, WW - 8 - tft.textWidth(pg), fy + 5);
}

// ---------------- Seite Solar ----------------
// Grosse Kachel mit Farbrahmen: Name oben links, Symbol oben rechts, Wert gross unten.
static void wTile(int x, int y, int w, int h, const char* label, const String& val, Cond c, int icon) {
  uint16_t col = colFor(c);
  tft.fillRoundRect(x, y, w, h, 10, COL_HDR);
  tft.drawRoundRect(x, y, w, h, 10, col);
  tft.drawRoundRect(x + 1, y + 1, w - 2, h - 2, 9, col);
  tft.setFont(&lgfx::fonts::Font4);
  tft.setTextColor(COL_DIM, COL_HDR);
  tft.drawString(label, x + 12, y + 10);
  drawIcon(icon, x + w - 28, y + 24, col);
  tft.setFont(&lgfx::fonts::Font8);
  tft.setTextColor(col, COL_HDR);
  String v = val.length() ? val : String("--");
  int tw = tft.textWidth(v);
  tft.drawString(v, x + (w - tw) / 2, y + h - tft.fontHeight() - 8);
}

static void wDrawPageOverview() {
  bool d = haveData;
  const int tw = 228, th = 124;
  const int x1 = 8, x2 = WW - 8 - tw;
  const int y1 = W_HDR + 6, y2 = y1 + th + 6;
  wTile(x1, y1, tw, th, "SFI (Solar Flux)", solar.sfi, d && solar.sfi.length() ? levelSfi(solar.sfi.toInt()) : C_UNK, 1);
  wTile(x2, y1, tw, th, "K-Index",          solar.k,   d && solar.k.length()   ? levelK(solar.k.toInt())     : C_UNK, 3);
  wTile(x1, y2, tw, th, "Sunspots",         solar.ssn, d && solar.ssn.length() ? levelSsn(solar.ssn.toInt()) : C_UNK, 2);
  wTile(x2, y2, tw, th, "A-Index",          solar.a,   d && solar.a.length()   ? levelA(solar.a.toInt())     : C_UNK, 4);
}

#endif
