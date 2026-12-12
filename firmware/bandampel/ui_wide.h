// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 Marcel Sauder aka FerienBSD
// Layout fuer grosse Displays (480 x 320, UI_WIDE 1). Der CYD (320 x 240) benutzt diese Datei nicht.
// Jede Seite hat hier eine eigene Zeichenfunktion mit Namen wDraw..., die Aufteilung ist fuer 480 x 320 gerechnet.
// Alle Seiten haben eine eigene wDraw-Funktion. UNGETESTET.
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
  tft.drawString(PAGE_NAMES[pageIds[page]], 8, 1);    // Seitenname gross, links. Das Rufzeichen steht in der Fusszeile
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
  if (cfg.callsign.length()) {                        // Rufzeichen klein, mittig zwischen Datenalter und AUTO/HALT, nur wenn es passt
    int cwid = tft.textWidth(cfg.callsign.c_str());
    int gx0 = 8 + tft.textWidth(left.c_str()) + 12, gx1 = 320 - 12;
    if (gx1 - gx0 >= cwid) {
      tft.setTextColor(COL_YELLOW, COL_BG);
      tft.drawString(cfg.callsign.c_str(), gx0 + (gx1 - gx0 - cwid) / 2, fy + 5);
    }
  }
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

// ---------------- Seite Bands ----------------
static void wDrawPageBands() {
  const int X0 = 64, CW = 50, BW = 42;
  const int YD = 64, YN = 132, BH = 62;
  tft.setFont(&lgfx::fonts::Font4);
  tft.setTextColor(COL_DIM, COL_BG);
  int vi[8];
  int nv = visibleCols(FC_LABELS, 8, vi);
  ColGeo cg = colGeo(nv, 8, X0, CW, BW);
  for (int k = 0; k < nv; k++) {
    int i = vi[k];
    int cx = cg.x0 + k * cg.cw + cg.cw / 2;
    tft.drawString(FC_LABELS[i], cx - tft.textWidth(FC_LABELS[i]) / 2, 34);
    int g = FC_GROUP[i];
    drawBand(cx - cg.bw / 2, YD, cg.bw, BH, haveData ? bandDay[g]   : C_UNK);
    drawBand(cx - cg.bw / 2, YN, cg.bw, BH, haveData ? bandNight[g] : C_UNK);
  }
  time_t sr = 0, ss = 0, tnow = time(nullptr);
  bool haveSun = sunToday(sr, ss);
  bool isDay = haveSun && tnow >= sr && tnow < ss;
  drawIcon(1, 32, YD + BH / 2, (!haveSun || isDay) ? COL_YELLOW : COL_DIM);
  drawIcon(5, 32, YN + BH / 2, (haveSun && !isDay) ? COL_TEXT : COL_DIM);

  tft.drawFastHLine(8, 206, WW - 16, COL_GREY);
  const char* lab[3] = { "SFI", "K", "A" };
  String val[3] = { solar.sfi, solar.k, solar.a };
  Cond cc[3] = {
    haveData && solar.sfi.length() ? levelSfi(solar.sfi.toInt()) : C_UNK,
    haveData && solar.k.length()   ? levelK(solar.k.toInt())     : C_UNK,
    haveData && solar.a.length()   ? levelA(solar.a.toInt())     : C_UNK };
  for (int i = 0; i < 3; i++) {
    int x = 12 + i * 156;
    tft.setFont(&lgfx::fonts::Font4);
    tft.setTextColor(COL_DIM, COL_BG);
    tft.drawString(lab[i], x, 240);
    int lw = tft.textWidth(lab[i]);
    tft.setFont(&lgfx::fonts::Font6);
    tft.setTextColor(colFor(cc[i]), COL_BG);
    tft.drawString(val[i].length() ? val[i] : String("--"), x + lw + 10, 224);
  }
}

// ---------------- Seite Sonne ----------------
static void wDrawPageSun() {
  const int CX = 240, BASE = 150, R = 110, RN = 30;
  time_t sr = 0, ss = 0, now = time(nullptr);
  bool have = sunToday(sr, ss);

  tft.drawFastHLine(40, BASE, 400, COL_GREY);
  float f = -1, fn = 0;
  bool isDay = false;
  if (have) {
    isDay = now >= sr && now < ss;
    if (isDay) f = (float)(now - sr) / (float)(ss - sr);
    else {
      time_t ns, ne;
      if (now < sr) { ns = ss - 86400; ne = sr; } else { ns = ss; ne = sr + 86400; }
      fn = (float)(now - ns) / (float)(ne - ns);
    }
  }
  int px = CX - R, py = BASE;
  for (int k = 1; k <= 64; k++) {
    float a = 3.1415927f * k / 64.0f;
    int nx = CX - (int)(R * cosf(a)), ny = BASE - (int)(R * sinf(a));
    bool passed = isDay && (k / 64.0f) <= f;
    tft.drawLine(px, py, nx, ny, passed ? COL_YELLOW : COL_GREY);
    px = nx; py = ny;
  }
  px = CX - R; py = BASE;
  for (int k = 1; k <= 64; k++) {
    float a = 3.1415927f * k / 64.0f;
    int nx = CX - (int)(R * cosf(a)), ny = BASE + (int)(RN * sinf(a));
    tft.drawLine(px, py, nx, ny, COL_HDR);
    px = nx; py = ny;
  }
  if (have) {
    if (isDay) {
      float a = 3.1415927f * f;
      drawIcon(1, CX - (int)(R * cosf(a)), BASE - (int)(R * sinf(a)), COL_YELLOW);
    } else {
      float a = 3.1415927f * fn;
      drawIcon(5, CX - (int)(R * cosf(a)), BASE + (int)(RN * sinf(a)), COL_TEXT);
    }
  }

  tft.setFont(&lgfx::fonts::Font4);
  if (!have) {
    tft.setTextColor(COL_DIM, COL_BG);
    drawCentered("Warte auf Uhrzeit", CX, 96);
    return;
  }

  const long GL = 1800;
  time_t ev[3] = { sr, ss, sr + 86400 };
  bool gl = false;
  long untilGl = 999999;
  for (int i = 0; i < 3; i++) {
    long d = (long)(now - ev[i]);
    if (d >= -GL && d <= GL) gl = true;
    long start = (long)(ev[i] - GL - now);
    if (start > 0 && start < untilGl) untilGl = start;
  }
  if (gl) {
    tft.setTextColor(COL_YELLOW, COL_BG);
    drawCentered("GRAYLINE AKTIV", CX, 84);
    tft.setFont(&lgfx::fonts::Font2);
    tft.setTextColor(COL_DIM, COL_BG);
    drawCentered("160, 80, 40 m oft gut", CX, 116);
  } else {
    tft.setTextColor(COL_DIM, COL_BG);
    drawCentered("Grayline in " + fmtDur(untilGl), CX, 96);
  }

  tft.setFont(&lgfx::fonts::Font2);
  tft.setTextColor(COL_DIM, COL_BG);
  tft.drawString("Aufgang", 14, 190);
  String lu = "Untergang";
  tft.drawString(lu, WW - 14 - tft.textWidth(lu), 190);
  drawCentered("Tageslaenge", CX, 190);
  tft.setFont(&lgfx::fonts::Font6);
  tft.setTextColor(COL_YELLOW, COL_BG);
  tft.drawString(hhmm(sr), 14, 208);
  String ts = hhmm(ss);
  tft.drawString(ts, WW - 14 - tft.textWidth(ts), 208);
  tft.setTextColor(COL_TEXT, COL_BG);
  long dl = (long)(ss - sr);
  String dls = String(dl / 3600) + ":" + (((dl % 3600) / 60) < 10 ? "0" : "") + String((dl % 3600) / 60);
  drawCentered(dls, CX, 208);

  tft.setFont(&lgfx::fonts::Font4);
  tft.setTextColor(COL_DIM, COL_BG);
  time_t nextEv = isDay ? ss : (now < sr ? sr : sr + 86400);
  drawCentered(String(isDay ? "Untergang in " : "Aufgang in ") + fmtDur((long)(nextEv - now)), CX, 262);
}

// ---------------- Seite Mode ----------------
static void wDrawModeBlock(const char* name, bool cw, int y, int bh) {
  const int X0 = 64, CWID = 50, BW = 42;
  int vi[8];
  int nv = visibleCols(FC_LABELS, 8, vi);
  ColGeo cg = colGeo(nv, 8, X0, CWID, BW);
  for (int k = 0; k < nv; k++) {
    int cx = cg.x0 + k * cg.cw + cg.cw / 2;
    int g = FC_GROUP[vi[k]];
    Cond d = haveData ? disturbed(bandDay[g])   : C_UNK;
    Cond n = haveData ? disturbed(bandNight[g]) : C_UNK;
    if (cw) { d = modeCw(d); n = modeCw(n); }
    drawBand(cx - cg.bw / 2, y,          cg.bw, bh, d);
    drawBand(cx - cg.bw / 2, y + bh + 4, cg.bw, bh, n);
  }
  tft.setFont(&lgfx::fonts::Font2);
  tft.setTextColor(COL_TEXT, COL_BG);
  tft.drawString(name, 4, y + (2 * bh + 4) / 2 - tft.fontHeight() / 2);
  drawIcon(1, 48, y + bh / 2, COL_YELLOW);
  drawIcon(5, 48, y + bh + 4 + bh / 2, COL_DIM);
}

static void wDrawPageModes() {
  const int X0 = 64, CWID = 50;
  tft.setFont(&lgfx::fonts::Font4);
  tft.setTextColor(COL_DIM, COL_BG);
  int vi[8];
  int nv = visibleCols(FC_LABELS, 8, vi);
  ColGeo cg = colGeo(nv, 8, X0, CWID, 42);
  for (int k = 0; k < nv; k++) {
    int i = vi[k];
    int cx = cg.x0 + k * cg.cw + cg.cw / 2;
    tft.drawString(FC_LABELS[i], cx - tft.textWidth(FC_LABELS[i]) / 2, 32);
  }
  bool showSsb = cfg.showSsb, showCw = cfg.showCw;
  if (!showSsb && !showCw) showSsb = showCw = true;
  int n = (showSsb ? 1 : 0) + (showCw ? 1 : 0);
  int bh = (n == 2) ? 40 : 60;
  int y = 62;
  int step = 2 * bh + 4 + 10;
  if (cfg.ssbFirst) {
    if (showSsb) { wDrawModeBlock("SSB", false, y, bh); y += step; }
    if (showCw)  { wDrawModeBlock("CW",  true,  y, bh); y += step; }
  } else {
    if (showCw)  { wDrawModeBlock("CW",  true,  y, bh); y += step; }
    if (showSsb) { wDrawModeBlock("SSB", false, y, bh); y += step; }
  }
  if (n == 2) tft.drawFastHLine(8, 62 + 2 * bh + 4 + 4, WW - 16, COL_GREY);
  tft.setFont(&lgfx::fonts::Font2);
  tft.setTextColor(COL_DIM, COL_BG);
  if (showCw) tft.drawString("CW inkl. Digital (FT8)", 8, 250);
  tft.drawString("Faustregel, keine Prognose", 8, 268);
}

// ---------------- Seite Live ----------------
static void wDrawPageLive() {
  const int X0 = 15, CW = 50, BW = 38, BASE = 210, HMAX = 140;
  int vi[9];
  int nv = visibleCols(LIVE_LABELS, 9, vi);
  ColGeo cg = colGeo(nv, 9, X0, CW, BW);
  for (int k = 0; k < nv; k++) {
    int i = vi[k];
    int cx = cg.x0 + k * cg.cw + cg.cw / 2;
    tft.setFont(&lgfx::fonts::Font4);
    tft.setTextColor(COL_DIM, COL_BG);
    tft.drawString(LIVE_LABELS[i], cx - tft.textWidth(LIVE_LABELS[i]) / 2, 34);
    int c = haveLive ? liveCount[i] : 0;
    int h = 0;
    if (haveLive) {
      h = (c >= cfg.liveGood[i]) ? HMAX : (int)((long)c * HMAX / cfg.liveGood[i]);
      if (c > 0 && h < 4) h = 4;
    }
    tft.drawRoundRect(cx - cg.bw / 2, BASE - HMAX, cg.bw, HMAX, 4, COL_GREY);
    if (h > 0) tft.fillRoundRect(cx - cg.bw / 2, BASE - h, cg.bw, h, 3, colFor(liveCond(i)));
    String sc = haveLive ? shortCount(c) : String("--");
    tft.setFont(&lgfx::fonts::Font2);
    tft.setTextColor(COL_TEXT, COL_BG);
    tft.drawString(sc, cx - tft.textWidth(sc) / 2, BASE + 8);
  }
  tft.setFont(&lgfx::fonts::Font2);
  tft.setTextColor(COL_DIM, COL_BG);
  tft.drawString(String("LIVE: WSPR-Spots der letzten ") + cfg.liveMinutes + " min", 8, 250);
  tft.drawString(String("Sender oder Empfaenger in ") + cfg.liveFields, 8, 268);
}

// ---------------- Seite Space Wx (Details) ----------------
static void wDetailCard(int x, int y, int w, int h, const char* label, const String& val, const char* unit, Cond c, int icon,
                        const char* good, const char* fair, const char* poor) {
  uint16_t col = colFor(c);
  tft.fillRoundRect(x, y, w, h, 10, COL_HDR);
  tft.drawRoundRect(x, y, w, h, 10, col);
  tft.drawRoundRect(x + 1, y + 1, w - 2, h - 2, 9, col);
  tft.setFont(&lgfx::fonts::Font4);
  tft.setTextColor(COL_DIM, COL_HDR);
  tft.drawString(label, x + 12, y + 10);
  drawIcon(icon, x + w - 28, y + 24, col);
  String v = val.length() ? val : String("--");
  if (unit[0]) v += String(" ") + unit;
  tft.setTextColor(col, COL_HDR);
  float sz = 1.5f;
  tft.setTextSize(sz);
  while (sz > 1.0f && tft.textWidth(v) > w - 16) { sz -= 0.1f; tft.setTextSize(sz); }
  tft.drawString(v, x + (w - tft.textWidth(v)) / 2, y + 42);
  tft.setTextSize(1.0f);
  const char* word = (c == C_GOOD) ? good : (c == C_FAIR ? fair : (c == C_POOR ? poor : "keine Daten"));
  tft.drawString(word, x + (w - tft.textWidth(word)) / 2, y + h - 34);
}

static void wDrawPageDetails() {
  bool d = haveData;
  const int tw = 228, th = 124;
  const int x1 = 8, x2 = WW - 8 - tw;
  const int y1 = W_HDR + 6, y2 = y1 + th + 6;
  wDetailCard(x1, y1, tw, th, "X-Ray (Flares)", solar.xray,  "",     d ? levelXray(solar.xray)   : C_UNK, 6, "ruhig", "leicht erhoeht", "Funkstoerung");
  wDetailCard(x2, y1, tw, th, "Sonnenwind",     solar.wind,  "km/s", d ? levelWind(solar.wind)   : C_UNK, 7, "ruhig", "erhoeht", "schnell");
  wDetailCard(x1, y2, tw, th, "Magnetfeld Bz",  solar.bz,    "nT",   d ? levelBz(solar.bz)       : C_UNK, 8, "ruhig", "unruhig", "gestoert");
  wDetailCard(x2, y2, tw, th, "Rauschen",       solar.noise, "",     d ? levelNoise(solar.noise) : C_UNK, 9, "leise", "mittel", "laut");
}

// ---------------- Seite Info ----------------
static void wInfoRow(int y, const char* label, const String& val, uint16_t col) {
  tft.setFont(&lgfx::fonts::Font4);
  tft.setTextColor(COL_DIM, COL_BG);
  tft.drawString(label, 12, y);
  tft.setTextColor(col, COL_BG);
  tft.drawString(val, WW - 12 - tft.textWidth(val), y);
}

static void wDrawPageInfo() {
  bool ok = WiFi.status() == WL_CONNECTED;
  String ssid = ok ? WiFi.SSID() : (apActive ? String("Bandampel-Setup") : String("getrennt"));
  if (ssid.length() > 20) ssid = ssid.substring(0, 20);
  String ip = ok ? WiFi.localIP().toString() : (apActive ? WiFi.softAPIP().toString() : String("--"));
  int rssi = ok ? WiFi.RSSI() : 0;
  uint16_t sc = !ok ? COL_RED : (rssi >= -60 ? COL_GREEN : (rssi >= -72 ? COL_YELLOW : COL_RED));
  String sig = !ok ? String("--") : String(rssi) + " dBm " + (rssi >= -60 ? "gut" : (rssi >= -72 ? "mittel" : "schwach"));
  String age = haveData ? dataAgeText() : String("");
  long up = (long)(millis() / 1000UL);
  String upt = (up >= 86400) ? String(up / 86400) + " d " + String((up % 86400) / 3600) + " h"
             : (up >= 3600  ? String(up / 3600) + " h " + String((up % 3600) / 60) + " min" : String(up / 60) + " min");
  const int y0 = 36, dy = 36;
  wInfoRow(y0,          "Firmware",   String(FW_VERSION), COL_YELLOW);
  wInfoRow(y0 + dy,     "WLAN",       ssid, ok ? COL_GREEN : COL_RED);
  wInfoRow(y0 + 2 * dy, "IP-Adresse", ip,   ok || apActive ? COL_TEXT : COL_DIM);
  wInfoRow(y0 + 3 * dy, "Signal",     sig,  sc);
  wInfoRow(y0 + 4 * dy, "Name",       cfgHostname() + ".local", COL_TEXT);
  wInfoRow(y0 + 5 * dy, "Daten",      age.length() ? String("vor ") + age : String("--"), COL_TEXT);
  wInfoRow(y0 + 6 * dy, "Laufzeit",   upt,  COL_TEXT);
}

// ---------------- Seite About ----------------
static void wDrawPageAbout() {
  tft.setFont(&lgfx::fonts::Font4);
  tft.setTextColor(COL_TEXT, COL_BG);
  tft.setTextSize(1.5f);
  tft.drawString("BANDAMPEL", 12, 36);
  tft.setTextSize(1.0f);
  tft.setTextColor(COL_DIM, COL_BG);
  tft.drawString("Version " FW_VERSION, 12, 82);
  tft.setTextColor(COL_TEXT, COL_BG);
  tft.drawString("(c) 2026", 12, 110);
  tft.drawString("Marcel Sauder", 12, 136);
  tft.drawString("aka FerienBSD", 12, 162);
  tft.setTextColor(COL_YELLOW, COL_BG);
  tft.setTextSize(1.5f);
  tft.drawString("HE9QCU", 12, 194);
  tft.setTextSize(1.0f);

  tft.qrcode(FW_URL, 300, 40, 160, 3);
  tft.setFont(&lgfx::fonts::Font2);
  tft.setTextColor(COL_DIM, COL_BG);
  drawCentered("GitHub", 380, 206);

  tft.drawFastHLine(8, 240, WW - 16, COL_GREY);
  tft.setTextColor(COL_TEXT, COL_BG);
  tft.drawString("Firmware GPL-3.0-only", 12, 246);
  tft.drawString("Hardware CERN-OHL-P-2.0", 12, 262);
  tft.drawString("Doku CC-BY-4.0", 12, 278);
  tft.setTextColor(COL_DIM, COL_BG);
  tft.drawString("Daten:", 300, 246);
  tft.drawString("HamQSL, NOAA", 300, 262);
  tft.drawString("wspr.live", 300, 278);
}

#endif
