<!-- SPDX-License-Identifier: CC-BY-4.0 -->
<!-- Copyright (c) 2026 Marcel Sauder aka FerienBSD -->
# Aufbau: Zusammenstecken

Teile besorgt? Wenn nicht, zuerst die [Stückliste](Stueckliste.md).

## Variante A: CYD

Es gibt nichts zusammenzubauen. USB-Kabel an das Board und an den Computer, weiter bei [Nachbauen](Nachbauen.md).

## Variante B: 4 Zoll mit ESP32 DevKit

Das Display und das DevKit werden mit 12 Drähten verbunden. Die Nummern sind GPIO-Nummern des ESP32, nicht die Position auf dem Board. Die Beschriftung der Pins steht auf dem DevKit (zum Beispiel `D5` oder `GPIO5`) und auf dem Display-Modul. Bei einem Fehler kann das Display Schaden nehmen, deshalb vor dem Einstecken des USB-Kabels alles zweimal prüfen.

| Display-Pin | DevKit |
|---|---|
| VCC | 3V3 |
| GND | GND |
| CS | GPIO5 |
| RESET | GPIO22 |
| DC | GPIO21 |
| SDI (MOSI) und T_DIN | GPIO23 |
| SCK und T_CLK | GPIO18 |
| T_DO | GPIO19 |
| T_CS | GPIO4 |
| LED | GPIO27 |
| SDO, T_IRQ | offen lassen |

Das sind 10 Anschlüsse am DevKit, weil SDI und T_DIN sowie SCK und T_CLK je auf denselben Pin gehen. Die Belegung ist am Gerät getestet (ESP32 DevKit mit 4-Zoll-Modul, ST7796). Andere Display-Module können die Pins anders beschriften, im Zweifel zählt die Funktion (zum Beispiel SDI = MOSI).

### Einstellungen für Variante B

Vor dem Aufspielen die Datei `secrets.h` anlegen (siehe [Nachbauen](Nachbauen.md), Kapitel 3) und dort diese Zeilen einschalten (ohne `//` am Anfang):

```
#define BOARD_DEVKIT 1
#define PANEL_ST7796 1
#define UI_WIDE 1
#define BRIGHT_MODE 0
```

Ist das Bild verdreht, probiere `#define PANEL_ROT` mit 0 bis 3. Die Datei `secrets.h` kommt nie in ein öffentliches Repository.

Hat dein Display den Chip ILI9488 statt ST7796, ersetze `PANEL_ST7796` durch `PANEL_ILI9488`. Das ist ungetestet.

### Bekannt

Touch ist auf Variante B nicht getestet. Die Seiten wechseln von selbst (AUTO). Die BOOT-Taste des DevKit (GPIO0) wirkt wie beim CYD.

## Weiter

Firmware aufspielen: [Nachbauen](Nachbauen.md). Bedienung: [Benutzerhandbuch](Benutzerhandbuch.md).
