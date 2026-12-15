<!-- SPDX-License-Identifier: CC-BY-4.0 -->
<!-- Copyright (c) 2026 Marcel Sauder aka FerienBSD -->
# Changelog

Alle Versionen von Bandampel (CYD-Ausführung), neueste zuerst. Die Zeiten sind UTC.

Zählung: Eine neue Funktion erhöht die mittlere Zahl (1.5.0 zu 1.6.0). Eine Fehlerbehebung, eine kleine Anpassung oder reine Doku erhöht die letzte Zahl (1.5.0 zu 1.5.1). Jeder gemergte Pull Request bekommt eine Version, ausser dem Projektgerüst (PR 1: CLAUDE.md und STATUS.md). Die Version steht in `bandampel.ino` (`FW_VERSION`) und wird auf der Seite «Über» und im Web-Menü angezeigt. Alle Versionen entstanden am 18.11.2026 und sind nachträglich in der Reihenfolge der Merges nummeriert. Tag und Release `v1.x.y` liegen auf dem jeweiligen Merge-Commit. Marcel Sauder legt sie mit `docs/projekt/releases_anlegen.sh` an (Claude darf in der Sitzung keine Releases anlegen).

| Version | Gemergt | PR | Inhalt |
|---|---|---|---|
| 1.26.10 | offen | offen | Neu: firmware/tools/smoothfont_test (Testsketch, Schriftvergleich Font4, DejaVu eingebaut und VLW-Smooth-Font auf dem CYD, ungetestet). Firmware unverändert |
| 1.26.9 | 2026-12-12 | #79 | STATUS: Doku-Umbau (PR #73 bis #78) nachgeführt, offene Punkte aktualisiert. Nur Doku |
| 1.26.8 | 2026-12-12 | #78 | Neu: docs/Entwickler.md (Technik, aktualisiert: Web-Schalter statt ROTATION, Abrufintervalle, Variante 4 Zoll mit UI_WIDE). docs/Firmware_V1.md verweist nur noch dorthin. Nur Doku |
| 1.26.7 | 2026-12-12 | #77 | README neu geschrieben: beide Varianten (CYD und 4 Zoll), Selbstbau in 3 Schritten mit Verweisen, Dokumentationsübersicht, englische Zusammenfassung angepasst. Nur Doku |
| 1.26.6 | 2026-12-12 | #76 | Neu: docs/Einrichten.md (erster Start, Web-Menü, Helligkeit, Notausgang aus dem Handbuch). Handbuch gekürzt (8 statt 12 Kapitel, ohne Selbstbau) und auf Firmware 1.26 gesetzt. Nur Doku |
| 1.26.5 | 2026-12-12 | #75 | Neu: docs/Flashen.md für CYD und 4 Zoll mit Fehlertabelle, docs/Nachbauen.md verweist nur noch auf Stückliste, Aufbau und Flashen. Nur Doku, nicht am Gerät nachvollzogen |
| 1.26.4 | 2026-12-12 | #74 | Neu: docs/Stueckliste.md (CYD und 4 Zoll, nur Suchbegriffe) und docs/Aufbau.md (Verkabelung 4 Zoll). Nur Doku, Teile und Suchbegriffe nicht geprüft |
| 1.26.3 | 2026-12-12 | #73 | Aufräumen: STATUS.md und releases_anlegen.sh liegen jetzt in docs/projekt/. Nur Doku, nicht kompiliert und nicht am Gerät getestet |
| 1.26.2 | 2026-12-12 | #72 | STATUS: 1.26.1 am CYD und am 4 Zoll getestet, offene Punkte nachgeführt |
| 1.26.1 | 2026-12-12 | #71 | About-Seite ohne gelbes Rufzeichen, nur «Marcel Sauder aka FerienBSD». Nicht kompiliert und nicht am Gerät getestet |
| 1.26.0 | 2026-12-12 | #70 | Kopf- und Fusszeile: Seitenname gross links in der Kopfzeile, Rufzeichen klein in der Fusszeile. Nicht kompiliert und nicht am Gerät getestet |
| 1.25.0 | 2026-12-12 | #69 | Neue optionale Seite Baken (NCDXF, aus UTC berechnet, standardmässig aus), Positionen 1 bis 10. Nicht kompiliert und nicht am Gerät getestet |
| 1.24.0 | 2026-12-12 | #68 | Space Wx mit eigenen Symbolen (Blitz, Pfeile, Feldlinien, Zickzack), neue Standardreihenfolge: Space Wx direkt nach Solar. Gespeicherte Reihenfolge bleibt. Nicht kompiliert und nicht am Gerät getestet |
| 1.23.1 | 2026-12-12 | #67 | STATUS: 1.23.0 am CYD und am 4 Zoll getestet, offene Punkte und Vorschläge nachgeführt |
| 1.23.0 | 2026-12-12 | #66 | Web-Menü: Reiter «Funk» heisst «Station und Daten», neuer Schalter «Bild um 180° drehen». Nicht kompiliert und nicht am Gerät getestet |
| 1.22.3 | 2026-12-12 | #64 | STATUS: Freeze für den CYD aufgehoben, Stand 1.22.2 (am CYD getestet, 4 Zoll ungetestet) |
| 1.22.2 | 2026-12-12 | #65 | Fehlerbehebung: Typ `ColGeo` nach `settings.h` verschoben (Build-Fehler «ColGeo does not name a type» in 1.22.0). Gebaut und am CYD getestet (Marcel, 12.12.2026): Seite Bandplan, Bandauswahl und Reihenfolge laufen. 4 Zoll ungetestet |
| 1.22.0 | 2026-12-12 | #63 | Neue optionale Seite Bandplan (SSB-Bereiche nach IARU Region 1), Web-Menü: Bandauswahl und Seitenreihenfolge. Gilt für CYD und 4 Zoll. Nicht kompiliert und nicht am Gerät getestet |
| 1.21.0 | 2026-12-09 | #62 | Grosses Display: Schalter `UI_WIDE 1`, alle 8 Seiten im Layout 480x320 (`ui_wide.h`). CYD unverändert |
| 1.20.1 | 2026-12-09 | #61 | Urheberzeile umgestellt auf «Marcel Sauder aka FerienBSD» (Code, Anzeige, Web-Menü, Doku) |
| 1.20.0 | 2026-12-08 | #60 | Variante DevKit: ESP32 DevKit mit Display-Modul (ST7796 4 Zoll, ILI9488, Drehung, Zentrierung). CYD unverändert |
| 1.19.4 | 2026-12-08 | [#59](https://github.com/MaShaoDe/Bandampel/pull/59) | STATUS: Regel für Hardware-Varianten (CYD bleibt eingefroren), Variante DevKit mit 4 Zoll vorgemerkt |
| 1.19.3 | 2026-11-22 | [#58](https://github.com/MaShaoDe/Bandampel/pull/58) | Nachbauen 4c: echter Dateiname der .bin, Hinweis auf ILI9341 und ST7789 |
| 1.19.2 | 2026-11-22 | [#57](https://github.com/MaShaoDe/Bandampel/pull/57) | Fertige .bin als Weg für Nachbauer: Anleitung (Nachbauen 4c) und Bauanleitung für den Release (ungetestet) |
| 1.19.1 | 2026-11-22 | [#56](https://github.com/MaShaoDe/Bandampel/pull/56) | Handbuch für Funkamateure und angehende: neue Seitennamen, Nutzen pro Seite, Erklärung Propagation, erweitertes Glossar |
| 1.19.0 | 2026-11-22 | [#55](https://github.com/MaShaoDe/Bandampel/pull/55) | Seitennamen mit internationalen Funkerbegriffen: Solar, Greyline, Bands, Mode, WSPR, Space Wx, Info, About |
| 1.18.23 | 2026-11-22 | [#54](https://github.com/MaShaoDe/Bandampel/pull/54) | STATUS: OTA für Bandampel Neo (Phase 4) vorgemerkt |
| 1.18.22 | 2026-11-20 | [#53](https://github.com/MaShaoDe/Bandampel/pull/53) | STATUS: Stand 20.11., Regeln liegen im Projekt statt im Repo (ersetzt PR 50) |
| 1.18.21 | 2026-11-19 | [#52](https://github.com/MaShaoDe/Bandampel/pull/52) | Neue Kamerafotos der Seiten Ampel, Bänder, Modus, Live, Details, Info und Lizenz (Firmware 1.18.9) |
| 1.18.20 | 2026-11-19 | [#51](https://github.com/MaShaoDe/Bandampel/pull/51) | Bild 03_sonne_tag: Seite Sonne tagsüber (schliesst toten Link im Handbuch) |
| 1.18.19 | 2026-11-19 | [#49](https://github.com/MaShaoDe/Bandampel/pull/49) | Doku: 7 Web-Reiter in README, Handbuch-Technik und STATUS angeglichen |
| 1.18.18 | 2026-11-19 | [#48](https://github.com/MaShaoDe/Bandampel/pull/48) | Bild 10_web_handy: Web-Menü auf dem Handy |
| 1.18.17 | 2026-11-19 | [#47](https://github.com/MaShaoDe/Bandampel/pull/47) | Tabelle der 8 Seiten im README und im Handbuch |
| 1.18.16 | 2026-11-19 | [#46](https://github.com/MaShaoDe/Bandampel/pull/46) | Handbuch Kapitel 9: Arduino IDE und arduino-cli, Verweis auf Nachbauen.md |
| 1.18.15 | 2026-11-18 | [#45](https://github.com/MaShaoDe/Bandampel/pull/45) | Teaser-Bild im README ersetzt (Fehler im ersten Bild) |
| 1.18.14 | 2026-11-18 | [#44](https://github.com/MaShaoDe/Bandampel/pull/44) | Teaser- und Header-Bild im README |
| 1.18.13 | 2026-11-18 | [#43](https://github.com/MaShaoDe/Bandampel/pull/43) | README auf aktuellen Stand: Status, Funktionen, Bilder |
| 1.18.12 | 2026-11-18 | [#42](https://github.com/MaShaoDe/Bandampel/pull/42) | Schärfere Fotos der Seiten Ampel, Info und Lizenz |
| 1.18.11 | 2026-11-18 | [#41](https://github.com/MaShaoDe/Bandampel/pull/41) | Neue Fotos der Seiten Bänder, Modus, Live und Details (Firmware 1.18.8) |
| 1.18.10 | 2026-11-18 | [#40](https://github.com/MaShaoDe/Bandampel/pull/40) | Neue Fotos der Seiten Ampel, Sonne, Details, Info und Lizenz (Firmware 1.18.8, schärfer) |
| 1.18.9 | 2026-11-18 | [#39](https://github.com/MaShaoDe/Bandampel/pull/39) | STATUS: Akku und Strom (Vorschlag), Bilder, Port |
| 1.18.8 | 2026-11-18 | [#38](https://github.com/MaShaoDe/Bandampel/pull/38) | Bilder der 8 Display-Seiten und 7 Web-Reiter im Handbuch (docs/bilder/) |
| 1.18.7 | 2026-11-18 | [#37](https://github.com/MaShaoDe/Bandampel/pull/37) | Nachbauanleitung (docs/Nachbauen.md), Release v1.18.6 im Skript |
| 1.18.6 | 2026-11-18 | [#36](https://github.com/MaShaoDe/Bandampel/pull/36) | Release-Skript bis v1.18.5, STATUS: Firmware eingefroren |
| 1.18.5 | 2026-11-18 | [#35](https://github.com/MaShaoDe/Bandampel/pull/35) | Seite Info zeigt die Firmware-Version, 7 Zeilen etwas kleiner |
| 1.18.4 | 2026-11-18 | [#34](https://github.com/MaShaoDe/Bandampel/pull/34) | STATUS: Name «Bandampel Firmware» |
| 1.18.3 | 2026-11-18 | [#33](https://github.com/MaShaoDe/Bandampel/pull/33) | STATUS aufgeräumt, Release-Skript bis v1.18.2 |
| 1.18.2 | 2026-11-18 | [#32](https://github.com/MaShaoDe/Bandampel/pull/32) | Seitenname in der Kopfzeile auch bei Baender und Details (mehr Platz) |
| 1.18.1 | 2026-11-18 | [#31](https://github.com/MaShaoDe/Bandampel/pull/31) | Web-Menü: Rückfrage vor «Speichern und neu starten» |
| 1.18.0 | 2026-11-18 | [#30](https://github.com/MaShaoDe/Bandampel/pull/30) | Seitenname in der Kopfzeile, klarere Namen der Seiten im Web-Menü |
| 1.17.3 | 2026-11-18 | [#29](https://github.com/MaShaoDe/Bandampel/pull/29) | Changelog, Versionsnummer im Programm, Regel zur Versionszählung |
| 1.17.2 | 2026-11-18 18:55 | [#28](https://github.com/MaShaoDe/Bandampel/pull/28) | Benutzerhandbuch |
| 1.17.1 | 2026-11-18 18:51 | [#27](https://github.com/MaShaoDe/Bandampel/pull/27) | STATUS: BOOT-Taste getestet |
| 1.17.0 | 2026-11-18 18:45 | [#22](https://github.com/MaShaoDe/Bandampel/pull/22) | BOOT-Taste 10 Sekunden: Werkseinstellung |
| 1.16.0 | 2026-11-18 18:43 | [#25](https://github.com/MaShaoDe/Bandampel/pull/25) | Seite Über mit Urheber, Lizenzen und QR-Code |
| 1.15.2 | 2026-11-18 18:39 | [#26](https://github.com/MaShaoDe/Bandampel/pull/26) | README: Platinen und Bausätze |
| 1.15.1 | 2026-11-18 18:09 | [#24](https://github.com/MaShaoDe/Bandampel/pull/24) | sketch.yaml mit Flash-Aufteilung Huge APP |
| 1.15.0 | 2026-11-18 18:06 | [#23](https://github.com/MaShaoDe/Bandampel/pull/23) | Web-Menü mit Reitern, Handy-Layout, WLAN-Scan |
| 1.14.0 | 2026-11-18 17:56 | [#21](https://github.com/MaShaoDe/Bandampel/pull/21) | Seite Info, WLAN-Symbol in der Fusszeile, Datenalter |
| 1.13.1 | 2026-11-18 17:19 | [#20](https://github.com/MaShaoDe/Bandampel/pull/20) | WLAN-Pause einstellbar |
| 1.13.0 | 2026-11-18 16:10 | [#19](https://github.com/MaShaoDe/Bandampel/pull/19) | Helligkeit in Prozent, stufenlos nach Lichtsensor; Details als Farbkarten |
| 1.12.0 | 2026-11-18 16:08 | [#18](https://github.com/MaShaoDe/Bandampel/pull/18) | Werkseinstellung mit Bestätigung |
| 1.11.1 | 2026-11-18 16:03 | [#17](https://github.com/MaShaoDe/Bandampel/pull/17) | Web-Menü: neutrale Seite nach Speichern |
| 1.11.0 | 2026-11-18 15:57 | [#16](https://github.com/MaShaoDe/Bandampel/pull/16) | Seite Sonne mit Bogen, Countdown und Grayline |
| 1.10.0 | 2026-11-18 15:44 | [#15](https://github.com/MaShaoDe/Bandampel/pull/15) | Web-Menü, mDNS (bandampel-001.local), Notfall-WLAN |
| 1.9.0 | 2026-11-18 15:39 | [#14](https://github.com/MaShaoDe/Bandampel/pull/14) | Einstellungen im Flash, Gerätenummer 001 bis 999 |
| 1.8.0 | 2026-11-18 15:33 | [#13](https://github.com/MaShaoDe/Bandampel/pull/13) | Sonnenaufgang und Sonnenuntergang |
| 1.7.1 | 2026-11-18 14:41 | [#12](https://github.com/MaShaoDe/Bandampel/pull/12) | Option für Anzeigechip und Farbreihenfolge |
| 1.7.0 | 2026-11-18 14:26 | [#11](https://github.com/MaShaoDe/Bandampel/pull/11) | Live-Seite (WSPR, inkl. 160 m), Seiten und Betriebsarten schaltbar |
| 1.6.0 | 2026-11-18 14:14 | [#10](https://github.com/MaShaoDe/Bandampel/pull/10) | SSB oben, einstellbar |
| 1.5.0 | 2026-11-18 14:07 | [#9](https://github.com/MaShaoDe/Bandampel/pull/9) | Seitenwechsel: Auto und Halten |
| 1.4.0 | 2026-11-18 13:51 | [#8](https://github.com/MaShaoDe/Bandampel/pull/8) | Seite Betriebsart (SSB, CW) |
| 1.3.0 | 2026-11-18 13:46 | [#7](https://github.com/MaShaoDe/Bandampel/pull/7) | Zürcher Zeit mit UTC daneben |
| 1.2.0 | 2026-11-18 13:44 | [#5](https://github.com/MaShaoDe/Bandampel/pull/5) | Optik: filigrane Karten, 9 Bänder inkl. 160 m, Rufzeichen |
| 1.1.0 | 2026-11-18 13:43 | [#6](https://github.com/MaShaoDe/Bandampel/pull/6) | Nachtmodus per Lichtsensor |
| 1.0.2 | 2026-11-18 13:37 | [#4](https://github.com/MaShaoDe/Bandampel/pull/4) | WLAN-Diagnose und längeres Zeitlimit |
| 1.0.1 | 2026-11-18 13:09 | [#3](https://github.com/MaShaoDe/Bandampel/pull/3) | Fix: Tasterpin umbenannt (Konflikt mit dem ESP32-Kern) |
| 1.0.0 | 2026-11-18 13:00 | [#2](https://github.com/MaShaoDe/Bandampel/pull/2) | Firmware V1: WLAN, HamQSL-Daten, Übersicht, Bänder, Details |
