# Status Bandampel

Höchstens 30 Zeilen. Immer überschreiben, nicht anhängen. Erledigtes streichen.

## Stand
- Bandampel Firmware 1.26.9 im Repo (am Gerät getestet: 1.26.1, 1.26.2 bis 1.26.9 nur Doku, nur Version geändert). Auf dem CYD (ESP32-2432S028, ILI9341, arduino-cli, FQBN in `sketch.yaml`) und am 4 Zoll bestätigt: 1.26.1 (Marcel, 12.12.2026). Der Port wechselt beim Umstecken (zuletzt CYD `/dev/cu.wchusbserial10`, 4 Zoll `/dev/cu.usbserial-0001`). Stand 12.12.2026.
- Freeze für den CYD aufgehoben (Marcel Sauder, 12.12.2026). CYD und 4 Zoll bekommen dieselben Funktionen, ILI9341 bleibt Standard. Doku neu geordnet (PR #73 bis #78): README, Stückliste, Aufbau, Flashen, Einrichten, Handbuch, Entwickler, STATUS unter docs/projekt/. Alter Werdegang bleibt im CHANGELOG.
- Variante DevKit (ESP32 DevKit auf Breadboard, 4 Zoll ST7796 480x320) ist seit 1.21.0 im Repo mit `UI_WIDE 1` (alle Seiten 480x320, Marcel 09.12.2026 bestätigt, läuft ohne Fehler, 1.26.1 am 4 Zoll getestet 12.12.2026). Ungetestet: ILI9488, 2,8 Zoll am DevKit, Touch.
- 1.22.0 bis 1.23.0 (PR #63, #65, #66): Seite Bandplan (SSB-Bereiche nach IARU Region 1, standardmässig aus), im Web-Menü Bandauswahl (160 m bis 10 m, 11 m CB), Seitenreihenfolge, Reiter «Station und Daten» (vorher «Funk») und Schalter «Bild um 180° drehen». Dazu 1.24.0 bis 1.26.1 (PR #68 bis #71): Space Wx mit eigenen Symbolen und direkt nach Solar, Seite Baken (NCDXF, aus UTC berechnet, standardmässig aus), Seitenname gross in der Kopfzeile und Rufzeichen klein in der Fusszeile, About ohne Rufzeichen. Alles am CYD und am 4 Zoll getestet (Marcel, 12.12.2026). Offen: Ob die Baken-Rufzeichen mit echten Baken übereinstimmen, Betriebsstatus der 4 Baken «aus» (4U1UN, VR2B, 5Z4B, YV5B) ungeprüft.
- Offen zum Bandplan: CB-Werte (26.965 bis 27.405 MHz, 40 Kanäle) laut Marcel von USKA/BAKOM, ungeprüft. BAKOM-Vorgaben fürs Senden separat prüfen. Grafik des IARU-PDF nicht angesehen.
- Ungetestet: fertige .bin im Release (Flashen.md 4c, Entwickler.md), voller Reset mit BOOT-Taste 10 s, Bestätigung der Werkseinstellung im Menü, Pause zwischen WLAN-Versuchen. Offen: Das Menü wird nur zwischen Datenabrufen bedient (bis 20 s). Einstufungen sind Faustregeln (Vorschlag), keine Prognose.
- Bilder: 8 Display-Seiten und 7 Web-Reiter (8 Bilder, Station und Daten hat 2, Dateiname 15_web_funk, Bild zeigt noch «Funk») liegen in docs/bilder/ (Display 1.18.9, Web 1.18.2, Kopf und Fuss seit 1.26.0 anders). Es fehlen 00_gesamt, 01_kopf_fuss, ein Foto vom 4 Zoll und 17_boot_countdown (Marcel macht sie).

## Akku und Strom (alles Vorschlag, noch nichts gebaut)
- Kette: Netzteil 5 V 1 A (6,3 mm Buchse, Polarität messen, Schutzdiode) zu TP4056 mit Schutz (USB-C Board) zu Akku XMY 103665 (3,7 V, 3000 mAh, 11,1 Wh) zu Aufwärtswandler MT3608 auf 5,0 V zu CYD, Anschluss P1 VIN und GND.
- P1 VIN misst bei USB Betrieb 4,8 V (hinter der Diode D1). USB und Akku nicht gleichzeitig anschliessen, solange das nicht geklärt ist.
- Ladestrom des TP4056 auf etwa 0,5 A senken (Rprog etwa 2,4 kOhm), damit das Netzteil Reserve hat. Der TP4056 hat keinen echten Power Path: Läuft der CYD beim Laden, bleibt der Akku auf 4,2 V (kein sauberes Ladeende). Alternative: IP5306 Modul (offen). Nicht geeignet: XL6009, XL6019, HW-070, PAM8403, CN3791, LX-LJJC.
- Ideen für Varianten und Neo: Weltkarte mit Grayline und WSPR-Spots, UTC-Uhr mit 2. Zeitzone, DX-Spots, VHF-Seite (6 m, nur Idee), OTA (mit «Huge APP» nicht möglich, dann 2 Programm-Slots, Passung ungeprüft). Seitennamen seit 1.19.0 international. Zusatzseiten Funkwetter (NOAA, direkt vom Gerät), Contest, SSB-Spots über einen Collector bei Novatrend (Vorschlag, nur im Projekt). Flash-Skript `tools/flashen.sh` mit Hardwareauswahl für Nachbauer (Vorschlag). INA219 (I2C 0x40) vorhanden: nur als Messhilfe, fest eingebaut erst bei Neo (offen). Ladestand über IO35 und Spannungsteiler: neue Funktion (offen).
- Als Nächstes: MT3608 wird bestellt (Marcel, 19.11.2026), CYD Strom am Labornetzteil messen (5,0 V an P1, Helligkeit 100 und 10 Prozent), Laufzeit rechnen, dann 3D Gehäuse mit 6,3 mm Buchse.

## Entscheide (Marcel Sauder)
- 18.11.2026: Repo heisst Bandampel. Doku Deutsch zuerst, kurze englische Zusammenfassung. Firmware GPL-3.0-only.
- 18.11.2026: Nur privat, zum Materialpreis, Bastlerprojekt (siehe README). Keine Personendaten im Repository.
- 18.11.2026: Die Software heisst «Bandampel Firmware» mit Versionsnummer. Hardware bekommt eigene Namen (zum Beispiel Bandampel Neo).

## Stolpersteine
- `arduino-cli upload` schreibt bei einem Fehler im Kompilieren die alte Version. Immer mit `&&` verbinden.
- Claude kann hier nicht kompilieren oder testen, nur Marcel am Gerät.
- Regeln für Claude (Git, Autor, Antwortstil) stehen im Projekt, nicht im Repo (öffentlich). Es gibt keine CLAUDE.md. Zu Beginn eines Chats im Projekt lesen.
- Marcel legt die Releases an (Skript bis v1.18.6, ab v1.18.7 von Hand mit `gh release create`, offen).
