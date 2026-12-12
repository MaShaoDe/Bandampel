<!-- SPDX-License-Identifier: CC-BY-4.0 -->
<!-- Copyright (c) 2026 Marcel Sauder aka FerienBSD -->
# Einrichten: Vom ersten Start bis zum fertigen Gerät

Die Firmware ist aufgespielt (siehe [Flashen](Flashen.md))? Dann geht es hier weiter: WLAN, Rufzeichen, Seiten, Helligkeit. Alles gilt für den CYD und den 4 Zoll. Wie du die Seiten bedienst und was sie zeigen, steht im [Benutzerhandbuch](Benutzerhandbuch.md).

---

## 1. Die erste Inbetriebnahme

1. **Strom anschliessen:** USB-C oder Micro-USB, ein normales Handy-Netzteil genügt.
2. **WLAN:** Hat dir jemand das Gerät fertig eingerichtet, verbindet es sich selbst. Das WLAN-Symbol in der Fusszeile wird grün.
3. **Noch kein WLAN eingetragen?** Dann öffnet das Gerät nach etwa 60 Sekunden ein eigenes WLAN namens **«Bandampel-Setup»**. Verbinde dein Handy damit, öffne im Browser `http://192.168.4.1` und trage im Reiter «WLAN» dein Netz ein (Abschnitt 2).
4. **Rufzeichen eintragen:** Reiter «Station und Daten». Fertig.

Die Bandampel unterstützt nur **2,4 GHz**. Dein Router kann beides, aber das Gerät sieht nur 2,4 GHz. Beim iPhone-Hotspot musst du «Kompatibilität maximieren» einschalten, sonst sendet der Hotspot auf 5 GHz und die Bandampel findet ihn nicht.

---

## 2. Das Web-Menü

Alle Einstellungen laufen über den Browser, am Handy, Tablet oder Computer. Dein Gerät muss im selben WLAN sein.

**Aufrufen:** Im Browser `http://bandampel-001.local` eingeben (die Nummer ist die Gerätenummer). Geht das bei dir nicht, nimm die IP-Adresse von der Seite «Info» auf dem Display, zum Beispiel `http://192.168.1.50`.

**Speichern:** Unten klebt immer der gelbe Knopf **«Speichern und neu starten»**. Er speichert alle Reiter auf einmal. Danach startet das Gerät neu, das dauert etwa 10 Sekunden. Das Menü funktioniert im Hoch- und Querformat.

![Web-Menü auf dem Handy](bilder/10_web_handy.jpg)

Das Menü hat 7 Reiter, die wichtigsten zuerst.

### Reiter «Status»

Nur zum Anschauen: WLAN, IP, Signal, Version, Name im Netz, Alter der Daten, Laufzeit, aktuelle Seite.

![Reiter Status](bilder/11_web_status.png)

### Reiter «Anzeige»

- **Seiten:** Jede Seite lässt sich einzeln ausschalten. Wer Space Wx nicht braucht, schaltet die Seite ab. Die Seite Bandplan ist standardmässig aus.
- **Reihenfolge:** Pro Seite eine Position von 1 bis 10. Nur eingeschaltete Seiten erscheinen. Bei gleicher Zahl gilt die bisherige Reihenfolge.
- **Bänder anzeigen:** Pro Band ein Häkchen (160 m bis 10 m, dazu 11 m CB nur für die Seite Bandplan). Wer nur 40 m und 20 m sehen will, schaltet die anderen ab. Gilt für die Seiten Bands, Mode, WSPR und Bandplan. Ist kein Band gewählt, werden alle gezeigt.
- **Seitenwechsel:** Wie viele Sekunden jede Seite im AUTO-Modus steht.
- **SSB, CW:** Zeigen oder verstecken, und welche Betriebsart oben steht.
- **Ausrichtung:** «Bild um 180° drehen», wenn das Gerät auf dem Kopf steht. Gilt nach dem Speichern und Neustart. Hochformat gibt es nicht.

![Reiter Anzeige](bilder/12_web_anzeige.png)

### Reiter «Helligkeit»

- **Modus:** «Fest» (immer gleich hell), «Tag oder Nacht mit Schwelle» oder «Stufenlos nach Lichtsensor» (empfohlen).
- **Tag und Nacht in Prozent:** Weniger Helligkeit spart Strom und Wärme.
- **Kalibrierung:** Raum hell machen, «Aktuell als hell» drücken. Dann den Sensor (kleiner Punkt neben dem Display) abdecken, «Aktuell als dunkel» drücken. Speichern, fertig.

![Reiter Helligkeit](bilder/13_web_helligkeit.png)

### Reiter «WLAN»

- **Bis zu 5 Netze**, das Gerät probiert sie der Reihe nach durch.
- **Netze suchen:** Zeigt, welche WLANs gerade in der Nähe sind. Tippe ins Namensfeld und wähle eins aus. So gibt es keine Tippfehler mehr.
- **Passwort:** Wird nie angezeigt. Leer lassen heisst: bleibt unverändert. Änderst du den Namen eines Netzes, gib das Passwort neu ein.
- **Pause zwischen Versuchen:** Wenn das Netz weg ist, versucht das Gerät es in diesem Abstand wieder.

![Reiter WLAN](bilder/14_web_wlan.png)

### Reiter «Station und Daten»

- **Rufzeichen:** Erscheint klein in der Fusszeile (nur, wenn eins eingetragen ist und der Platz reicht).
- **Zeitzone:** Standard ist Zürich mit automatischer Sommerzeit.
- **Standort:** Breite und Länge für die Sonnenzeiten.
- **WSPR-Seite:** Region (Locator-Felder), Zeitfenster und die Farbschwellen für jedes Band. Daneben steht die aktuelle Zahl, damit du die Schwellen nach Gefühl einstellen kannst.

![Reiter Station und Daten](bilder/15_web_funk.png)
![Reiter Station und Daten, unterer Teil](bilder/15_web_funk_2.png)

### Reiter «System»

- **Gerätenummer:** 1 bis 999. Der Name im Netz heisst dann `bandampel-001.local`, `bandampel-002.local` und so weiter. So laufen mehrere Geräte nebeneinander.
- **Menü-Passwort:** Leer heisst: kein Passwort. Mit Passwort fragt der Browser beim Öffnen nach (Benutzername: `admin`).
- **Werkseinstellung:** Löscht alle gespeicherten Einstellungen. Zur Sicherheit musst du das Menü-Passwort eingeben (oder `000000`, wenn keins gesetzt ist).

![Reiter System](bilder/16_web_system.png)

### Reiter «Über»

Version, Urheber, Lizenzen, Datenquellen und der Link zum Projekt auf GitHub. Hier lässt sich nichts ändern.

![Reiter Über](bilder/18_web_ueber.png)

---

## 3. Helligkeit und Nachtmodus

Der CYD hat einen kleinen Lichtsensor (die Variante 4 Zoll hat keinen, dort ist die Helligkeit fest). Im Modus «Stufenlos» passt sie die Helligkeit gleitend an: Bei Tageslicht leuchtet sie mit dem Tageswert (Standard 60 Prozent), im dunklen Zimmer mit dem Nachtwert (Standard 10 Prozent). Die Übergänge sind sanft, sie springt also nicht, wenn jemand am Sensor vorbeigeht.

Wenn die Helligkeit nicht passt:
- Zu hell nachts: Nachtwert im Menü senken.
- Zu dunkel am Tag: Tageswert erhöhen.
- Reagiert zu früh oder zu spät: Kalibrierung neu machen (Reiter «Helligkeit»).

---

## 4. Notausgang: BOOT-Taste

Wenn das Web-Menü nicht mehr erreichbar ist (zum Beispiel wegen eines Tippfehlers im WLAN-Namen) oder du alles zurücksetzen willst:

1. Im normalen Betrieb die **BOOT-Taste halten**.
2. Nach 5 Sekunden erscheint ein roter Countdown.
3. **Loslassen bricht ab**, es passiert nichts.
4. Bei 0 löscht das Gerät alle gespeicherten Einstellungen und startet neu.

Danach gelten wieder die Vorgaben, die in der Firmware stehen (Datei `secrets.h` beim Selbstbau). Findet das Gerät kein bekanntes WLAN, öffnet es nach 60 Sekunden das Notfall-WLAN «Bandampel-Setup».

Die Taste darf beim **Einschalten nicht gedrückt** sein. Sonst startet der ESP32 in den Programmiermodus. Das ist harmlos, ein kurzer Druck auf RESET behebt es.

![Countdown der BOOT-Taste](bilder/17_boot_countdown.jpg)

---

Weiter: [Benutzerhandbuch](Benutzerhandbuch.md). Wenn etwas klemmt: Kapitel «Wenn etwas klemmt» dort.
