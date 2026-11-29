# Hardware & Firmware – Modulare ESP32-S3 Smartwatch

> Diese Dokumentation beschreibt die Hardwareschnittstellen und die firmwareseitige Systemstruktur des Smartwatch-Prototyps.

Dieses Verzeichnis enthält den gesamten Quellcode und die hardwarenahe Firmware für die Open-Source-Smartwatch auf Basis des **Waveshare ESP32-S3-Touch-LCD-1.28**.

## Überblick
Ziel der Software ist ein transparentes, ressourcenschonendes und modular aufgebautes Betriebssystem in **C++**, das ohne geschlossene Drittanbieter-Ökosysteme auskommt.

## Hardware-Plattform
- **Mikrocontroller & Display:** Waveshare ESP32-S3-Touch-LCD-1.28 (inkl. integriertem QMI8658 IMU-Sensor & LiPo-Ladeschaltung)
- **Kompass / Magnetometer:** QMC5883L / LIS3MDL
- **Echtzeituhr (RTC):** Seeed Grove DS1307
- **Haptik & Stromversorgung:** 10 mm Vibrationsmotor (Münztyp), 3,7 V LiPo-Akku (~350 mAh, MX1.25)

## Implementierte Funktionen
- **UI & Anzeige:** Digitales und analoges Ziffernblatt, Akkustand, Darkmode sowie Touch-Gestensteuerung
- **Zeitmanagement:** Wecker (mit Schlummerfunktion), konfigurierbarer Timer und Stoppuhr mit Rundenzeiten (gestützt durch die externe RTC)
- **Sensorik & Fitness:** Schrittzähler mit mehrtägiger Aktivitätsaufzeichnung (Distanz, aktive Minuten) sowie digitaler Kompass
- **Konnektivität:** Bluetooth-Verbindung zum Smartphone zur Zeitsynchronisation und zum Abruf von Wetterdaten
- **Energiemanagement:** Display-Timeouts und Deep-Sleep-Modi für eine Akkulaufzeit von > 24 Stunden
