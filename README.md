# Bandampel

<p align="center"><img src="docs/bilder/teaser.jpg" alt="Bandampel: HF-Ausbreitung auf einen Blick" width="480"></p>

*HF-Ausbreitung auf einen Blick: Welches Band läuft gerade, und wofür?*

Die Bandampel ist ein kleines ESP32-Gerät mit Farbdisplay für Funkamateure. Sie zeigt Sonnendaten und Bandbedingungen als Ampel: grün, gelb, rot, für Tag und Nacht, getrennt für SSB und CW. Das Gerät holt die Daten selbst per WLAN (Heimnetz oder Handy-Hotspot). Du stellst alles im Browser ein, ohne Programmieren.

Es gibt 2 Varianten mit derselben Firmware:

| | CYD 2,8 Zoll | 4 Zoll |
|---|---|---|
| Hardware | Fertiges Board «ESP32-2432S028» | ESP32 DevKit mit 4-Zoll-Display (ST7796) |
| Aufwand | Einstecken und flashen | 12 Drähte verbinden und flashen |
| Bild | 320 x 240 | 480 x 320 |

## So sieht es aus

![Seite Solar](docs/bilder/02_uebersicht.jpg)
![Seite Bands](docs/bilder/04_baender.jpg)

Alle Seiten und das Web-Menü zeigt das [Benutzerhandbuch](docs/Benutzerhandbuch.md).

## Selbst bauen in 3 Schritten

1. **Teile besorgen:** [Stückliste](docs/Stueckliste.md) (Suchbegriffe für AliExpress und Co., beide Varianten).
2. **Zusammenstecken:** [Aufbau](docs/Aufbau.md). Beim CYD entfällt das, beim 4 Zoll gibt es eine Verkabelungstabelle.
3. **Firmware aufspielen:** [Flashen](docs/Flashen.md), mit Arduino IDE (Maus) oder arduino-cli (Terminal), Windows und macOS, mit Fehlertabelle.

Danach [Einrichten](docs/Einrichten.md): WLAN, Rufzeichen, Seiten. Ein 3D-gedrucktes Gehäuse suchst du am besten auf Thingiverse, Printables oder MakerWorld. Ein eigenes gibt es noch nicht.

## Was sie kann

- Bis zu 10 Seiten, automatischer Wechsel, beim CYD auch per Touch: Solar, Space Wx, Greyline, Bands, Mode, WSPR, Info, About, dazu optional Bandplan (SSB-Bereiche) und Baken (NCDXF).
- Bandprognose 80 m bis 10 m, Tag und Nacht, getrennt für SSB und CW.
- Live-Aktivität aus gemessenen WSPR-Spots, auch für 160 m.
- Sonnenseite mit Auf- und Untergang, Tageslänge und Grayline.
- Weltraumwetter: X-Ray, Sonnenwind, Magnetfeld, Rauschen.
- Web-Menü: Seiten ein und aus, Reihenfolge, Bänder, bis zu 5 WLAN-Netze, Notfall-WLAN, Bild drehen.
- CYD: automatische Helligkeit nach Lichtsensor. Beide Varianten: Werkseinstellung per BOOT-Taste (10 Sekunden).

Farben: Grün gut, Gelb mittel, Rot schlecht, Grau keine Daten. Was die Werte bedeuten, steht im [Benutzerhandbuch](docs/Benutzerhandbuch.md).

## Dokumentation

| Datei | Inhalt |
|---|---|
| [Stückliste](docs/Stueckliste.md) | Was du brauchst |
| [Aufbau](docs/Aufbau.md) | Zusammenstecken |
| [Flashen](docs/Flashen.md) | Firmware aufspielen, Fehlerhilfe |
| [Einrichten](docs/Einrichten.md) | Erster Start, Web-Menü, Helligkeit |
| [Benutzerhandbuch](docs/Benutzerhandbuch.md) | Bedienung und Seiten |
| [Firmware_V1.md](docs/Firmware_V1.md) | Technik für Entwickler |
| [CHANGELOG.md](CHANGELOG.md) | Alle Versionen |

## Datenquellen

Die Bandprognose stammt von HamQSL (N0NBH), die Rohdaten ergänzend von NOAA SWPC. Die Live-Aktivität kommt aus gemessenen WSPR-Spots von wspr.live. Die Quellen sind für nicht-kommerzielle Nutzung gedacht, das Gerät fragt sie nur alle 15 bis 30 Minuten ab. Bitte nicht öfter. HamQSL kennt 160 m nicht, deshalb steht 160 m nur auf der WSPR-Seite.

## Platinen und Bausätze

Bastlerprojekt. Platinen und Bausätze gibt es auf Anfrage zum Materialpreis, solange Vorrat, ohne Gewährleistung und ohne CE-Prüfung. Betrieb auf eigene Verantwortung. Anfragen über einen «Issue» auf GitHub oder an HE9QCU. Gemeinsame Lötworkshops (zum Beispiel im Funkclub oder Fab Lab) sind möglich, das Material wird zum Selbstkostenpreis weitergegeben. Es gibt keinen Verkauf mit Gewinn.

## Lizenzen

Firmware GPL-3.0-only, Hardware CERN-OHL-P-2.0, Dokumentation CC-BY-4.0. Details in [LICENSE.md](LICENSE.md).

## English summary

Bandampel is a small ESP32 device with a colour display that shows HF propagation for ham radio as a traffic light: solar data and band conditions from 80 m to 10 m, day and night, for SSB and CW. It fetches the data over Wi-Fi and is configured in the browser. Two variants run the same firmware: the ready-made "Cheap Yellow Display" board ESP32-2432S028 (2.8 inch) and an ESP32 DevKit with a 4 inch ST7796 display (480x320). Build guide (German): [Stückliste](docs/Stueckliste.md) (parts list), [Aufbau](docs/Aufbau.md) (wiring), [Flashen](docs/Flashen.md) (flashing), [Einrichten](docs/Einrichten.md) (setup). Firmware is GPL-3.0-only, hardware CERN-OHL-P-2.0, documentation CC-BY-4.0. Band forecasts come from HamQSL, please poll sparingly. Hobby project: boards and kits are available on request at material cost while stocks last, without warranty and without CE conformity assessment, use at your own risk. Contact via a GitHub issue or call sign HE9QCU. The data sources are intended for non-commercial use.

Copyright (c) 2026 Marcel Sauder aka FerienBSD
