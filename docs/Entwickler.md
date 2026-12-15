<!-- SPDX-License-Identifier: CC-BY-4.0 -->
<!-- Copyright (c) 2026 Marcel Sauder aka FerienBSD -->
# Entwickler: Technik zum Programm

Für alle, die den Quellcode anpassen wollen. Bedienung: [Benutzerhandbuch](Benutzerhandbuch.md). Aufspielen: [Flashen](Flashen.md). Einrichten über das Web-Menü: [Einrichten](Einrichten.md).

## Aufbau des Projekts

- `firmware/bandampel/bandampel.ino`: Hauptprogramm (Abruf, Seiten, Anzeige).
- `firmware/bandampel/settings.h`: Laufzeit-Konfiguration (Struktur `Cfg`, Speichern im Flash).
- `firmware/bandampel/webcfg.h`: Web-Menü.
- `firmware/bandampel/ui_wide.h`: Layout für 480 x 320 (Variante 4 Zoll, nur mit `UI_WIDE 1`).
- `firmware/bandampel/fonts_smooth.h` und `fonts_vlw.h`: geglättete VLW-Schriften (16 und 28 px). Vorgabe: an bei 4 Zoll (`UI_WIDE`), aus beim CYD 2,8 Zoll (Platz reicht nicht, Marcel 15.12.2026). `SMOOTH_FONTS 0` oder `1` in `secrets.h` überschreibt das. `fonts_vlw.h` wird mit `firmware/tools/smoothfont/make_vlw.py` erzeugt (Pillow, DejaVu Sans Condensed Bold). Ungetestet.
- `firmware/bandampel/lgfx_cyd.h`: Display- und Pin-Konfiguration für LovyanGFX.
- `firmware/bandampel/secrets.h.example`: Vorlage für `secrets.h` (privat, nie committen).
- `firmware/bandampel/sketch.yaml`: Board und Flash-Aufteilung für `arduino-cli`.
- `firmware/tools/cyd_id`: Hilfsprogramm, das den Display-Chip des CYD ermittelt.

Hinweis: Der Arduino-Präprozessor erzeugt Funktionsprototypen vor den Typdefinitionen im `.ino`. Typen, die in Funktionssignaturen vorkommen, gehören deshalb in einen Header (zum Beispiel `ColGeo` in `settings.h`), sonst bricht das Kompilieren mit «does not name a type» ab.

## Bauen und hochladen

```bash
arduino-cli core update-index
arduino-cli core install esp32:esp32
arduino-cli lib install LovyanGFX
cd firmware/bandampel
cp secrets.h.example secrets.h   # WLAN-Daten eintragen
arduino-cli compile && arduino-cli upload -p DEIN_PORT
arduino-cli monitor -p DEIN_PORT -c baudrate=115200
```

`sketch.yaml` setzt das Board (`esp32:esp32:esp32`) und die Flash-Aufteilung «Huge APP» (3 MB für das Programm, ohne OTA). Mit der Standard-Aufteilung (1,3 MB) ist der Sketch zu gross. Gibst du `--fqbn` selbst an, ergänze `:PartitionScheme=huge_app`. Getestet mit esp32 Core 3.3.12 und LovyanGFX 1.2.19.

## Einstellungen und Vorrang

Alle Einstellungen laufen über eine Laufzeit-Konfiguration (`settings.h`). Die Werte in `secrets.h` sind die Vorgabe. Was im Web-Menü gespeichert wird, liegt im Flash (Bereich «cfg») und hat Vorrang. Diese Werte überleben `arduino-cli upload`. Gelöscht werden sie nur durch «Werkseinstellung», die BOOT-Taste (10 Sekunden), «erase all» oder das Schreiben einer fertigen `merged.bin` ab Adresse 0x0. Danach gelten wieder die Vorgaben aus `secrets.h`.

Wichtige Defines in `secrets.h` (alle optional, vollständige Liste mit Kommentaren in `secrets.h.example`):

| Define | Wirkung |
|---|---|
| `WIFI_LIST` | WLAN-Netze (Name, Passwort) |
| `CALLSIGN` | Rufzeichen, klein in der Fusszeile |
| `TZ_DEFAULT` | Zeitzone (POSIX), Vorgabe Zürich |
| `SUN_LAT`, `SUN_LON` | Standort für die Sonnenzeiten (Vorgabe Frauenfeld) |
| `UNIT_NUMBER` | Gerätenummer 1 bis 999 (Name im Netz `bandampel-001`) |
| `MENU_PASSWORD` | Passwort für das Web-Menü, leer heisst keines |
| `AUTO_PAGE_MS` | Seitenwechsel im AUTO-Modus in Millisekunden (Vorgabe 10000) |
| `PAGE_OVERVIEW`, `PAGE_FORECAST`, `PAGE_MODES`, `PAGE_LIVE`, `PAGE_DETAILS`, `PAGE_SUN`, `PAGE_INFO`, `PAGE_ABOUT` | Seiten ein (1) oder aus (0), Vorgabe alle an |
| `PAGE_PLAN`, `PAGE_BEACON` | Optionale Seiten Bandplan und Baken, Vorgabe aus |
| `SHOW_SSB`, `SHOW_CW`, `SSB_FIRST` | Betriebsarten auf der Seite Mode |
| `LIVE_FIELDS`, `LIVE_MINUTES` | Region und Zeitfenster der WSPR-Seite |
| `BRIGHT_MODE`, `BRIGHT_DAY_PCT`, `BRIGHT_NIGHT_PCT`, `LDR_*` | Helligkeit und Lichtsensor |
| `PANEL_ST7789`, `PANEL_INVERT`, `PANEL_RGB_ORDER` | Display-Anpassung beim CYD |

Ist keine Seite eingeschaltet, bleibt die Übersicht. Ist die WSPR-Seite aus, wird wspr.live auch nicht abgefragt.

## Datenabruf

- Bandprognose: HamQSL (N0NBH), Abruf alle 30 Minuten (`FETCH_OK_MS`), bei Fehler nach 2 Minuten erneut (`FETCH_RETRY_MS`). HamQSL aktualisiert selbst nur etwa alle 3 Stunden.
- WSPR: wspr.live, Abruf alle 15 Minuten (`LIVE_OK_MS`), eine kleine Abfrage für alle Bänder. Der Dienst wird von Freiwilligen betrieben, bitte nicht öfter abfragen.
- Baken-Seite und Bandplan rechnen im Gerät, sie holen nichts aus dem Netz.

## Seiten und Auswertung

- **Betriebsart (CW und SSB):** HamQSL liefert keine Prognose pro Betriebsart. Die Seite ist eine Faustregel: CW und Digital (FT8) kommen mit ca. 10 bis 15 dB weniger Signal aus als SSB und werden deshalb eine Stufe besser bewertet. Bei K ab 5 (gestört) werden beide eine Stufe schlechter bewertet.
- **WSPR (Live-Aktivität):** 160 m liefert HamQSL nicht, die Seite zeigt deshalb gemessene Aktivität aller 9 Bänder (160 m bis 10 m): Zahl der WSPR-Spots im Zeitfenster, bei denen Sender oder Empfänger in der Region liegen (Vorgabe Locator-Felder JN und JO). Es ist Aktivität, keine Prognose. Die Farbschwellen pro Band stellst du im Web-Menü ein (Reiter «Station und Daten»), dort steht neben jedem Band die aktuelle Zahl.
- **Greyline (Sonne):** Sonnenbogen mit aktueller Position (nachts der Mond), Aufgang, Untergang, Tageslänge und Countdown. In den 30 Minuten vor und nach Auf- und Untergang steht «GRAYLINE AKTIV». Die Zeiten werden im Gerät berechnet (Genauigkeit etwa 1 bis 2 Minuten) und in Ortszeit angezeigt. Das «aktiv»-Fenster ist eine Faustregel.
- **Space Wx:** 4 Karten mit farbigem Rahmen. Einstufung als Faustregel (Vorschlag): X-Ray A oder B grün, C gelb, M oder X rot. Sonnenwind unter 400 km/s grün, unter 600 gelb, sonst rot. Bz ab minus 3 grün, ab minus 8 gelb, darunter rot. Rauschen S0 bis S1 grün, S2 bis S3 gelb, ab S4 rot.
- **Baken (NCDXF):** Aus der UTC-Zeit berechnet. Zyklus 180 Sekunden, 10 Sekunden pro Slot, 18 Baken auf 5 Frequenzen (14.100, 18.110, 21.150, 24.930, 28.200 kHz). Die Bake auf der Frequenz f im Slot k ist (k minus f) mod 18. Der Betriebsstatus der einzelnen Baken ist nicht abgeglichen.
- **Bandplan:** SSB-Bereiche nach dem IARU-Region-1-Bandplan, fest im Code, mit optionalem 11-m-Band (CB).

## Nachtmodus einstellen (Lichtsensor des CYD)

1. Firmware hochladen, Monitor öffnen: Alle 5 Sekunden erscheint `LDR roh: <Wert>`.
2. Wert bei Tageslicht notieren, dann den Lichtsensor (kleiner Fotowiderstand neben dem Display) mit dem Finger abdecken und den Wert im Dunkeln notieren.
3. In `secrets.h` die Mitte als `LDR_THRESHOLD` eintragen. Wird der Wert im Dunkeln kleiner, zusätzlich `#define LDR_NIGHT_IS_HIGH false`.
4. Neu hochladen.

Helligkeit in Prozent, 3 Modi (`BRIGHT_MODE` oder im Web-Menü): 0 fest auf dem Tageswert, 1 Tag oder Nacht mit Schwelle, 2 stufenlos. Stufenlos geht die Helligkeit zwischen den Sensorwerten «hell» (`LDR_BRIGHT`) und «dunkel» (`LDR_DARK`) gleitend vom Tag- zum Nachtwert. Die Kalibrierung geht im Web-Menü mit 2 Knöpfen. Vorgabe: Tag 60 %, Nacht 10 %. `LDR_HYST` (Vorgabe 150) stellt die Empfindlichkeit ein.

## Web-Menü: Technik

- Name im Netz `bandampel-001.local` (Nummer = `UNIT_NUMBER`). Geht das nicht, die IP-Adresse von der Seite «Info» verwenden.
- Passwort: Ist ein Menü-Passwort gesetzt, fragt der Browser danach (Benutzer `admin`). Die Übertragung ist unverschlüsselt (HTTP), das Passwort schützt also nur vor zufälligem Zugriff im Heimnetz.
- Werkseinstellung im Menü: Zur Bestätigung ist das Menü-Passwort einzugeben, ohne gesetztes Passwort `000000`.
- Notfall-WLAN: Findet das Gerät 60 Sekunden lang kein bekanntes WLAN, öffnet es das WLAN «Bandampel-Setup» (`http://192.168.4.1`). Ist ein Menü-Passwort mit mindestens 8 Zeichen gesetzt, gilt es auch als WLAN-Passwort, sonst ist das Notfall-WLAN offen. Findet das Gerät wieder ein bekanntes Netz, schliesst es sich. Im Notfall-Modus sucht das Gerät nur alle 5 Minuten nach dem bekannten Netz.
- WLAN-Wiederverbindung: Zwischen 2 Versuchen wartet das Gerät `WIFI_RETRY_S` Sekunden (Vorgabe 30, im Menü 5 bis 600). Jeder Versuch dauert bis zu 20 Sekunden.
- Die Texte der Seite «About» und des Reiters «Über» stehen fest im Code (`FW_VERSION`, `FW_URL`) und sind im Menü nicht änderbar.

## Notausgang: BOOT-Taste

10 Sekunden im Betrieb halten (ab 5 Sekunden Countdown, Loslassen bricht ab). Bei 0 werden alle im Menü gespeicherten Werte gelöscht und das Gerät startet neu. Die Taste darf beim Einschalten nicht gedrückt sein, sonst startet der ESP32 in den Flash-Modus.

## Anzeige-Treiber

Standard ist der ILI9341-Treiber. Am CYD mit 2 USB-Anschlüssen (Display oft ST7789) getestet: `PANEL_ST7789 1` ergibt ein weisses Display, `PANEL_INVERT 1` kehrt alle Farben um, `PANEL_RGB_ORDER 1` vertauscht Rot und Blau. Die Farben sind etwas ungenau (leichter Blaustich), das ist nach Test so belassen.

## Fertige .bin für den Release (ungetestet)

Für Nachbauer ohne Entwicklungsumgebung (siehe [Flashen](Flashen.md), Kapitel 4c) liegt zu einem Release eine Datei `bandampel.ino.merged.bin` (CYD mit ILI9341, etwa 4 MB). So wird sie gebaut:

1. Eine `secrets.h` aus `secrets.h.example` verwenden, ohne eigene WLAN-Daten und ohne Rufzeichen. Die Datei wird in die `.bin` einkompiliert. Eine private `secrets.h` darf nie in eine veröffentlichte `.bin` gelangen.
2. `arduino-cli compile --export-binaries` im Ordner `firmware/bandampel`. Die Datei `bandampel.ino.merged.bin` liegt dann unter `build/` (Ordner in der `.gitignore`).
3. Dem Release hinzufügen: `gh release upload v<Version> build/esp32.esp32.esp32/bandampel.ino.merged.bin --repo MaShaoDe/Bandampel`.

Die Adressen der Teile (Bootloader 0x1000, Partitionen 0x8000, boot_app0 0xe000, Programm 0x10000) stehen im Upload-Protokoll von arduino-cli. Die zusammengefasste Datei wird ab Adresse 0x0 geschrieben. Eine Datei für die Variante 4 Zoll gibt es noch nicht.

## Variante 4 Zoll (ESP32 DevKit)

Zusätzlich zum CYD läuft die Firmware auf einem ESP32 DevKit mit Display-Modul. Der CYD bleibt die Standardvariante. Die Variante schaltest du in `secrets.h` ein (siehe [Aufbau](Aufbau.md) und `secrets.h.example`): `BOARD_DEVKIT 1`, `PANEL_ST7796 1`, `UI_WIDE 1`, `BRIGHT_MODE 0`.

Getestet (Marcel Sauder, 12.12.2026): DevKit mit 4-Zoll-Modul 480 x 320, Treiber ST7796, mit `UI_WIDE 1` füllen alle Seiten die ganze Fläche (Layout in `ui_wide.h`). Ohne `UI_WIDE` läuft das Bild 320 x 240 in der Mitte. Ungetestet: ILI9488 (`PANEL_ILI9488 1`), das 2,8-Zoll-Modul am DevKit, Touch auf der Variante. Ohne Lichtsensor `BRIGHT_MODE 0`. Die BOOT-Taste des DevKit (GPIO0) wirkt wie beim CYD. Ist das Bild verdreht, `PANEL_ROT` 0 bis 3 probieren oder im Web-Menü «Bild um 180° drehen». Die Pins stehen in [Aufbau](Aufbau.md) und in `lgfx_cyd.h`.
