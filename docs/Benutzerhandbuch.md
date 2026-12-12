<!-- SPDX-License-Identifier: CC-BY-4.0 -->
<!-- Copyright (c) 2026 Marcel Sauder aka FerienBSD -->

# Bandampel: Das Benutzerhandbuch

*Gilt für die Firmware 1.26. Die Ampel für den Äther: Was läuft gerade auf Kurzwelle, und wofür?*

Dieses Handbuch ist für alle gedacht: für Funkamateure mit 40 Jahren Erfahrung genauso wie für angehende Funkamateure (zum Beispiel in der Prüfungsvorbereitung) und für die Person, die sich fragt, warum sich ihre Familie dauernd über «S-Meter» und «K-Index» unterhält. Die Seiten heissen auf dem Gerät mit den üblichen englischen Funkerbegriffen (Solar, Bands, Mode ...). Was sie bedeuten, steht bei jeder Seite und im Glossar am Ende. Es ist nach dem Prinzip gebaut: erst was die Bandampel kann, dann wie man sie bedient, dann wie man sie einstellt. Bei Problemen hilft das Kapitel «Wenn etwas klemmt» weiter hinten.

Die Bilder sind Fotos vom echten Gerät. Sie liegen in `docs/bilder/`. Die Kamera gibt Gelb auf dem Display teils weiss und Rot violett wieder. Massgebend sind die Farben der Legende im Text.

---

## 1. Was ist die Bandampel?

Ein kleiner Kasten mit Bildschirm, der dir auf einen Blick sagt, ob sich das Einschalten des Funkgeräts heute lohnt. Grün heisst: Los! Gelb heisst: Mit Geduld und guter Antenne. Rot heisst: Kaffee trinken und die Antenne in Ruhe lassen.

Das Gerät holt sich die Daten selbst aus dem Internet (über dein WLAN oder den Hotspot deines Handys), rechnet ein bisschen und malt dir daraus Farben. Du musst nichts wissen, nichts rechnen und keine Tabellen lesen. Wer es doch wissen will, findet unten für jede Zahl eine Erklärung.

**Warum Sonnenwerte?** Kurzwellensignale (HF, etwa 3 bis 30 MHz) werden von der Ionosphäre zur Erde zurückgeworfen, einer Schicht in grosser Höhe. Die Sonne bestimmt, wie stark diese Schicht ionisiert ist. Viel Sonnenaktivität (hoher SFI, viele Sunspots) öffnet tagsüber die oberen Bänder (15, 12, 10 m). Nachts sind die tiefen Bänder (80 m, 160 m) besser. Gestörte Tage (hoher K-Index, starke Flares) dämpfen die Ausbreitung. Fachwort dafür: **Propagation**. Genau diese Werte zeigt die Bandampel als Farben.

![Die Bandampel auf dem Tisch](bilder/00_gesamt.jpg)

**Selbst bauen?** [Stückliste](Stueckliste.md), [Aufbau](Aufbau.md) und [Flashen](Flashen.md). **Gerät läuft schon?** [Einrichten](Einrichten.md).

---

## 2. Was kann sie?

- **8 Seiten**, die automatisch durchlaufen oder per Fingertipp wechseln, dazu die optionale Seite **Bandplan** (SSB-Bereiche je Band). Seiten, Reihenfolge und Bänder lassen sich im Web-Menü einstellen.
- **Prognose für 8 Bänder** (80 m bis 10 m), getrennt für Tag und Nacht, als Farbbalken.
- **Prognose für SSB und CW** (Sprechfunk und Morsen samt Digital wie FT8), jeweils Tag und Nacht.
- **WSPR-Seite (Live-Aktivität)**: Was gerade wirklich auf den Bändern los ist, gemessen aus WSPR-Meldungen, auch für 160 m.
- **Greyline-Seite (Sonne)**: Sonnenaufgang, Sonnenuntergang, Tageslänge und ein Hinweis auf die **Grayline**.
- **Space Wx (Weltraumwetter)**: Flares, Sonnenwind, Magnetfeld, Rauschen.
- **Uhr** mit Ortszeit und UTC, dein **Rufzeichen** in der Fusszeile.
- **Automatische Helligkeit** nach Umgebungslicht, damit es nachts nicht blendet und kaum Strom braucht.
- **Web-Menü** im Browser: alles einstellen, ohne Kabel und ohne Programmieren.
- **Notfall-WLAN**, falls das Gerät sein Netz verliert und du es neu einrichten musst.
- **Mehrere Netze** (zum Beispiel Zuhause und Handy-Hotspot), das Gerät wählt selbst.
- **Mehrere Geräte** gleichzeitig im Haus: Jede Bandampel bekommt eine eigene Nummer.

### Die 8 Seiten im Überblick

Das sieht man auf den Seiten und was es bedeutet. Die Einzelheiten stehen im nächsten Kapitel. Dort steht der Name auf dem Gerät zuerst, dahinter die deutsche Bezeichnung, zum Beispiel «Solar (Übersicht)» oder «Mode (Betriebsart)».

| Nr | Seite (Name in der Kopfzeile) | Was man sieht | Kurz erklärt |
|---|---|---|---|
| 1 | Solar | SFI, K-Index, A-Index und Sunspots als 4 Kacheln mit Farbrahmen | Die wichtigsten Sonnenwerte auf einen Blick. Hoher SFI und niedrige K und A sind gut. Der Rahmen zeigt die Bewertung. |
| 2 | Space Wx | 4 Karten: X-Ray (Flares), Sonnenwind, Magnetfeld Bz, Rauschen | Was sonst auf die Ausbreitung drückt, mit Wertung wie «ruhig» oder «erhöht» und Farbrahmen. |
| 3 | Greyline | Sonnenbogen mit Aufgang, Untergang, Tageslänge und Countdown | Zeigt, wo die Sonne steht (nachts der Mond). In der Grayline, der Dämmerungszone, laufen tiefe Bänder oft besonders gut. |
| 4 | Bands | 8 Bänder von 80m bis 10m als Farbbalken für Tag und Nacht, dazu SFI, K und A | Prognose pro Band. Die Zeile, die gerade gilt (Tag oder Nacht), leuchtet. 160m fehlt, die Quelle kennt es nicht. |
| 5 | Mode | Dieselben 8 Bänder, getrennt für SSB und CW (mit Digital wie FT8), je Tag und Nacht | CW und Digital kommen mit schwachen Signalen aus und werden eine Stufe besser bewertet. Faustregel, keine Prognose. |
| 6 | WSPR | 9 Balken von 160m bis 10m mit der Zahl der WSPR-Meldungen der letzten 30 Minuten | Hier wird gemessen, nicht prognostiziert: Wie viel ist gerade wirklich auf dem Band los? Region standardmässig Mitteleuropa. |
| 7 | Info | Firmware-Version, WLAN-Name, IP-Adresse, Signalstärke, Gerätename, Alter der Daten, Laufzeit | Die technische Seite. Hier steht die Adresse für das Web-Menü. |
| 8 | About | Version, Urheber, Lizenzen, Datenquellen und ein QR-Code | Mit dem Handy scannen führt zum Projekt auf GitHub. |

Auf jeder Seite stehen oben das Rufzeichen, der Seitenname und die Uhrzeit (Ortszeit und UTC). Unten stehen das Alter der Daten, AUTO oder HALT (Seitenwechsel), das WLAN-Symbol und die Seitennummer. Farben: Grün gut, Gelb mittel, Rot schlecht, Grau keine Daten.

---

## 3. Die Seiten

Jede Seite hat oben eine **Kopfzeile** und unten eine **Fusszeile**. Dazwischen steht der Inhalt.

### Kopfzeile

Links gross der Name der Seite: Solar, Bands, Mode, WSPR, Space Wx, Greyline, Info oder About. Im Web-Menü heissen die Haken genauso. Rechts die Uhrzeit: gross die Ortszeit, klein dahinter die UTC-Zeit mit einem «Z» (Funker sprechen von «Zulu»).

### Fusszeile

- **Links:** Wie alt die Daten sind, zum Beispiel «Daten vor 2 h 5 min». Das ist kein Fehler: Die Quelle aktualisiert sich nur alle paar Stunden.
- **Mitte:** Dein Rufzeichen, klein in Gelb. Es erscheint nur, wenn eins eingetragen ist und der Platz neben dem Datenalter reicht.
- **AUTO oder HALT:** AUTO heisst, die Seiten wechseln von selbst. HALT heisst, die Bandampel bleibt auf der gewählten Seite stehen.
- **WLAN-Symbol:** 3 Bögen. Grün heisst verbunden, die Zahl der leuchtenden Bögen zeigt die Stärke. Rot heisst: keine Verbindung.
- **Rechts:** Seitenzahl, zum Beispiel «3/8».

![Kopfzeile und Fusszeile](bilder/01_kopf_fuss.jpg)

### Die Farben

| Farbe | Bedeutung | Merksatz |
|---|---|---|
| Grün | gut | Los! |
| Gelb | mittel | Mit Geduld |
| Rot | schlecht | Kaffeepause |
| Grau | keine Daten | Das Gerät denkt noch nach |

### Seite 1: Solar (Übersicht)

4 grosse Kacheln mit den wichtigsten Zahlen der Sonne:

- **SFI** (Solar Flux): Wie stark die Sonne im Funkbereich strahlt. Hoch ist gut, denn dann sind die oberen Bänder offen. Ab 120 grün, ab 90 gelb.
- **K-Index:** Wie unruhig das Erdmagnetfeld gerade ist. Niedrig ist gut. 0 bis 2 grün, 3 gelb, höher rot.
- **A-Index:** Das Tagesmittel der Unruhe. Niedrig ist gut. Unter 10 grün, unter 30 gelb.
- **Sunspots** (Sonnenflecken): Mehr Flecken heisst meistens bessere Ausbreitung. Ab 80 grün, ab 40 gelb.

Der Rahmen jeder Kachel hat die Farbe der Bewertung. Die Grenzwerte sind Faustregeln, keine Naturgesetze.

**Was bringt es dir?** Du siehst in 2 Sekunden, ob die Sonne heute für Kurzwelle mitspielt. Hoher SFI und niedrige K und A heissen: Die oberen Bänder (15 m bis 10 m) können offen sein, das Einschalten lohnt sich.

![Seite Solar](bilder/02_uebersicht.jpg)

### Seite 2: Space Wx (Weltraumwetter)

4 Karten mit Farbrahmen für alles, was sonst noch auf die Ausbreitung drückt:

- **X-Ray (Flares):** Sonneneruptionen. Klasse A oder B ist ruhig, C leicht erhöht, M oder X bedeutet Funkstörung auf der Tagseite.
- **Sonnenwind:** Wie schnell die Teilchen der Sonne bei uns ankommen. Unter 400 km/s ruhig, unter 600 erhöht, darüber schnell.
- **Magnetfeld Bz:** Zeigt es nach Süden (negativ), kann das Erdmagnetfeld ins Wanken kommen. Ab minus 3 nT unruhig, ab minus 8 gestört.
- **Rauschen:** Wie laut das Grundrauschen auf den Bändern ist (S-Stufen). S0 bis S1 leise, S2 bis S3 mittel, ab S4 laut.

**Was bringt es dir?** Du verstehst, warum ein Band trotz guter Prognose schweigt: Ein Flare oder ein Magnetsturm hat es gerade gestört. Dann sparst du dir die Fehlersuche an der Antenne und wartest ab.

![Seite Space Wx](bilder/07_details.jpg)

### Seite 3: Greyline (Sonne)

Ein Bogen zeigt den Weg der Sonne: links Aufgang, rechts Untergang. Ein gelber Punkt zeigt, wo die Sonne gerade steht. Nachts wandert stattdessen der Mond unter dem Horizont. Darunter stehen die Zeiten und die Tageslänge, und ein Countdown sagt, wie lange es noch bis zum nächsten Aufgang oder Untergang dauert.

**Grayline:** In der halben Stunde vor und nach Auf- und Untergang läuft die Dämmerungszone über die Erde. Dort sind die tiefen Bänder (160 m, 80 m, 40 m) oft besonders gut, weil die Signale dann weite Wege schaffen. Die Seite meldet «GRAYLINE AKTIV» in Gelb. Das ist eine bewährte Faustregel, keine Garantie.

**Was bringt es dir?** Du planst Funkzeiten. Wer um Sonnenauf- und -untergang auf den tiefen Bändern (160 m, 80 m, 40 m) funkt, hat oft die besten Chancen auf weite Verbindungen (DX).

![Seite Greyline am Tag](bilder/03_sonne_tag.jpg)
![Seite Greyline in der Nacht](bilder/03_sonne_nacht.jpg)

Die Zeiten rechnet das Gerät selbst aus (Genauigkeit etwa 1 bis 2 Minuten). Als Standort gilt Frauenfeld, du kannst ihn im Menü ändern.

### Seite 4: Bands (Bänder)

8 Spalten für die Bänder 80, 40, 30, 20, 17, 15, 12 und 10 Meter. Oben die Tag-Balken (Sonne), unten die Nacht-Balken (Mond). Die Zeile, die gerade gilt, leuchtet hell, die andere ist gedämpft. Darunter stehen die Zahlen SFI, K und A.

160 m fehlt hier mit Absicht: Die Prognosequelle kennt es nicht. 160 m findest du auf der WSPR-Seite.

**Was bringt es dir?** Du weisst, auf welchem Band du jetzt anfangen solltest, und ob es sich tagsüber oder nachts mehr lohnt. Statt alle Bänder durchzudrehen, gehst du gleich zum grünen Balken.

![Seite Bands](bilder/04_baender.jpg)

### Seite 5: Mode (Betriebsart)

Dieselben 8 Bänder, aber getrennt nach **SSB** (Sprechfunk) und **CW** (Morsen, dazu Digitalmodi wie FT8). Standardmässig steht SSB oben, du kannst die Reihenfolge ändern.

Warum zwei Blöcke? Morsen und FT8 kommen mit viel schwächeren Signalen aus als Sprechfunk. Deshalb bewertet die Bandampel CW und Digital eine Stufe besser. Ist das Erdmagnetfeld gestört (K ab 5), wird für beide eine Stufe abgezogen. Das ist eine Faustregel, keine Prognose.

**Was bringt es dir?** Ist die Ausbreitung nur mittelmässig, geht Sprechfunk (SSB) oft nicht mehr, Morsen (CW) oder FT8 aber schon. Die Seite zeigt dir, wann sich der Wechsel der Betriebsart lohnt.

![Seite Mode](bilder/05_betriebsart.jpg)

### Seite 6: WSPR (Live)

Hier wird nicht prognostiziert, sondern gemessen. Funkamateure auf der ganzen Welt melden mit WSPR (einem Spezialmodus für schwache Signale) jede gehörte Station. Die Bandampel zählt, wie viele Meldungen in den letzten 30 Minuten aus deiner Region kamen. Viele Meldungen heissen: Das Band lebt. Es gibt 9 Balken, 160 m inklusive.

Bei den Balken steht die Anzahl der Meldungen. Die Region ist standardmässig Mitteleuropa (Locator-Felder JN und JO). Die Farbschwellen sind noch geschätzt und werden nach Erfahrung angepasst.

**Was bringt es dir?** Ein Realitätscheck: Die Prognose sagt, was möglich wäre, WSPR zeigt, was gerade wirklich ankommt. Sind viele Meldungen da, ist das Band offen, auch wenn die Prognose zurückhaltend ist.

![Seite WSPR](bilder/06_live.jpg)

**Wichtig:** Die WSPR-Seite braucht nach dem Einschalten ein paar Minuten, bis die erste Abfrage da ist. Danach aktualisiert sie sich alle 15 Minuten.

### Seite 7: Info

Die technische Seite für Neugierige: ganz oben die Firmware-Version (die Nummer brauchst du, wenn du Hilfe suchst), dann WLAN-Name, IP-Adresse, Signalstärke, der Name des Geräts im Netz, das Alter der Daten und die Laufzeit seit dem Einschalten. Praktisch, wenn du das Web-Menü öffnen willst und die Adresse suchst.

**Was bringt es dir?** Hier suchst du die Adresse für das Web-Menü und siehst bei Problemen sofort, ob WLAN und Daten in Ordnung sind.

![Seite Info](bilder/08_info.jpg)

### Seite 8: About (Über)

Version, Urheber, Lizenzen, Datenquellen und ein **QR-Code**, der direkt zum Projekt auf GitHub führt. Einfach mit dem Handy scannen.

![Seite About](bilder/09_ueber.jpg)

### Zusatzseite: Bandplan (optional)

Standardmässig aus. Im Web-Menü (Reiter «Anzeige») einschalten, sie erscheint dann nach «Mode» (die Position lässt sich ändern). Die Seite zeigt je Band den SSB-Bereich nach dem IARU Region 1 Bandplan (gültig ab 16.10.2020) und das übliche Seitenband (unter 10 MHz LSB, darüber USB). Die Werte sind fest im Gerät, es gibt keinen Datenabruf. Welche Bänder erscheinen, bestimmt die Bandauswahl.

| Band | SSB-Bereich (MHz) | Seitenband |
|---|---|---|
| 160 m | 1.843 bis 2.000 | LSB |
| 80 m | 3.600 bis 3.800 | LSB |
| 40 m | 7.060 bis 7.200 | LSB |
| 20 m | 14.125 bis 14.350 | USB |
| 17 m | 18.120 bis 18.168 | USB |
| 15 m | 21.151 bis 21.450 | USB |
| 12 m | 24.940 bis 24.990 | USB |
| 10 m | 28.320 bis 29.000 | USB |
| 11 m CB (zuschaltbar) | 26.965 bis 27.405, 40 Kanäle (CEPT) | |

Hinweise: 30 m hat in Region 1 keine SSB-Telefonie und fehlt deshalb. Der Bandplan ist eine Empfehlung («proposed usage») und keine Rechtsgrundlage, für das Senden gelten die Vorschriften des BAKOM. Die CB-Werte stammen aus Angaben von USKA und BAKOM und sind nicht geprüft. Die Startwerte von 17 m, 15 m und 12 m liegen knapp über den Bakenkanälen (18.110, 21.150, 24.930 MHz), dort senden nur Baken.

### Zusatzseite: Baken (optional)

Standardmässig aus, im Web-Menü (Reiter «Anzeige») einschalten, sie erscheint dann nach dem Bandplan. Die Seite zeigt für die 5 Frequenzen des NCDXF/IARU-Bakenprojekts (14.100, 18.110, 21.150, 24.930 und 28.200 MHz), welche Bake gerade sendet. Alle 18 Baken senden reihum, jede 10 Sekunden lang, ein Durchlauf dauert 3 Minuten. Das Gerät rechnet das aus der UTC-Zeit aus, es gibt keinen Datenabruf. Ohne Uhrzeit (kein WLAN) steht «Warte auf Uhrzeit».

Wozu das gut ist: Du stellst am Empfänger eine der Frequenzen ein (CW oder USB) und hörst, welche Baken ankommen. Das Rufzeichen und der erste Strich kommen mit 100 W, die weiteren 3 Striche mit 10 W, 1 W und 0,1 W. Wer den letzten Strich noch hört, hat in diese Richtung ein sehr gutes Band. Die Seite sagt dir, welche Bake du gerade hören müsstest.

Grau dargestellte Baken sind laut ncdxf.org (Stand 11.12.2026) ausser Betrieb: 4U1UN, VR2B, 5Z4B und YV5B. Der Plan und diese Angabe stammen von der Seite ncdxf.org (gespeicherte Kopie, nicht geprüft) und können sich ändern.

---

## 4. Bedienen

Die Bandampel hat 2 Wege der Bedienung: das Display und die Tasten.

| Was du tust | Was passiert |
|---|---|
| Display kurz antippen | Nächste Seite |
| BOOT-Taste kurz drücken | Nächste Seite |
| Display oder BOOT-Taste ca. 1 Sekunde halten | Zwischen AUTO und HALT umschalten |
| BOOT-Taste 10 Sekunden halten | Werkseinstellung (siehe [Einrichten](Einrichten.md), Notausgang) |
| RESET-Taste (EN) drücken | Das Gerät startet neu, sonst nichts |

AUTO ist der Normalzustand: Die Seiten wechseln alle 10 Sekunden (einstellbar). Willst du in Ruhe eine Seite studieren, halte den Finger kurz länger auf das Display, und es steht «HALT» unten. Noch einmal lang halten, und es läuft wieder.

**BOOT oder RESET?** Auf der Rückseite sitzen 2 kleine Tasten. RESET startet das Gerät neu, dabei wird das Display kurz dunkel. BOOT wechselt Seiten und löst bei 10 Sekunden die Werkseinstellung aus. Die RESET-Taste ist harmlos, sie löscht nichts.

---

## 5. Einrichten

WLAN, Rufzeichen, Seiten, Helligkeit und der Notausgang (BOOT-Taste 10 Sekunden) stehen in [Einrichten](Einrichten.md). Das Wichtigste in Kürze:

- Das Gerät verbindet sich mit deinem 2,4-GHz-WLAN. Ohne bekanntes Netz öffnet es nach 60 Sekunden das WLAN «Bandampel-Setup» (`http://192.168.4.1`).
- Alles Weitere stellst du im Web-Menü ein: `http://bandampel-001.local` oder die IP-Adresse von der Seite «Info».
- Hilft nichts mehr: BOOT-Taste 10 Sekunden halten, dann gilt die Werkseinstellung.

---

## 6. Wenn etwas klemmt

**Das WLAN-Symbol ist rot.**
Das Gerät findet dein Netz nicht. Prüfe: Ist es ein 2,4-GHz-Netz? Stimmt der Name, auch Gross und Kleinschreibung? Beim iPhone-Hotspot «Kompatibilität maximieren» einschalten. Das Gerät versucht es automatisch immer wieder. Nach 60 Sekunden öffnet es «Bandampel-Setup» zur Korrektur.

**Alle Felder zeigen «--».**
Das Gerät hat noch keine Daten. Es braucht nach dem Start etwa eine Minute. Bleibt es dabei, ist das WLAN weg (rotes Symbol).

**Die Daten sind alt.**
Die Quelle HamQSL aktualisiert sich alle paar Stunden. «Daten vor 3 h» ist normal.

**Die WSPR-Seite ist leer.**
Sie holt sich ihre Daten alle 15 Minuten, nach dem Start dauert es etwas. Ist die Region falsch eingestellt, fehlen die Meldungen. Standard ist JN und JO.

**Die Uhrzeit stimmt nicht.**
Die Zeit kommt aus dem Internet und braucht WLAN. Zeitzone im Reiter «Station und Daten» prüfen.

**Ich komme nicht ins Menü.**
Läuft das Gerät im gleichen WLAN? Die IP von der Seite «Info» probieren. Das Handy darf nicht im Mobilfunk-Modus sein. Als Letztes: BOOT-Taste 10 Sekunden halten ([Einrichten](Einrichten.md), Notausgang).

**Die Farben sehen etwas komisch aus.**
Beim Board mit 2 USB-Anschlüssen wirkt das Display etwas bläulich. Wir haben mehrere Einstellungen getestet, keine hat den Stich behoben. Die Bandampel funktioniert trotzdem.

**Das Display ist nachts zu hell oder zu dunkel.**
Siehe [Einrichten](Einrichten.md), Helligkeit und Nachtmodus.

**Beim Selbstbau klemmt etwas (Port, Kompilieren, Display).**
Siehe die Fehlertabelle in [Flashen](Flashen.md).

---

## 7. Kleines Glossar

| Begriff | Bedeutung |
|---|---|
| **SFI** | Solar Flux Index: Strahlung der Sonne bei 10,7 cm, ein Mass für die Sonnenaktivität |
| **K-Index** | Unruhe des Erdmagnetfelds, Skala 0 bis 9 |
| **A-Index** | Tagesmittel der Unruhe, Skala 0 bis über 100 |
| **Sunspots** | Sonnenflecken, mehr Flecken gleich bessere Ausbreitung |
| **X-Ray** | Röntgenstrahlung der Sonne, Klassen A, B, C, M, X |
| **Bz** | Nord-Süd-Komponente des Magnetfelds im Sonnenwind |
| **WSPR** | Spezialmodus, der mit winzigen Sendeleistungen die ganze Welt erreicht |
| **Grayline** | Dämmerungszone an der Grenze zwischen Tag und Nacht |
| **SSB** | Einseitenband, die übliche Sprechfunk-Betriebsart |
| **CW** | Morsetelegrafie |
| **FT8** | Digitalmodus für sehr schwache Signale |
| **Propagation** | Ausbreitung der Funkwellen: Wie gut Signale über die Ionosphäre weite Strecken schaffen |
| **Band** | Frequenzbereich, benannt nach der Wellenlänge. Ungefähr: 160 m = 1,8 MHz, 80 m = 3,5 MHz, 40 m = 7 MHz, 30 m = 10 MHz, 20 m = 14 MHz, 17 m = 18 MHz, 15 m = 21 MHz, 12 m = 24 MHz, 10 m = 28 MHz |
| **Mode** | Betriebsart, zum Beispiel SSB, CW oder FT8 |
| **Space Wx** | Weltraumwetter (Wx ist die Funkerabkürzung für Wetter): Flares, Sonnenwind, Magnetfeld |
| **Solar** | Hier: die Sonnenwerte SFI, K, A und Sunspots |
| **Ionosphäre** | Hohe Luftschicht, die Kurzwelle zur Erde zurückwirft |
| **Locator** | Gitterfeld-Kennung für einen Standort, zum Beispiel JN47. Die ersten 2 Buchstaben sind das grosse Feld (Mitteleuropa: JN und JO) |
| **DX** | Weite Verbindungen, meist über Tausende Kilometer |
| **S-Stufen** | Skala für die Signalstärke (S-Meter). Hier für das Grundrauschen genutzt |
| **UTC / Zulu** | Weltzeit, unabhängig von Zeitzone und Sommerzeit |
| **ESP32** | Der kleine Computer im Gerät |
| **CYD** | «Cheap Yellow Display», das fertige Board mit 2,8-Zoll-Display, auf dem die Bandampel läuft. Daneben gibt es die Variante mit 4-Zoll-Display an einem ESP32 DevKit |

---

## 8. Lizenz, Quellen, Kontakt

- **Urheber:** Marcel Sauder aka FerienBSD, Rufzeichen HE9QCU.
- **Lizenzen:** Firmware GPL-3.0-only, Hardware CERN-OHL-P-2.0, Dokumentation CC-BY-4.0. Das heisst: Du darfst alles benutzen, verändern und weitergeben, solange der Urhebervermerk bleibt und der Quelltext offen bleibt. Es gibt keine Gewährleistung.
- **Datenquellen:** HamQSL (hamqsl.com, N0NBH) mit Daten von NOAA SWPC für die Sonnen- und Bandwerte. wspr.live für die Live-Aktivität. Vielen Dank an die Betreiber. Die Quellen sind für nicht-kommerzielle Nutzung gedacht und werden nur alle 15 bis 30 Minuten abgefragt.
- **Projekt und Kontakt:** [github.com/MaShaoDe/Bandampel](https://github.com/MaShaoDe/Bandampel). Fehler melden und Ideen einbringen über «Issues». Oder per Funk an HE9QCU.
- **Platinen und Bausätze:** Bastlerprojekt. Auf Anfrage zum Materialpreis, solange Vorrat, ohne Gewährleistung und ohne CE-Prüfung, Betrieb auf eigene Verantwortung. Gemeinsame Lötworkshops sind möglich.

*73 und gute DX!*
