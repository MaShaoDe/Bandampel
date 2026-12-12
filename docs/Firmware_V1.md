# Firmware V1 (CYD)

Status: läuft am Gerät (CYD). Bedienung und Funktionsumfang: [Benutzerhandbuch](Benutzerhandbuch.md).

## Einrichten (einmalig)

```bash
arduino-cli core update-index
arduino-cli core install esp32:esp32
arduino-cli lib install LovyanGFX
cd firmware/bandampel
cp secrets.h.example secrets.h   # WLAN-Daten eintragen
```

## Bauen und hochladen

Diese Seite beschreibt den Weg mit `arduino-cli`. Mit der Arduino IDE (mit Maus) geht es auch, siehe [Nachbauen.md](Nachbauen.md).

```bash
arduino-cli compile firmware/bandampel && arduino-cli upload -p /dev/cu.wchusbserial110 firmware/bandampel
arduino-cli monitor -p /dev/cu.wchusbserial110 -c baudrate=115200
```

Die Datei `firmware/bandampel/sketch.yaml` setzt das Board (`esp32:esp32:esp32`) und die Flash-Aufteilung «Huge APP» (3 MB für das Programm, ohne OTA). Mit der Standard-Aufteilung (1,3 MB) ist der Sketch zu gross und das Kompilieren bricht mit «Textbereich überschreitet den verfügbaren Platz» ab. Gibst du `--fqbn` selbst an, ergänze `:PartitionScheme=huge_app`.

## Bedienung

Seite wechseln: Display antippen oder BOOT-Taste. 8 Seiten: Solar, Space Wx, Greyline, Bands, Mode, WSPR, Info, About (so heissen sie in der Kopfzeile). Ausführlich im [Benutzerhandbuch](Benutzerhandbuch.md).

## Anpassen

- Zeit: Hauptuhr in Zürcher Zeit (MEZ/MESZ, automatische Sommerzeit), daneben klein die UTC-Zeit mit Z. Andere Zeitzone: im Web-Menü (Reiter Station und Daten) oder mit `TZ_DEFAULT` in `secrets.h`.
- Bild gedreht: `ROTATION` in `bandampel.ino` von 1 auf 3.
- Farbstich: Beim CYD mit 2 USB-Anschlüssen hat sich keine Einstellung bewährt, der Standard bleibt (siehe Abschnitt «Anzeige-Treiber» unten). Zum Ausprobieren stehen `PANEL_ST7789`, `PANEL_INVERT` und `PANEL_RGB_ORDER` in `secrets.h` bereit.
- Nachtmodus: Empfindlichkeit über `LDR_THRESHOLD` (Schwelle) und `LDR_HYST` (Toleranz, Standard 150) in `secrets.h`.
- Mehrere WLAN-Netze (Heimnetz, Hotspot): Liste in `secrets.h`.

## Quelle

Bandprognose: HamQSL (N0NBH), Abruf alle 30 Minuten.

## Nachtmodus einstellen

1. Firmware hochladen, Monitor öffnen: Alle 5 Sekunden erscheint `LDR roh: <Wert>`.
2. Wert bei Tageslicht notieren, dann den Lichtsensor (kleiner Fotowiderstand neben dem Display) mit dem Finger abdecken und den Wert im Dunkeln notieren.
3. In `secrets.h` die Mitte als `LDR_THRESHOLD` eintragen. Wird der Wert im Dunkeln kleiner, zusätzlich `#define LDR_NIGHT_IS_HIGH false`.
4. Neu hochladen. Im Dunkeln wird die Helligkeit auf `BRIGHT_NIGHT_PCT` gesenkt.

Helligkeit in Prozent, 3 Modi (`BRIGHT_MODE` oder im Web-Menü): 0 fest auf dem Tageswert, 1 Tag oder Nacht mit Schwelle, 2 stufenlos. Stufenlos geht die Helligkeit zwischen den Sensorwerten «hell» (`LDR_BRIGHT`) und «dunkel» (`LDR_DARK`) gleitend vom Tag- zum Nachtwert, mit sanftem Übergang. Die Kalibrierung geht im Web-Menü mit 2 Knöpfen. Vorgabe: Tag 60 %, Nacht 10 %.

## Betriebsart (CW und SSB)

HamQSL liefert keine Prognose pro Betriebsart. Die Seite ist eine Faustregel (Vorschlag): CW und Digital (FT8) kommen mit ca. 10 bis 15 dB weniger Signal aus als SSB und werden deshalb eine Stufe besser bewertet. Bei K ab 5 (gestört) werden beide eine Stufe schlechter bewertet.

## Rufzeichen

In `secrets.h`: `#define CALLSIGN "HE9QCU"`. Es steht dann klein in der Fusszeile aller Seiten. Die Datei bleibt privat.

## Seitenwechsel: Auto oder Halten

- Kurz tippen oder BOOT-Taste kurz drücken: nächste Seite.
- Lang drücken (ca. 0,8 s): zwischen **AUTO** (Seiten wechseln alle 10 Sekunden) und **HALT** (bleibt auf der Seite) umschalten. Der Zustand steht unten im Display und wird im Gerät gespeichert.
- Intervall ändern: in `secrets.h` `#define AUTO_PAGE_MS 15000` (in Millisekunden).

## Reihenfolge SSB und CW

Standard: SSB oben, CW unten. Umkehren in `secrets.h` mit `#define SSB_FIRST 0`.

## Seiten ein- und ausschalten

Alle Seiten sind einzeln schaltbar, in `secrets.h` (1 = an, 0 = aus, Standard alle an):

```cpp
#define PAGE_OVERVIEW 1   // Übersicht
#define PAGE_FORECAST 1   // Prognose Bänder (80m bis 10m)
#define PAGE_MODES 1      // Prognose Betriebsart
#define PAGE_LIVE 1       // Live-Aktivität (inkl. 160m)
#define PAGE_DETAILS 1    // Details
```

Auf der Seite Betriebsart lassen sich SSB und CW einzeln schalten: `#define SHOW_SSB 0` oder `#define SHOW_CW 0`. Ist nur eine Betriebsart an, werden die Balken grösser. Sind alle Seiten aus, bleibt die Übersicht. Ist `PAGE_LIVE` aus, wird wspr.live auch nicht abgefragt.

## Live-Aktivität (WSPR)

- 160m liefert HamQSL nicht. Die Live-Seite zeigt deshalb **gemessene Aktivität** aller 9 Bänder (160m bis 10m): Anzahl WSPR-Spots der letzten 30 Minuten, bei denen Sender oder Empfänger in der Region liegt (Standard Locator-Felder JN und JO).
- Quelle: wspr.live (Abfrage alle 15 Minuten, eine kleine Abfrage für alle Bänder). Der Dienst wird von Freiwilligen betrieben, bitte nicht öfter abfragen.
- Region und Zeitfenster: `#define LIVE_FIELDS "'JN','JO'"` und `#define LIVE_MINUTES 30`.
- Es ist Aktivität, keine Prognose, und sagt nichts über Betriebsart. Die Farbschwellen (rot, gelb, grün) pro Band sind ein Vorschlag und müssen im Betrieb eingestellt werden (`LIVE_FAIR` und `LIVE_GOOD` in `bandampel.ino`). Die gemessenen Zahlen stehen im seriellen Monitor (`wspr.live (...)`).

## Sonnenaufgang und Sonnenuntergang

Die Seite «Greyline» (Sonne, nach «Space Wx») zeigt einen Sonnenbogen mit der aktuellen Position (nachts den Mond unter dem Horizont), Aufgang, Untergang, Tageslänge und einen Countdown zum nächsten Ereignis. In den 30 Minuten vor und nach Auf- und Untergang steht «GRAYLINE AKTIV». In dieser Dämmerungszone sind die tiefen Bänder (160, 80, 40 m) oft besonders gut. Das ist eine Faustregel, keine Prognose. Auf der Seite «Bänder» ist die Zeile Tag (Sonne) oder Nacht (Mond) hell, wenn sie gerade gilt. Die Zeiten werden im Gerät berechnet (Genauigkeit etwa 1 bis 2 Minuten), in Ortszeit (Zürich, mit Sommerzeit). Standort mit `SUN_LAT` und `SUN_LON` (Voreinstellung Frauenfeld), Seite ausblenden mit `#define PAGE_SUN 0` oder im Web-Menü. Vor der Zeitsynchronisation steht «Warte auf Uhrzeit».

## Einstellungen im Flash

Alle Einstellungen laufen jetzt über eine Laufzeit-Konfiguration (`settings.h`). Die Werte in `secrets.h` sind die Vorgabe. Was später im Web-Menü gespeichert wird, liegt im Flash (Bereich «cfg») und hat Vorrang. Das Web-Menü selbst folgt in einem weiteren Schritt, bis dahin ändert sich im Verhalten nichts.

Neu: Geräte-Nummer `UNIT_NUMBER` (1 bis 999, Standard 1). Der Gerätename im Netz ist `bandampel-001`, damit mehrere Geräte parallel laufen können. Ausserdem `MENU_PASSWORD` (leer = kein Passwort) und `TZ_DEFAULT`.

## Web-Menü

Das Gerät hat einen Web-Konfigurator. Er läuft im selben WLAN wie das Gerät, ohne Zusatzgeräte.

1. Im Browser `http://bandampel-001.local` öffnen (die Nummer ist `UNIT_NUMBER`). Geht das nicht, die IP-Adresse aus der Fusszeile des Geräts verwenden.
2. Einstellungen ändern und «Speichern und neu starten» drücken. Das Gerät startet danach neu.
3. «Werkseinstellung» löscht alle gespeicherten Werte. Danach gelten wieder die Vorgaben aus `secrets.h`. Zur Bestätigung ist das Menü-Passwort einzugeben, wenn keines gesetzt ist `000000`.

Passwort: Ist ein Menü-Passwort gesetzt, fragt der Browser danach (Benutzer `admin`). Leer heisst kein Passwort. Die Übertragung ist unverschlüsselt (HTTP), das Passwort schützt also nur vor zufälligem Zugriff im Heimnetz.

Notfall-WLAN: Findet das Gerät 60 Sekunden lang kein bekanntes WLAN, öffnet es das WLAN «Bandampel-Setup» (Fusszeile: «AP Bandampel-Setup»). Dort unter `http://192.168.4.1` das Menü öffnen und die WLAN-Daten korrigieren. Ist ein Menü-Passwort mit mindestens 8 Zeichen gesetzt, gilt es auch als WLAN-Passwort, sonst ist das Notfall-WLAN offen. Findet das Gerät wieder ein bekanntes Netz, schliesst sich das Notfall-WLAN von selbst. Im Notfall-Modus sucht das Gerät nur alle 5 Minuten nach dem bekannten Netz.

Live-Schwellen: Auf der Menüseite steht neben jedem Band die aktuelle Zahl der WSPR-Spots. Damit lassen sich die Schwellen «mittel» und «gut» nach Foto oder Gefühl einstellen.

## Seite Space Wx (Details)

4 Karten mit farbigem Rahmen: X-Ray (Sonneneruptionen), Sonnenwind, Magnetfeld Bz und Signal-Rauschen. Grün ist ruhig, Gelb erhöht, Rot gestört. Die Einstufung ist eine Faustregel (Vorschlag), keine Prognose: X-Ray A oder B grün, C gelb, M oder X rot. Sonnenwind unter 400 km/s grün, unter 600 gelb, sonst rot. Bz ab minus 3 grün, ab minus 8 gelb, darunter rot. Rauschen S0 bis S1 grün, S2 bis S3 gelb, ab S4 rot.

## WLAN-Wiederverbindung

Verliert das Gerät das WLAN, versucht es automatisch erneut. Zwischen 2 Versuchen wartet es `WIFI_RETRY_S` Sekunden (Standard 30, im Web-Menü einstellbar von 5 bis 600). Jeder Versuch dauert bis zu 20 Sekunden. Im Notfall-WLAN sucht das Gerät nur alle 5 Minuten nach dem bekannten Netz.

## Anzeige-Treiber (getestet am CYD mit 2 USB-Anschlüssen)

Standard bleibt der ILI9341-Treiber ohne Änderungen. Getestet: `PANEL_ST7789 1` ergibt ein weisses Display, `PANEL_INVERT 1` kehrt alle Farben um, `PANEL_RGB_ORDER 1` vertauscht Rot und Blau. Die Farben sind etwas ungenau (leichter Blaustich), das ist nach Test so belassen.

## Seite Info und Fusszeile

Die Seite «Info» (zuletzt) zeigt WLAN-Name, IP-Adresse, Signalstärke, den Namen im Netz (`bandampel-001.local`), das Alter der Daten und die Laufzeit. Ausblenden mit `#define PAGE_INFO 0` oder im Web-Menü.

Fusszeile: links steht das Alter der Daten («Daten vor 2 h 5 min», aus dem Zeitstempel von HamQSL, nicht die aktuelle Uhrzeit). Rechts steht das WLAN-Symbol: grün mit 1 bis 3 Bögen nach Signalstärke, rot ohne Verbindung. Die Uhrzeit steht nur noch in der Kopfzeile (Ortszeit und UTC).

## Web-Menü mit Reitern

Das Menü hat 7 Reiter, nach Wichtigkeit geordnet: Status (nur Anzeige), Anzeige (Seiten, Seitenwechsel, SSB/CW), Helligkeit (Modus, Prozent, Lichtsensor mit Kalibrierknöpfen), WLAN (Liste, Netze suchen, Pause), Station und Daten (Rufzeichen, Zeitzone, Standort, Live-Schwellen), System (Gerätenummer, Menü-Passwort, Werkseinstellung), Über (Version, Urheber, Lizenzen). Das Passwort steht bewusst fast zuletzt. Der Knopf «Speichern und neu starten» ist unten fest eingeblendet und speichert alle Reiter auf einmal. Das Layout passt sich Handy hoch und quer sowie grossen Bildschirmen an.

«Netze suchen» im Reiter WLAN listet die gefundenen Netze zur Auswahl in den Namensfeldern, so werden Tippfehler bei Gross und Kleinschreibung vermieden. Das Suchen kann die Verbindung kurz stören.

## Seite Über

Die letzte Seite zeigt Version, Urheber (`Marcel Sauder aka FerienBSD`), Rufzeichen, die 3 Lizenzen (Firmware GPL-3.0-only, Hardware CERN-OHL-P-2.0, Doku CC-BY-4.0), die Datenquellen und einen QR-Code zum GitHub-Projekt. Im Web-Menü gibt es dazu den Reiter «Über» mit denselben Angaben und einem Link. Die Texte stehen fest im Code (`FW_VERSION`, `FW_URL`, `bandampel.ino` und `webcfg.h`) und sind im Menü nicht änderbar. Die Seite auf dem Display lässt sich wie die anderen mit `PAGE_ABOUT` oder im Menü ausblenden, der Reiter im Web-Menü bleibt immer. Kontakt: Rufzeichen und GitHub, keine Personendaten im Repository.

## Notausgang: BOOT-Taste 10 Sekunden

Ist das Web-Menü nicht erreichbar oder sind falsche Werte gespeichert (zum Beispiel ein Tippfehler im WLAN-Namen), hilft die BOOT-Taste: Im Betrieb 10 Sekunden gedrückt halten. Ab 5 Sekunden erscheint ein Countdown, Loslassen bricht ab. Bei 0 löscht das Gerät alle im Menü gespeicherten Werte und startet neu. Danach gelten wieder die Werte aus `secrets.h` (nicht leer). Steht dort kein WLAN, öffnet das Gerät nach 60 Sekunden das Notfall-WLAN «Bandampel-Setup». Nur die BOOT-Taste löst das aus, Berührung des Displays nicht. Die Taste darf beim Einschalten nicht gedrückt sein, sonst startet der ESP32 in den Flash-Modus.

## Fertige .bin für den Release

Für Nachbauer ohne Entwicklungsumgebung (siehe `Nachbauen.md`, Kapitel 4c) liegt zu jedem Release eine Datei `bandampel.ino.merged.bin` (für das Standard-Board mit ILI9341, etwa 4 MB). Ungetestet, so wird sie gebaut:

1. Eine `secrets.h` aus `secrets.h.example` verwenden, ohne eigene WLAN-Daten und ohne Rufzeichen. Die Datei wird in die `.bin` einkompiliert. Eine private `secrets.h` darf nie in eine veröffentlichte `.bin` gelangen.
2. `arduino-cli compile --export-binaries` im Ordner `firmware/bandampel`. Die Datei `bandampel.ino.merged.bin` liegt dann unter `build/` (Ordner in der `.gitignore`).
3. Dem Release hinzufügen: `gh release upload v<Version> build/esp32.esp32.esp32/bandampel.ino.merged.bin --repo MaShaoDe/Bandampel`. Der Dateiname bleibt beim Herunterladen `bandampel.ino.merged.bin`, auch wenn man mit `#Etikett` eine andere Anzeige setzt.

Die Adressen der Teile (Bootloader 0x1000, Partitionen 0x8000, boot_app0 0xe000, Programm 0x10000) stehen im Upload-Protokoll von arduino-cli. Die zusammengefasste Datei wird ab Adresse 0x0 geschrieben.

## Variante DevKit (ESP32 DevKit mit Display-Modul)

Zusätzlich zum CYD gibt es eine Variante für einen ESP32 DevKit auf dem Breadboard mit einem Display-Modul (ILI9341 oder 4 Zoll mit ST7796, Touch XPT2046 am selben SPI). Der CYD bleibt die Standardvariante und verhält sich wie bisher. Die Variante schaltest du in `secrets.h` ein (siehe `secrets.h.example`).

Getestet (Marcel Sauder, 08.12.2026): DevKit mit 4-Zoll-Modul 480 x 320, Treiber ST7796, Anzeige 320 x 240 in der Mitte. Ungetestet: ILI9488, das 2,8-Zoll-Modul am DevKit, Touch auf der Variante. Die Seiten sind für 320 x 240 gezeichnet, ein 4-Zoll-Display zeigt deshalb ein Fenster mit schwarzem Rand. Ein Neuzeichnen für die ganze Fläche ist geplant.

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
| SDO, T_IRQ | offen |

Mit `UI_WIDE 1` in `secrets.h` nutzen alle Seiten die ganze Fläche von 480x320 (eigenes Layout in `ui_wide.h`, nur mit `PANEL_ST7796` oder `PANEL_ILI9488`). Ohne `UI_WIDE` bleibt das Bild 320x240 in der Mitte. Der CYD benutzt `ui_wide.h` nicht. Ohne Lichtsensor `BRIGHT_MODE 0` setzen. Die BOOT-Taste des DevKit (GPIO0) wirkt wie beim CYD. Ist das Bild verdreht, probiere `PANEL_ROT` 0 bis 3.
