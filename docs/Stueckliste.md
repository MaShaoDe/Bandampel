<!-- SPDX-License-Identifier: CC-BY-4.0 -->
<!-- Copyright (c) 2026 Marcel Sauder aka FerienBSD -->
# Stückliste: Was du brauchst

Es gibt 2 Varianten. Die Firmware ist für beide dieselbe, nur die Hardware ist verschieden.

| | Variante A: CYD 2,8 Zoll | Variante B: 4 Zoll |
|---|---|---|
| Aufwand | Einstecken und flashen, kein Löten | Display und Board mit 12 Drähten verbinden |
| Bild | 320 x 240, kompakt | 480 x 320, grösser |
| Geeignet für | Einstieg | Wer ein grosses Display will |

Die Suchbegriffe unten sind Vorschläge für AliExpress, eBay, Amazon und andere Shops. Preise und Links gebe ich bewusst nicht an, sie ändern sich ständig. Verkäufer und Modelle bitte vor dem Kauf prüfen.

## Variante A: CYD (Cheap Yellow Display)

| Teil | Suchbegriff | Hinweis |
|---|---|---|
| Fertiges Board mit Display | `ESP32-2432S028R` oder `ESP32 CYD 2.8 inch` | 2,8 Zoll, 240 x 320, Touch, Lichtsensor, alles auf einer Platine. Der Name steht hinten auf der Platine. |
| USB-Kabel | passend zum Anschluss am Board (Micro-USB oder USB-C) | Muss Daten übertragen, reine Ladekabel gehen nicht. |

Es gibt Boards mit 1 oder 2 USB-Anschlüssen. Beim Board mit 2 Anschlüssen ist das Display oft ein ST7789 statt ILI9341 und braucht eine Einstellung (siehe [Nachbauen](Nachbauen.md)). Fertig, mehr braucht es nicht.

## Variante B: 4 Zoll mit ESP32 DevKit

| Teil | Suchbegriff | Hinweis |
|---|---|---|
| ESP32 DevKit | `ESP32 DevKit V1`, `ESP32-WROOM-32 development board` | Beliebiges DevKit mit ESP32-WROOM-32 und USB. Die GPIO-Nummern sind bei diesen Boards gleich. 30 oder 38 Pins sind beide möglich (nicht geprüft). |
| 4-Zoll-Display | `4.0 inch TFT LCD SPI ST7796 480x320 touch` | Treiberchip **ST7796**, 480 x 320, SPI, mit Touch (XPT2046). Der Chip steht oft auf der Rückseite. Ein Modul mit ILI9488 ist ungetestet. |
| Verbindungskabel | `Dupont jumper wire female to female` | 12 Stück, 10 bis 20 cm. Je nach Board und Display brauchst du Buchse auf Buchse oder Buchse auf Stift. |
| Steckbrett (Breadboard) | `breadboard 830 points` | Nur wenn du das DevKit zum Verbinden darauf steckst. Mit Dupont-Kabeln direkt von Pin zu Pin geht es auch ohne. |
| USB-Kabel | passend zum DevKit (Micro-USB oder USB-C) | Muss Daten übertragen. |

Ob du löten musst, hängt von den Teilen ab: Viele Displays und DevKits kommen mit schon verlöteten Stiftleisten, manche liegen lose bei. Das steht in der Beschreibung des Angebots. Das habe ich nicht für alle Anbieter geprüft.

Einen Lichtsensor hat Variante B nicht. Die Helligkeit ist dann fest (`BRIGHT_MODE 0`).

## Was du sonst brauchst

- Einen Computer (Windows, macOS oder Linux) zum Aufspielen der Firmware.
- Ein WLAN mit 2,4 GHz (5 GHz kann der ESP32 nicht).
- Optional: ein 3D-gedrucktes Gehäuse. Such auf Thingiverse, Printables oder MakerWorld nach dem Namen deines Boards («CYD case», «ESP32-2432S028 case»). Ein eigenes Gehäuse gibt es noch nicht.

## Weiter

[Aufbau](Aufbau.md), dann [Nachbauen](Nachbauen.md) (Firmware aufspielen).
