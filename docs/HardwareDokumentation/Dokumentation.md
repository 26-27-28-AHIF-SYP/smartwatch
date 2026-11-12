# Smartwatch: Hardware Projektdokumentation

| Feld | Eintrag |
|------|---------|
| Erstellt am | 05.11.2026 |
| Zuletzt bearbeitet am | 5.11.2026 |
| Zuletzt bearbeitet von | Elena Mayer |

## Team

| Name | Rolle / Aufgabenbereich |
|------|-------------------------|
|Elena Mayer | Hadware  | 
|Annika Neuhauser |  Hadware | 
|Victor Ehrenmüller | Software | 
| Paul Stolz|Software | 

## 1. Projektübersicht

Wir bauen eine modulare Open Source Smartwatch auf Basis des ESP32 S3 mit rundem Touchdisplay. Hardware und Software (C/C++, LVGL) entwickeln wir selbst. Die meisten Bauteile sind geliefert, die erste Software läuft im PC Simulator.

| Feld | Eintrag |
|------|---------|
| Projektname | Smartwatch SYP 4AHIF |
| Kurzbeschreibung | Selbst gebaute Smartwatch mit eigenem Betriebssystem, Open Source und modular |
| Ziel | Funktionsfähiger Prototyp im 3D gedruckten Gehäuse, Akkulaufzeit über 24 h |
| Team | 4 Personen, SYP Projekt |
| Repository | [github.com/26-27-28-AHIF-SYP/smartwatch](https://github.com/26-27-28-AHIF-SYP/smartwatch) |
| Gestartet | September 2026 |
| Aktueller Stand | Phase 1 (Hardware Prototyping) und Phase 2 (Software Fundament) laufen parallel |

## 2. Anforderungen und Features

Die Features stammen aus dem Projektantrag und dem Pflichtenheft. Abhaken, sobald sie auf der echten Uhr laufen.

**Muss**

* [ ] Ziffernblatt mit Uhrzeit, Datum und Akkustand (digital und analog, Darkmode)
* [ ] Touch Gestensteuerung und Menüsystem
* [ ] Wecker mit Schlummerfunktion, Timer, Stoppuhr mit Rundenzeiten
* [ ] Bluetooth Verbindung zum Handy (Zeit und Wetter synchronisieren)
* [ ] Schrittzähler mit Aktivitätsverlauf
* [ ] Kompass (Magnetometer)
* [ ] Vibration bei Wecker und Timer
* [ ] Tic Tac Toe

**Kann (bei Zeitüberschuss)**

* [ ] Herzfrequenzmessung (z. B. MAX30102)
* [ ] Schlaftracking
* [ ] Physische Tasten als Fallback

**Rahmenbedingungen**

* Akkulaufzeit: mindestens 24 h im Mischbetrieb
* Armband: 20 oder 22 mm
* Budget laut Antrag: 111,55 pro Prototyp

## 3. Stückliste (BOM)

Die Teile kosten zusammen **111,55 €** inklusive 36 € Versand. Damit liegen wir über dem geplanten Budget von 55 bis 85 €, vor allem wegen der Versandkosten. Status: noch nicht bestellt / bestellt / geliefert / verbaut.

| Bauteil | Funktion | Preis (€) | Link | Status |
|---------|----------|----------:|------|--------|
| Waveshare ESP32 S3 Touch LCD 1.28 | Mikrocontroller, rundes Touchdisplay, IMU, Ladeschaltung | 32,90 | [Link](https://www.amazon.de/-/en/Waveshare-ESP32-S3-Development-Integrates-Resolution/dp/B0CSFFHNWT) | geliefert |
| Magnetometer QMC5883L | Kompass | 3,23 | [Link](https://www.amazon.de/-/en/Reland-Sun-QMC5883L-Compass-Magnetometer/dp/B08QW7XRJP) | geliefert |
| Realtime Clock (AZDelivery) | Uhrzeit auch ohne Strom halten | 10,07 | [Link](https://www.amazon.de/AZDelivery-RTC-Batterie-inklusive-Arduino/dp/B01M2B7HQB) | bestellt |
| LiPo Akku (innCraft) | Stromversorgung | 9,42 | [Link](https://www.amazon.de/Lithium-Polymer-innCraft-51021-020-Anschluss/dp/B0GDP4PH7G) | geliefert |
| Vibrationsmotor | Vibration bei Wecker und Timer | 1,95 | [Link](https://www.amazon.de/ONPIRA-Vibrationsmotor-Unwucht-Varianten-Ausw%C3%A4hlen/dp/B08G1C6N3H/) | geliefert |
| Schaltlitze | Verkabelung | 4,99 | [Link](https://www.amazon.de/Xenterio-Schaltlitze-14mm%C2%B2-Kupfer-verzinnt/dp/B0774XZK5V?th=1) | geliefert |
| Schiebeschalter (Hardware Kill Switch) | Akku hart trennen | 8,98 | [Link](https://www.amazon.de/WMYCONGCONG-Position-1P2T-Vertikaler-Mikroschiebeschalter/dp/B07BMPVDMD) | geliefert |
| Federstege für Armband | Armband am Gehäuse befestigen | 4,01 | [Link](https://www.amazon.de/Eichm%C3%BCller-Premium-Edelstahl-Federstege-Armb%C3%A4nder/dp/B01HDWANOA) | bestellt |
| Versand | | 36,00 | | bezahlt |
| **Gesamt** | | **111,55** | | |

## 4. Board, Schaltung und Pinbelegung

Herzstück ist das Waveshare ESP32 S3 Touch LCD 1.28. Alle Details, Schaltpläne und das vollständige Pinout stehen in der [Waveshare Dokumentation](https://docs.waveshare.com/ESP32-S3-Touch-LCD-1.28).

**Daten des Boards**

| Eigenschaft | Wert |
|-------------|------|
| Prozessor | ESP32 S3, Dual Core bis 240 MHz |
| Speicher | 512 KB SRAM, 2 MB PSRAM, 16 MB Flash |
| Funk | WLAN 2,4 GHz, Bluetooth 5 (LE) |
| Display | 1,28 Zoll rund, 240 x 240 Pixel, Treiber GC9A01A über SPI |
| Touch | CST816S über I2C |
| Bewegungssensor | QMI8658, 6 Achsen (Beschleunigung und Gyroskop) |
| Akkuanschluss | MX1.25 2P für 3,7 V LiPo, Ladechip ETA6096 |

**Pinbelegung**

Die externen Sensoren hängen am gleichen I2C Bus wie Touch und IMU. Die I2C Adressen sind Standardwerte aus den Datenblättern und müssen mit einem I2C Scan bestätigt werden.

| Bauteil | Signal | ESP32 Pin | Hinweis |
|---------|--------|-----------|---------|
| Display Hintergrundbeleuchtung | PWM | GPIO2 | auf dem Board |
| I2C Bus (Touch, IMU, externe Sensoren) | SDA | GPIO6 | gemeinsamer Bus |
| I2C Bus (Touch, IMU, externe Sensoren) | SCL | GPIO7 | gemeinsamer Bus |
| Akkuspannung | ADC | GPIO1 | Spannungsteiler 200 k / 100 k |
| Magnetometer QMC5883L | I2C | GPIO6 / GPIO7 | Adresse vermutlich 0x0D |
| Realtime Clock | I2C | GPIO6 / GPIO7 | Adresse vermutlich 0x68 |
| Vibrationsmotor | GPIO über Transistor | noch offen | Motor nie direkt an den Pin |
| Kill Switch | Akku Plusleitung | kein GPIO | trennt den Akku mechanisch |

**Stromversorgung**

* Akku: 3,7 V LiPo, Kapazität laut Pflichtenheft ca. 350 mAh (beim gekauften Akku prüfen)
* Akkuspannung in Software: `3.3 / 4096 * 3 * ADC_Wert`
* Gemessener Verbrauch: noch nicht gemessen

## 5. Mechanik und Gehäuse

Das Gehäuse wird selbst konstruiert und 3D gedruckt. Es ist für Phase 6 geplant und noch nicht begonnen.

* Gehäuse: 3D Druck, Material noch offen (z. B. PLA oder PETG)
* Display: aktive Fläche 32,4 mm Durchmesser, Maße des Boards aus der [Waveshare Dokumentation](https://docs.waveshare.com/ESP32-S3-Touch-LCD-1.28) übernehmen
* Armband: 20 oder 22 mm, befestigt mit Federstegen
* Platz einplanen für: Akku, Magnetometer, RTC, Vibrationsmotor, Kill Switch
* Magnetometer möglichst weit weg von Akku und Vibrationsmotor, sonst stört deren Magnetfeld den Kompass
* CAD Datei: noch offen
* Fotos vom Aufbau: hier einfügen

## 6. Software / Firmware

Das erste Programm ist ein digitales Ziffernblatt, das im PC Simulator läuft. So können wir die Oberfläche entwickeln, bevor die Hardware fertig ist. Laut AGENTS.md greift UI Code nie direkt auf Hardware zu, sondern nur über Schnittstellen und Mocks.

| Feld | Eintrag |
|------|---------|
| Sprache | C (Simulator), später C/C++ auf dem ESP32 |
| UI Bibliothek | [LVGL](https://github.com/lvgl/lvgl) Version 9, fixiert auf Commit 9b8b8f8 über `scripts/bootstrap.ps1` |
| Simulator | LVGL PC Port mit SDL2, Build mit CMake, optional FreeRTOS |
| Entwicklungsumgebung | VS Code; für die Hardware Arduino oder ESP IDF (noch offen) |
| Bildschirm im Simulator | 240 x 240 Pixel, wie das echte Display |
| Code | `simulator/src/main.c` |

**Was das Programm macht**

1. Start: LVGL wird initialisiert und ein SDL Fenster mit 240 x 240 Pixel geöffnet.
2. Ziffernblatt: Es zeichnet drei Labels, die Uhrzeit groß in der Mitte (Format 14:30), das Datum darunter (Format Mon, 15 Oct) und den Akkustand oben.
3. Aktualisierung: Ein LVGL Timer ruft jede Sekunde `time_update_timer_cb` auf. Die Zeit kommt vorerst von der PC Uhr und ersetzt so die RTC (Mock).
4. Hauptschleife: `lv_timer_handler()` läuft dauernd und zeichnet das Display neu.

**Noch Platzhalter**

* Akkustand ist fix auf 85 % gesetzt
* Uhrzeit kommt von der PC Uhr statt von der RTC
* Energiesparmodus (Deep Sleep) fehlt noch

## 7. Bautagebuch

Die ersten Einträge stammen aus der Git Historie, der neueste steht oben. Neue Einträge oben einfügen und den eigenen Namen dazuschreiben.

| Datum | Name | Was gemacht | Ergebnis | Dauer |
|-------|------|-------------|----------|-------|
| | | | | |
| 05.11.2026 | | Bestandsliste der Hardware angelegt | Gesamtkosten 111,55 € | |
| 27.10.2026 | | Mockups für Uhrzeit, Wetter, Nachrichten und Einstellungen | in resources/Mockups | |
| 22.10.2026 | | User Stories ergänzt | in resources/UserStories | |
| 20.10.2026 | | AGENTS.md mit Arbeitsregeln angelegt | | |
| 16.10.2026 | | Setup Skript für den Simulator verbessert | läuft auch außerhalb des Simulator Ordners | |
| 15.10.2026 | | Deployment Diagramm erstellt | in resources/Diagramm | |
| 11.10.2026 | | LVGL Simulator aufgesetzt, erstes Ziffernblatt mit Uhrzeit und Datum | funktioniert im Simulator | |
| 01.10.2026 | | Projektantrag geschrieben | | |
| 25.09.2026 | | Repository und README angelegt | | |
| 11.10.2026 | Testen der Uhr | Der Esp wurde von uns getestet mit dem StarterKit der Uhr | Funkitoniert | 2 stunden |

## 8.  Arbeitsprotokoll

11.10.2026: 
Wir haben von dieser Webseite https://docs.waveshare.com/ESP32-S3-Touch-LCD-1.28 das dev kid verwendet.
Das Ergebnis:

<video src="Erster_Versuch.mp4" controls width="400"></video>

[Video öffnen: Erster_Versuch.mp4](Erster_Versuch.mp4)

<img src="Foto_Erstes_Laufen.jpeg" alt="Display zeigt nach dem ersten Start BLAU und Tippen = Farbe" width="300">

## 9. Tests und Messungen

Noch keine Hardware Messungen. Die Sollwerte kommen aus dem Pflichtenheft.

| Test | Erwartet | Gemessen | Bestanden? | Getestet von | Datum |
|------|----------|----------|------------|--------------|-------|
| Ziffernblatt im Simulator | Uhrzeit und Datum, jede Sekunde aktualisiert | funktioniert | ja | | |
| I2C Scan (Touch, IMU, Magnetometer, RTC) | alle Geräte gefunden | | | | |
| Akku laden über USB | Ladeschaltung lädt den Akku | | | | |
| Stromverbrauch aktiv | | mA | | | |
| Stromverbrauch Deep Sleep | 0,1 bis 0,5 mA | mA | | | |
| Akkulaufzeit Mischbetrieb | mindestens 24 h | h | | | |

## 10. Probleme und Lösungen

Neue Fehler hier sofort eintragen, der neueste oben.

| Datum | Name | Problem | Ursache | Lösung |
|-------|------|---------|---------|--------|
| | | | | |
| 12.10.2026 | | Repository war mit 1,3 Millionen Zeilen viel zu groß | LVGL und Build Dateien waren mit eingecheckt | LVGL wird jetzt per Skript geladen, nur noch ca. 8.000 Zeilen |
| 11.10.2026 | | Dateien verloren gegangen | | wiederhergestellt |

## 11. Offene Punkte und Quellen

**Nächste Schritte**

| Aufgabe | Zuständig | Bis wann | Erledigt |
|---------|-----------|----------|----------|
| Ziffernblatt auf das echte Board flashen und Display testen | | | [ ] |
| I2C Scan machen und Adressen in der Pinbelegung eintragen | | | [ ] |
| Vibrationsmotor mit Transistor anlöten, GPIO festlegen | | | [ ] |
| Akku anschließen, Ladeschaltung und Kill Switch testen | | | [ ] |
| Grundverbrauch messen | | | [ ] |
| Entscheiden: Arduino oder ESP IDF | | | [ ] |

**Offene Fragen**

* Welcher Chip sitzt auf dem gekauften RTC Modul? Im Pflichtenheft steht DS1307, gekauft wurde ein AZDelivery Modul.
* Welche Kapazität hat der gekaufte innCraft Akku? Geplant waren ca. 350 mAh.

**Quellen und Datenblätter**

* [Waveshare ESP32 S3 Touch LCD 1.28 Dokumentation](https://docs.waveshare.com/ESP32-S3-Touch-LCD-1.28)
* [LVGL](https://github.com/lvgl/lvgl)
* [LVGL PC Simulator (lv_port_pc_vscode)](https://github.com/lvgl/lv_port_pc_vscode)
* [Projekt Repository](https://github.com/26-27-28-AHIF-SYP/smartwatch)
