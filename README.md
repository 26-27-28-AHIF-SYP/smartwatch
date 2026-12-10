# Modulare Open-Source-Smartwatch

> Entwicklung einer **modularen Smartwatch auf ESP32-S3-Basis** mit eigenständiger Software, rundem Touchdisplay und Open-Hardware-Komponenten.

**Projektbezeichnung:** Entwicklung einer modularen Open-Source-Smartwatch auf ESP32-S3-Basis

## Projektübersicht

Kommerzielle Smartwatches basieren häufig auf geschlossenen Systemen. Dieses Projekt entwickelt eine transparente, erweiterbare Alternative, bei der Software, Hardware und Datenmodelle nachvollziehbar und anpassbar bleiben.

| Bereich | Schwerpunkt |
| :--- | :--- |
| **Hardware** | ESP32-S3, rundes Touchdisplay, Akku, RTC, Bewegungssensor und Magnetometer |
| **Software** | C und C++, LVGL-Benutzeroberfläche, Simulator und Hardware-Treiber |
| **Funktionen** | Ziffernblätter, Menü, Wecker, Timer, Stoppuhr, BLE-Sync, Fitness und Kompass |
| **Ziel** | Funktionsfähiger, dokumentierter und modularer Prototyp |

## Projektziel

Das Ziel ist die Konzeptionierung, der Bau und die vollständige Eigenentwicklung einer Smartwatch-Software.

- **Hardware-Integration:** Aufbau eines funktionsfähigen Prototyps aus Standardmodulen und einem 3D-gedruckten Gehäuse.
- **Software-Eigenentwicklung:** Ergonomische Benutzeroberfläche, einschließlich Darkmode, und eigene C++-Logik.
- **Praktischer Lerneffekt:** Vertiefung in hardwarenahe Programmierung, Bluetooth-Kommunikation, UI-Design und Energiemanagement.

## Leistungsumfang

- **Anzeige:** Digitales und analoges Ziffernblatt mit Uhrzeit, Datum, Akkustand und Touch-Steuerung.
- **Zeitmanagement:** Wecker mit Schlummerfunktion, konfigurierbarer Timer und Stoppuhr mit Rundenzeiten.
- **Konnektivität:** Bluetooth-Verbindung zum Smartphone für Uhrzeit, Wetter und Temperatur. Dafür gibt es eine [iOS Companion App](companion_app/README.md).
- **Sensorik und Fitness:** Schrittzähler, Aktivitätsverlauf und digitaler Kompass.
- **Erweiterung:** Tic-Tac-Toe als Anwendung zur Demonstration der Softwarearchitektur.
- **Optional:** Herzfrequenzmessung und Schlaftracking bei ausreichender Projektzeit.

## Projektphasen

| Phase | Inhalt |
| :---: | :--- |
| **1** | Hardware-Prototyping und Validierung |
| **2** | Software-Fundament und UI-Basis |
| **3** | Wecker, Timer und Stoppuhr |
| **4** | Konnektivität und Basis-Tracking |
| **5** | Sensor-Erweiterung und Anwendungen |
| **6** | Systemintegration, Tests und Abschluss |

## Ressourcen und Budget

Das geplante Budget liegt zwischen **55,00 EUR und 85,00 EUR** pro Prototyp.

| Komponente | Zweck | ca. Preis |
| :--- | :--- | ---: |
| Waveshare ESP32-S3-Touch-LCD-1.28 | Prozessor, Touchdisplay, IMU und Ladeschaltung | 36,00 EUR |
| LiPo-Akku, 3,7 V, ca. 350 mAh | Stromversorgung | 3,90 EUR |
| Magnetometer-Modul | QMC5883L oder LIS3MDL | 12,80 EUR |
| Seeed Grove RTC, DS1307 | Echtzeituhr | 8,20 EUR |
| Vibrationsmotor | Haptische Signale | 3,20 EUR |
| Gehäuse, Armband und Kleinteile | Mechanischer Aufbau und Verbindungsteile | 10,00 EUR bis 18,00 EUR |

## Risikoanalyse

| Risiko | Gegenmaßnahme |
| :--- | :--- |
| **Höherer Aufwand für Bluetooth** | Frühzeitige Nutzung bewährter Open-Source-Bibliotheken und Schnittstellen |
| **Unzureichende Akkulaufzeit** | Display-Timeout, Tiefschlaf und gezielte Energieoptimierung ab Phase 2 |
| **Lieferverzögerungen oder Defekte** | Kernkomponenten früh bestellen und Einzeltests strukturiert durchführen |

## SWOT

| Stärken | Schwächen |
| :--- | :--- |
| Volle Kontrolle über eine offene Software | Hoher Entwicklungsaufwand, besonders bei Bluetooth und Energiemanagement |
| Hoher Lernwert durch Hardware, C++ und 3D-Druck | Begrenzte Ressourcen des ESP32-S3 |
| Günstiger und individuell erweiterbarer Prototyp | Gehäuse und Montage erfolgen manuell |

| Chancen | Risiken |
| :--- | :--- |
| Modulare Wearables und aktive Open-Source-Community | Akkulaufzeit bleibt hardwareabhängig |
| Individuelle Anpassbarkeit | Technische Hürden bei BLE und Sensorintegration |
| Portfolio- und Abschlussprojekt | Lieferprobleme und defekte Komponenten |
