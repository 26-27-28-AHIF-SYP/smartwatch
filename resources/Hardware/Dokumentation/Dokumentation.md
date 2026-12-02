# Smartwatch: Hardware Projektdokumentation

| Feld | Eintrag |
|------|---------|
| Erstellt am | 05.11.2026 |
| Zuletzt bearbeitet am | 17.11.2026 |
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
| Aktueller Stand | Phase 1 (Hardware Prototyping) und Phase 2 (Software Fundament) laufen parallel. Seit 17.11.2026 läuft die Uhr auch mit Akku. |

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
* [x] Tic Tac Toe (läuft seit 12.11.2026 auf der echten Uhr, gegen die Uhr)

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

* Akku: innCraft Energy 702030, 3,7 V LiPo, 350 mAh, Maße 32 x 20 x 7 mm
* Akkustecker: Molex PicoBlade 51021 (2 polig, Raster 1,25 mm), passt in den MX1.25 Anschluss am Board
* **Achtung Polung:** Ab Werk war am Akkustecker Rot (Plus) auf der Minus Seite des Boards. Die Kontakte im Stecker wurden am 17.11.2026 getauscht. Bei jedem neuen Akku vor dem Anstecken mit dem Multimeter prüfen: rote Messspitze auf den Kontakt, der auf **+** am Board trifft, Anzeige muss +3,7 bis 4,2 V sein.
* Akkuspannung in Software: `analogReadMilliVolts(1) * 3` (GPIO1, Spannungsteiler 200 k / 100 k), Mittelwert aus 16 Messungen
* Prozentanzeige: grobe lineare Schätzung, 3,3 V = 0 %, 4,2 V = 100 %
* Hinweis: Mit angestecktem USB zeigt die Messung ca. 4,19 V (Ladespannung). Den echten Akkustand sieht man nur ohne USB.
* Kill Switch: noch nicht eingebaut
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

### Setup Code auf dem echten Board

Zum Testen der Hardware gibt es ein eigenes Programm in [SetupCode/Setup](../SetupCode/Setup). Es ist ein Testprogramm und nicht die spätere Firmware.

| Feld | Eintrag |
|------|---------|
| Ordner | `resources/Hardware/SetupCode/Setup` (in VS Code genau diesen Ordner öffnen, sonst findet PlatformIO das Projekt nicht) |
| Werkzeug | VS Code mit PlatformIO, Framework Arduino |
| Bibliotheken | LVGL 8.3, LovyanGFX 1.1, RTClib 2.1 |
| Wichtige Einstellungen | `memory_type = qio_qspi` (2 MB Quad PSRAM) und `ARDUINO_USB_CDC_ON_BOOT=0` (USB C läuft über den CH343 Chip auf UART0) |
| Flashen | Board per USB anstecken, in PlatformIO auf Upload klicken, Serial Monitor mit 115200 Baud |

**Bedienung auf der Uhr:** nach links oder rechts wischen wechselt die Seite.

| Seite | Inhalt |
|-------|--------|
| 1. Uhr | Uhrzeit, Datum, Akkuspannung und Prozent. Lange drücken öffnet die Farbthemen. Oben ein Ausschaltknopf |
| 2. Bewegung | Werte des Bewegungssensors QMI8658, Temperatur, Wasserwaage und einfache Testschritte |
| 3. Touch | Punkt und Koordinaten an der berührten Stelle |
| 4. Display | Helligkeitsregler und Farbtest (Rot, Grün, Blau, Weiß) |
| 5. System | Akku, Laufzeit, freier Speicher, Chip Temperatur, I2C Geräteliste (antippen scannt neu) |
| 6. Tic Tac Toe | Spiel gegen die Uhr, Logik in `tictactoe.cpp` getrennt von der Anzeige |
| 7. Simon | Farbfolge merken und nachtippen, Rekord wird gespeichert, Logik in `simon.cpp` |

**Sparmodus:** Der Ausschaltknopf auf der Uhrseite schaltet in einen Sparmodus. Display sehr dunkel, Bewegungssensor aus, Prozessor auf 80 MHz, in der Mitte ein Einschaltknopf. Das ist noch kein echter Tiefschlaf. Optional kann ein Profilbild als Ausschaltknopf verwendet werden. Die Bilddatei `include/avatar.h` steht in der `.gitignore` und wird nicht ins Repository übernommen. Ohne diese Datei baut das Programm trotzdem.

## 7. Bautagebuch

Die ersten Einträge stammen aus der Git Historie, der neueste steht oben. Neue Einträge oben einfügen und den eigenen Namen dazuschreiben.

| Datum | Name | Was gemacht | Ergebnis | Dauer |
|-------|------|-------------|----------|-------|
| | | | | |
| 17.11.2026 | Elena Mayer, Annika Neuhauser | Polung am Akkustecker geprüft und Kontakte getauscht, Uhr mit Akku gestartet | Uhr läuft ohne USB mit Akku | |
| 17.11.2026 | Elena Mayer, Annika Neuhauser | Ausschaltknopf mit Sparmodus in den Setup Code eingebaut | funktioniert auf der Uhr | |
| 12.11.2026 | Elena Mayer, Annika Neuhauser | Setup Code auf das echte Board geflasht, PlatformIO Einstellungen korrigiert | Uhr startet, Serial Monitor zeigt Ausgaben | |
| 12.11.2026 | Elena Mayer, Annika Neuhauser | Akkuanzeige, Testseiten, Tic Tac Toe und Simon in den Setup Code eingebaut | läuft auf der Uhr | |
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

12.11.2026:
Der Setup Code aus `SetupCode/Setup` wurde zum ersten Mal auf das echte Board geflasht. Zuerst ist die Uhr direkt nach dem Start abgestürzt, weil in der `platformio.ini` der falsche PSRAM Typ eingestellt war. Danach kamen keine Ausgaben im Serial Monitor an, weil die serielle Ausgabe auf den falschen USB Weg eingestellt war. Nach beiden Korrekturen lief die Uhr. Der I2C Scan fand den Touch Controller (0x15) und den Bewegungssensor (0x6B). Danach wurden Akkuanzeige, Testseiten und die Spiele Tic Tac Toe und Simon eingebaut.

17.11.2026:
Beim Abziehen von USB ging die Uhr aus, obwohl der Akku angesteckt war. Auf einem Foto vom Stecker war zu sehen, dass das rote Kabel (Plus) auf der Minus Seite des Boards steckte. Der Akku blieb kalt, es ist also nichts beschädigt worden. Die beiden Kontakte im Molex Stecker wurden getauscht: Rastnase mit einer Nadel herunterdrücken, Kontakt nach hinten herausziehen, auf der anderen Seite wieder einrasten. Immer nur einen Kontakt frei haben und den freien Kontakt mit Klebeband isolieren, damit kein Kurzschluss entsteht. Danach startete die Uhr auch ohne USB nur mit dem Akku. Außerdem wurde ein Ausschaltknopf mit Sparmodus eingebaut.

## 9. Tests und Messungen

Noch keine Hardware Messungen. Die Sollwerte kommen aus dem Pflichtenheft.

| Test | Erwartet | Gemessen | Bestanden? | Getestet von | Datum |
|------|----------|----------|------------|--------------|-------|
| Ziffernblatt im Simulator | Uhrzeit und Datum, jede Sekunde aktualisiert | funktioniert | ja | | |
| Setup Code auf das Board flashen | Uhr startet und zeigt das Ziffernblatt | funktioniert | ja | Elena Mayer, Annika Neuhauser | 12.11.2026 |
| I2C Scan (Touch, IMU, Magnetometer, RTC) | alle Geräte gefunden | Touch 0x15 und IMU 0x6B gefunden, Magnetometer und RTC noch nicht angeschlossen, zusätzlich 0x7E unbekannt | teilweise | Elena Mayer, Annika Neuhauser | 12.11.2026 |
| Polung Akkustecker | Rot (Plus) auf + am Board | war vertauscht, Kontakte getauscht | ja (nach Korrektur) | Elena Mayer, Annika Neuhauser | 17.11.2026 |
| Betrieb nur mit Akku (ohne USB) | Uhr startet und läuft | läuft | ja | Elena Mayer, Annika Neuhauser | 17.11.2026 |
| Akku laden über USB | Ladeschaltung lädt den Akku | | | | |
| Stromverbrauch aktiv | | mA | | | |
| Stromverbrauch Deep Sleep | 0,1 bis 0,5 mA | mA | | | |
| Akkulaufzeit Mischbetrieb | mindestens 24 h | h | | | |

## 10. Probleme und Lösungen

Neue Fehler hier sofort eintragen, der neueste oben.

| Datum | Name | Problem | Ursache | Lösung |
|-------|------|---------|---------|--------|
| | | | | |
| 17.11.2026 | Elena Mayer, Annika Neuhauser | Uhr geht ohne USB aus, obwohl der Akku angesteckt ist | Polung am Akkustecker ab Werk vertauscht (Rot auf Minus) | Kontakte im Molex Stecker getauscht, vorher und nachher mit Multimeter gemessen |
| 17.11.2026 | Elena Mayer, Annika Neuhauser | Upload bricht ab, kein COM Port gefunden | Uhr war nicht richtig per USB verbunden | Datenkabel verwenden, im Geräte Manager unter Anschlüsse auf CH343 COM Port prüfen |
| 17.11.2026 | Elena Mayer, Annika Neuhauser | Commit versehentlich auf dem PR Branch eines Teamkollegen | falscher Branch | mit `git revert` rückgängig gemacht, keine fremden Commits verändert |
| 12.11.2026 | Elena Mayer, Annika Neuhauser | Viele rote Fehler im Code in VS Code | falscher Ordner geöffnet (`SetupCode` statt `SetupCode/Setup`), PlatformIO hatte die Bibliotheken noch nicht geladen | Ordner `Setup` öffnen, einmal bauen |
| 12.11.2026 | Elena Mayer, Annika Neuhauser | Uhr stürzt direkt nach dem Start ab ("PSRAM chip not found") | `memory_type = qio_opi`, das Board hat aber nur 2 MB Quad PSRAM | `memory_type = qio_qspi` |
| 12.11.2026 | Elena Mayer, Annika Neuhauser | Keine Ausgaben im Serial Monitor | `ARDUINO_USB_CDC_ON_BOOT=1` schickt die Ausgabe auf natives USB, der Anschluss läuft aber über den CH343 Chip | `ARDUINO_USB_CDC_ON_BOOT=0` |
| 12.10.2026 | | Repository war mit 1,3 Millionen Zeilen viel zu groß | LVGL und Build Dateien waren mit eingecheckt | LVGL wird jetzt per Skript geladen, nur noch ca. 8.000 Zeilen |
| 11.10.2026 | | Dateien verloren gegangen | | wiederhergestellt |

## 11. Offene Punkte und Quellen

**Nächste Schritte**

| Aufgabe | Zuständig | Bis wann | Erledigt |
|---------|-----------|----------|----------|
| Ziffernblatt auf das echte Board flashen und Display testen | Elena Mayer, Annika Neuhauser | 12.11.2026 | [x] |
| I2C Scan machen und Adressen in der Pinbelegung eintragen | | | [ ] |
| Vibrationsmotor mit Transistor anlöten, GPIO festlegen | | | [ ] |
| Akku anschließen und Polung prüfen | Elena Mayer, Annika Neuhauser | 17.11.2026 | [x] |
| Ladeschaltung und Kill Switch testen | | | [ ] |
| Magnetometer und RTC anschließen, I2C Scan wiederholen | | | [ ] |
| Echten Tiefschlaf mit Aufwachen per Touch einbauen | | | [ ] |
| Grundverbrauch messen | | | [ ] |
| Entscheiden: Arduino oder ESP IDF | | | [ ] |

**Offene Fragen**

* Welcher Chip sitzt auf dem gekauften RTC Modul? Im Pflichtenheft steht DS1307, gekauft wurde ein AZDelivery Modul.
* Welche Kapazität hat der gekaufte innCraft Akku? Geklärt: 350 mAh laut Aufdruck (Modell 702030).
* Welches Gerät antwortet beim I2C Scan auf Adresse 0x7E? Vermutlich nur eine Störung beim Scan, nochmal prüfen.

**Quellen und Datenblätter**

* [Waveshare ESP32 S3 Touch LCD 1.28 Dokumentation](https://docs.waveshare.com/ESP32-S3-Touch-LCD-1.28)
* [LVGL](https://github.com/lvgl/lvgl)
* [LVGL PC Simulator (lv_port_pc_vscode)](https://github.com/lvgl/lv_port_pc_vscode)
* [Projekt Repository](https://github.com/26-27-28-AHIF-SYP/smartwatch)
