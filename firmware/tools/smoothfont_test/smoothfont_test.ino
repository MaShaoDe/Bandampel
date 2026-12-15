// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 FerienBSD aka Marcel Sauder
// Vergleichstest Schriften auf dem CYD (ILI9341, 320x240, quer). UNGETESTET, nicht kompiliert.
// Zeigt denselben Text 3 Mal: Font4 (heute), DejaVu (in LovyanGFX eingebaut, geglaettet),
// VLW-Smooth-Font (aus fonts.h im Flash, kein Dateisystem noetig).
// Board wie bandampel: sketch.yaml dort (Huge APP). Bibliothek LovyanGFX wie bei bandampel.
#include "../../bandampel/lgfx_cyd.h"
#include "fonts.h"

static LGFX_CYD tft;

static void zeile(int y, const char* kopf, uint16_t c) {
  tft.setTextColor(0x7BEF, TFT_BLACK);
  tft.setFont(&lgfx::fonts::Font2);
  tft.drawString(kopf, 4, y);
  tft.setTextColor(c, TFT_BLACK);
}

void setup() {
  tft.init();
  tft.setRotation(1);
  tft.setBrightness(180);
  tft.fillScreen(TFT_BLACK);
  tft.setTextDatum(top_left);
  const uint16_t gelb = tft.color565(240, 190, 0);
  const uint16_t gruen = tft.color565(0, 200, 80);

  // 1. Heute: Bitmap-Font4
  zeile(2, "1 Font4 (heute)", gelb);
  tft.setFont(&lgfx::fonts::Font4);
  tft.drawString("SFI 142  20m offen", 4, 18);
  tft.drawString("Bänder öffnen 14:32", 4, 44);

  // 2. In LovyanGFX eingebaut, geglaettet (kein Upload noetig)
  zeile(84, "2 DejaVu24 (eingebaut)", gruen);
  tft.setFont(&lgfx::fonts::DejaVu24);
  tft.drawString("SFI 142  20m offen", 4, 100);
  tft.drawString("Bänder öffnen 14:32", 4, 128);

  // 3. VLW-Smooth-Font aus Flash
  zeile(166, "3 VLW 28 / 16 px (Flash)", gruen);
  tft.loadFont(vlw28);
  tft.drawString("SFI 142  20m offen", 4, 182);
  tft.unloadFont();
  tft.loadFont(vlw16);
  tft.drawString("Bänder öffnen 14:32 UTC  Rufzeichen 10°", 4, 216);
  tft.unloadFont();
}

void loop() { delay(1000); }
