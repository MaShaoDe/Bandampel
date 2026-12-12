<!-- SPDX-License-Identifier: CC-BY-4.0 -->
<!-- Copyright (c) 2026 Marcel Sauder aka FerienBSD -->
# Flashen: Die Firmware auf das Board spielen

Gilt für beide Varianten (CYD und 4 Zoll). Du brauchst keine Vorkenntnisse. Rechne mit etwa 30 Minuten, beim ersten Mal mit etwas mehr. Es gibt 2 Wege: mit dem Programm «Arduino IDE» (mit Maus) oder mit `arduino-cli` (Terminal). Nimm einen von beiden. Teile und Aufbau stehen in [Stückliste](Stueckliste.md) und [Aufbau](Aufbau.md).

## 1. Voraussetzungen

- Das Board ist zusammengesteckt (Variante B) und per USB-Kabel mit Datenleitungen am Computer.
- Der Computer zeigt das Board als Anschluss (Port). Wenn nicht, installiere den Treiber für den USB-Chip (CH340 oder CP210x, je nach Board) und probiere ein anderes Kabel.
- Du hast ein WLAN mit 2,4 GHz (5 GHz kann der ESP32 nicht). Beim iPhone-Hotspot «Kompatibilität maximieren» einschalten.

## 2. Programm holen

Auf GitHub «Code», dann «Download ZIP» und entpacken. Oder mit `git clone https://github.com/MaShaoDe/Bandampel`. Der Ordner mit dem Programm heisst `firmware/bandampel`.

## 3. Datei secrets.h anlegen (nötig)

Ohne diese Datei lässt sich das Programm nicht kompilieren.

1. Im Ordner `firmware/bandampel` die Datei `secrets.h.example` kopieren.
2. Die Kopie `secrets.h` nennen.
3. Mit einem Texteditor öffnen und bei `WIFI_LIST` den Namen und das Passwort deines WLAN eintragen.
4. Für die Variante 4 Zoll zusätzlich diese 4 Zeilen einschalten (ohne `//` am Anfang). Für den CYD müssen sie **ausgeschaltet** bleiben (mit `//`):

```
#define BOARD_DEVKIT 1
#define PANEL_ST7796 1
#define UI_WIDE 1
#define BRIGHT_MODE 0
```

Alles andere in der Datei ist optional (Rufzeichen, Farben, Helligkeit, Seiten). Das WLAN lässt sich später auch im Web-Menü ändern. Werte aus dem Web-Menü haben Vorrang vor `secrets.h`. Die Datei kommt nie in ein öffentliches Repository.

## 4a. Aufspielen mit der Arduino IDE (mit Maus)

1. Arduino IDE 2 von arduino.cc installieren.
2. Menü «Datei», «Einstellungen», bei «Additional boards manager URLs» eintragen: `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. Links «Boards-Manager», nach «esp32» suchen, «esp32 by Espressif Systems» installieren (getestet mit 3.3.12).
4. Links «Bibliotheksverwaltung», nach «LovyanGFX» suchen und installieren (getestet mit 1.2.19).
5. `firmware/bandampel/bandampel.ino` öffnen.
6. Menü «Werkzeuge» (Tools):
   - Board: **ESP32 Dev Module**
   - Partition Scheme: **Huge APP (3MB No OTA/1MB SPIFFS)** (wichtig: Mit der Standard-Aufteilung ist das Programm zu gross und das Kompilieren bricht ab)
   - Port: der Anschluss des Boards (Windows: «COM3» oder ähnlich, macOS: `/dev/cu.wchusbserial...` oder `/dev/cu.usbserial...`)
7. Pfeil «Hochladen» (rechts oben) drücken. Beim ersten Mal dauert es mehrere Minuten.

## 4b. Aufspielen mit arduino-cli (Terminal)

`arduino-cli` installieren: macOS `brew install arduino-cli`, Windows Download unter docs.arduino.cc/arduino-cli/installation. Dann im Terminal (Windows: PowerShell):

```
arduino-cli config init
arduino-cli config add board_manager.additional_urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core update-index
arduino-cli core install esp32:esp32
arduino-cli lib install LovyanGFX
arduino-cli board list
```

`board list` zeigt den Port des Boards (macOS `/dev/cu.wchusbserial10` oder `/dev/cu.usbserial-0001` oder ähnlich, Windows `COM3` oder ähnlich). Der Name kann sich beim Umstecken ändern, deshalb vor jedem Aufspielen nachsehen. Dann im Repository-Ordner:

```
cd firmware/bandampel
arduino-cli compile && arduino-cli upload -p DEIN_PORT
```

`DEIN_PORT` durch den Port ersetzen. Die Datei `sketch.yaml` im Ordner stellt Board und die Flash-Aufteilung «Huge APP» schon richtig ein. Gibst du `--fqbn` selbst an, hänge `:PartitionScheme=huge_app` an. Das `&&` verhindert, dass nach einem Kompilierfehler die alte Version hochgeladen wird.

Die Einstellungen im Web-Menü (WLAN, Rufzeichen, Seiten) bleiben beim erneuten Aufspielen mit `arduino-cli upload` erhalten.

## 4c. Fertige Firmware (.bin) aufspielen (ohne Quellcode, ungetestet)

Der einfachste Weg, wenn du nichts kompilieren willst: Im Bereich «Releases» auf GitHub liegt (sobald sie dort hochgeladen wurde) eine Datei `bandampel.ino.merged.bin` (etwa 4 MB, sie füllt den ganzen Flash). Sie enthält Bootloader, Flash-Aufteilung und Programm in einer Datei und ist ohne WLAN-Daten und ohne Rufzeichen gebaut. Diese Anleitung ist noch **ungetestet**.

**Nur für den CYD mit ILI9341:** Die Datei ist für den CYD mit dem Display ILI9341 gebaut. Für den 4 Zoll gibt es noch keine fertige Datei, dort baust du selbst (4a oder 4b). Hat dein CYD 2 USB-Anschlüsse, ist das Display oft ein ST7789, und die Farben stimmen dann vermutlich nicht. Welches Display du hast, zeigt das Tool in `firmware/tools/cyd_id`. In diesem Fall baust du selbst und trägst in `secrets.h` die Zeile `#define PANEL_ST7789 1` ein.

1. Werkzeug `esptool` installieren (braucht Python): `pip install esptool`
2. Den Anschluss (Port) suchen: macOS `ls /dev/cu.*`, Windows im Geräte-Manager (zum Beispiel `COM5`).
3. Aufspielen (Dateiname und Port anpassen):

```
esptool --chip esp32 --port DEIN_PORT --baud 921600 write-flash 0x0 bandampel.ino.merged.bin
```

Bei älteren esptool-Versionen (4.x) heisst der Befehl `esptool.py` und `write_flash`. Gespeicherte Einstellungen gehen dabei vermutlich verloren.

## 5. Erster Start

1. Nach dem Hochladen startet das Gerät von selbst. Das Display zeigt «WLAN suchen».
2. Wenn dein WLAN stimmt, zeigt die Fusszeile nach einigen Sekunden das Alter der Daten und die Seiten füllen sich.
3. Das Web-Menü erreichst du im gleichen WLAN unter `http://bandampel-001.local`. Geht das nicht (manche Android-Geräte), nimm die IP-Adresse von der Seite «Info» auf dem Display, zum Beispiel `http://192.168.1.50`.
4. Findet das Gerät 60 Sekunden lang kein bekanntes WLAN, öffnet es ein eigenes WLAN namens **Bandampel-Setup**. Mit dem Handy verbinden, im Browser `http://192.168.4.1` öffnen, im Reiter «WLAN» Name und Passwort eintragen und «Speichern und neu starten» drücken. Dafür brauchst du `secrets.h` nicht zu ändern.

## 6. Wenn etwas klemmt

| Was du siehst | Mögliche Ursache | Was hilft |
|---|---|---|
| Kein Port in der Liste | Kabel nur zum Laden, Treiber fehlt, loser Stecker | Anderes Kabel, Treiber für CH340 oder CP210x installieren, abziehen und wieder einstecken. |
| Der Port heisst plötzlich anders | Der Name hängt vom Board und Treiber ab (zum Beispiel `wchusbserial10` beim CYD, `usbserial-0001` beim 4 Zoll) | Vor jedem Aufspielen `arduino-cli board list`. Suche nicht nach festen Namen. |
| «Connecting...» bleibt hängen | Das Board geht nicht in den Flash-Modus | Beim Aufspielen die BOOT-Taste halten, bis der Upload startet. |
| Kompilieren bricht ab, «zu gross» | Falsche Flash-Aufteilung | «Huge APP» wählen (Arduino IDE) oder `sketch.yaml` verwenden (arduino-cli). |
| Kompilieren bricht ab, `secrets.h` fehlt | Datei nicht angelegt | Kapitel 3. |
| Weisser oder dunkler Schirm nach dem Aufspielen | `secrets.h` passt nicht zum Board | CYD: die 4 Zeilen für den 4 Zoll müssen mit `//` ausgeschaltet sein. 4 Zoll: sie müssen eingeschaltet sein. Danach neu kompilieren und aufspielen. |
| Farben falsch (Rot und Blau vertauscht, negativ) | Anderer Display-Chip oder Farbfolge | Hinweise bei «Anzeige-Farben» in `secrets.h.example`, zum Beispiel `PANEL_ST7789 1` beim CYD mit 2 USB-Anschlüssen. |
| Bild verdreht (4 Zoll) | Drehung | `PANEL_ROT` mit 0 bis 3 in `secrets.h` probieren, oder im Web-Menü «Bild um 180° drehen». |
| Nach dem Aufspielen läuft noch die alte Version | Das Kompilieren ist fehlgeschlagen, und die alte Datei wurde hochgeladen | Immer mit `&&` verbinden. Die Version steht auf der Seite «About». |
| Menü nicht erreichbar, falsche Werte gespeichert | Tippfehler im WLAN | BOOT-Taste 10 Sekunden halten stellt die Werkseinstellung her. |

## 7. Weiter

Bedienung, Seiten und Einstellungen: [Benutzerhandbuch](Benutzerhandbuch.md). Technik: [Firmware_V1.md](Firmware_V1.md).
