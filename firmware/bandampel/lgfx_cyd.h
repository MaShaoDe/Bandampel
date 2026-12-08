// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 FerienBSD aka Marcel Sauder
// Display- und Touch-Konfiguration fuer ESP32-2432S028 (CYD), ILI9341, XPT2046
#pragma once
#define LGFX_USE_V1
#include <LovyanGFX.hpp>

// Einstellbar in secrets.h (vor diesem Include):
//   PANEL_ST7789 1    ST7789 statt ILI9341 (CYD mit 2 USB-Anschluessen, bei Farbstich ausprobieren)
//   PANEL_ST7796 1    4-Zoll-Modul 480x320 mit ST7796 (Versuch, UNGETESTET)
//   PANEL_ILI9488 1   4-Zoll-Modul 480x320 mit ILI9488 (Versuch, UNGETESTET)
//                     Die Anzeige ist fuer 320x240 gezeichnet und fuellt bei diesen Panels nur einen Teil.
//   PANEL_CENTER 0/1  Anzeige (320x240) in der Mitte eines groesseren Panels, bei 4 Zoll von selbst 1 (UNGETESTET)
//   UI_WIDE 1         Seiten fuer 480x320 gezeichnet (eigene Layouts, ui_wide.h), braucht PANEL_ST7796 oder PANEL_ILI9488 (UNGETESTET)
//   PANEL_ROT 0..7    Bild gedreht? Grundausrichtung des Panels (0 bis 3 = Drehung, 4 bis 7 = gespiegelt), Versuch
//   PANEL_INVERT 0/1  Farben negativ? umschalten
//   PANEL_RGB_ORDER 0/1  Rot und Blau vertauscht? umschalten
//   BOARD_DEVKIT 1    Versuchsaufbau: ESP32 DevKit auf dem Breadboard mit einem Display-Modul
//                     (ILI9341 + XPT2046 auf gemeinsamem SPI, zum Beispiel MSP2807). UNGETESTET.
//                     Pins: SCK 18, MOSI 23, MISO 19 (nur T_DO), TFT_CS 5, DC 21, RST 22,
//                     T_CS 4, LED 27. Display SDO bleibt unbeschaltet. BOOT-Taste des DevKit = GPIO 0.
#ifndef PANEL_ST7789
#define PANEL_ST7789 0
#endif
#ifndef PANEL_ST7796
#define PANEL_ST7796 0
#endif
#ifndef PANEL_ILI9488
#define PANEL_ILI9488 0
#endif
#define PANEL_BIG (PANEL_ST7796 || PANEL_ILI9488)
#ifndef UI_WIDE
#define UI_WIDE 0
#endif
#if UI_WIDE && !PANEL_BIG
#error "UI_WIDE 1 braucht PANEL_ST7796 oder PANEL_ILI9488"
#endif
#ifndef PANEL_CENTER
#define PANEL_CENTER (PANEL_BIG && !UI_WIDE)   // 320x240 Anzeige in der Mitte eines groesseren Panels (Voreinstellung bei 4 Zoll)
#endif
#ifndef PANEL_ROT
#define PANEL_ROT 0
#endif
#ifndef PANEL_INVERT
#if PANEL_ST7789
#define PANEL_INVERT 1
#else
#define PANEL_INVERT 0
#endif
#endif
#ifndef PANEL_RGB_ORDER
#define PANEL_RGB_ORDER 0
#endif

#ifndef BOARD_DEVKIT
#define BOARD_DEVKIT 0
#endif

class LGFX_CYD : public lgfx::LGFX_Device {
#if PANEL_ST7796
  lgfx::Panel_ST7796  _panel;
#elif PANEL_ILI9488
  lgfx::Panel_ILI9488 _panel;
#elif PANEL_ST7789
  lgfx::Panel_ST7789  _panel;
#else
  lgfx::Panel_ILI9341 _panel;
#endif
  lgfx::Bus_SPI       _bus;
  lgfx::Light_PWM     _light;
  lgfx::Touch_XPT2046 _touch;

public:
  LGFX_CYD() {
    {
      auto cfg = _bus.config();
#if BOARD_DEVKIT
      cfg.spi_host    = SPI3_HOST;
#else
      cfg.spi_host    = SPI2_HOST;
#endif
      cfg.spi_mode    = 0;
      cfg.freq_write  = PANEL_BIG ? 27000000 : 40000000;
      cfg.freq_read   = 16000000;
      cfg.spi_3wire   = false;
      cfg.use_lock    = true;
      cfg.dma_channel = SPI_DMA_CH_AUTO;
#if BOARD_DEVKIT
      cfg.pin_sclk    = 18;
      cfg.pin_mosi    = 23;
      cfg.pin_miso    = 19;   // nur fuer den Touch (T_DO), Display SDO bleibt offen
      cfg.pin_dc      = 21;
#else
      cfg.pin_sclk    = 14;
      cfg.pin_mosi    = 13;
      cfg.pin_miso    = -1;   // wie im Werksprogramm
      cfg.pin_dc      = 2;
#endif
      _bus.config(cfg);
      _panel.setBus(&_bus);
    }
    {
      auto cfg = _panel.config();
#if BOARD_DEVKIT
      cfg.pin_cs           = 5;
      cfg.pin_rst          = 22;
#else
      cfg.pin_cs           = 15;
      cfg.pin_rst          = -1;
#endif
      cfg.pin_busy         = -1;
#if PANEL_BIG && PANEL_CENTER
      cfg.panel_width      = 240;   // Fenster 240x320 (wie beim CYD) in der Mitte des Speichers 320x480
      cfg.panel_height     = 320;
      cfg.offset_x         = 40;
      cfg.offset_y         = 80;
#elif PANEL_BIG
      cfg.panel_width      = 320;
      cfg.panel_height     = 480;
      cfg.offset_x         = 0;
      cfg.offset_y         = 0;
#else
      cfg.panel_width      = 240;
      cfg.panel_height     = 320;
      cfg.offset_x         = 0;
      cfg.offset_y         = 0;
#endif
      cfg.offset_rotation  = PANEL_ROT;
      cfg.readable         = false;
      cfg.invert           = PANEL_INVERT;
      cfg.rgb_order        = PANEL_RGB_ORDER;
      cfg.dlen_16bit       = false;
      cfg.bus_shared       = BOARD_DEVKIT ? true : false;
      _panel.config(cfg);
    }
    {
      auto cfg = _light.config();
#if BOARD_DEVKIT
      cfg.pin_bl      = 27;
#else
      cfg.pin_bl      = 21;
#endif
      cfg.invert      = false;
      cfg.freq        = 44100;
      cfg.pwm_channel = 7;
      _light.config(cfg);
      _panel.setLight(&_light);
    }
    {
      auto cfg = _touch.config();
      cfg.x_min           = 300;
      cfg.x_max           = 3900;
      cfg.y_min           = 3700;
      cfg.y_max           = 200;
      cfg.offset_rotation = 0;
      cfg.freq            = 1000000;
#if BOARD_DEVKIT
      cfg.pin_int         = -1;   // T_IRQ unbeschaltet, Touch wird abgefragt
      cfg.bus_shared      = true;
      cfg.spi_host        = SPI3_HOST;
      cfg.pin_sclk        = 18;
      cfg.pin_mosi        = 23;
      cfg.pin_miso        = 19;
      cfg.pin_cs          = 4;
#else
      cfg.pin_int         = 36;
      cfg.bus_shared      = false;
      cfg.spi_host        = SPI3_HOST;
      cfg.pin_sclk        = 25;
      cfg.pin_mosi        = 32;
      cfg.pin_miso        = 39;
      cfg.pin_cs          = 33;
#endif
      _touch.config(cfg);
      _panel.setTouch(&_touch);
    }
    setPanel(&_panel);
  }

#if PANEL_CENTER
  // Einmal beim Start: ganzen Schirm schwarz machen, danach gilt wieder das kleine Fenster in der Mitte.
  void centerClear() {
    auto keep = _panel.config();
    auto full = keep;
    full.panel_width  = 320;
    full.panel_height = 480;
    full.offset_x     = 0;
    full.offset_y     = 0;
    _panel.config(full);
    setRotation(0);
    fillScreen(TFT_BLACK);
    _panel.config(keep);
  }
#endif
};
