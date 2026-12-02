# Pflichtenheft Smartwatch

> Verbindliches Anforderungsdokument für Funktionen, Qualität, Architektur und Mengengerüst der Smartwatch.

## Inhaltsverzeichnis

- [1. Ausgangslage](#1-ausgangslage)
    - [1.1 Ist-Situation](#11-ist-situation)
    - [1.2 Verbesserungspotenziale](#12-verbesserungspotenziale)

- [2. Zielsetzung](#2-zielsetzung)
    - [2.1 Hardware](#21-hardware)
    - [2.2 Uhrzeit und Anzeige](#22-uhrzeit-und-anzeige)
    - [2.3 Menüsystem](#23-menüsystem)
    - [2.4 Zeit-Funktionen](#24-zeit-funktionen)
    - [2.5 Verbindung mit dem Handy](#25-verbindung-mit-dem-handy)
    - [2.6 Fitness und Sensoren](#26-fitness-und-sensoren)
    - [2.7 Spiel](#27-spiel)

- [3. Funktionale Anforderungen](#3-funktionale-anforderungen)
    - [3.1 Ziffernblatt & Menüsteuerung](#31-ziffernblatt--menüsteuerung)
    - [3.2 Zeit-Funktionen (Wecker, Timer, Stoppuhr)](#32-zeit-funktionen-wecker-timer-stoppuhr)
    - [3.3 Handy-Verbindung & Sync](#33-handy-verbindung--sync)
    - [3.4 Fitness-Tracking & Kompass](#34-fitness-tracking--kompass)
    - [3.5 Spiel (Tic Tac Toe)](#35-spiel-tic-tac-toe)

- [4. Nicht-funktionale Anforderungen](#4-nicht-funktionale-anforderungen)
- [5. Mengengerüst](#5-mengengerüst)
    - [5.1 Speicherbedarf (Flash & RAM)](#51-speicherbedarf-flash--ram)
    - [5.2 Datenmenge für Tracking](#52-datenmenge-für-tracking)
    - [5.3 Energieverbrauch & Akkulaufzeit](#53-energieverbrauch--akkulaufzeit)
- [6. Systemarchitektur](#6-systemarchitektur)
    - [6.1 Hardware-Aufbau (Deployment)](#61-hardware-aufbau-deployment)
    - [6.2 Software-Architektur & Datenmodell](#62-software-architektur--datenmodell)

- [Hardware-Komponenten](#hardware-komponenten)
- [Software-Architektur](#software-architektur)

---

## 1. Ausgangslage

#### 1.1. Ist-Situation

Kommerzielle Smartwatches sind in der Regel geschlossene Systeme. Man kann weder einsehen noch ändern, wie ihre Software im Hintergrund funktioniert. Zudem sind die Funktionen oft starr: Viele Features, die bei gekauften Uhren vorhanden sind, nutzt man nie, während andere, persönlich wichtige Funktionen fehlen. Die Hardware ist zudem oft teuer und nicht für eigene Erweiterungen gedacht.

#### 1.2. Verbesserungspotenziale

- **Open Source & Transparenz**
  Eigene Software bedeutet volle Kontrolle. Man kann genau das implementieren, was man selbst benötigt, und versteht, wie die Hardware angesprochen wird.
- **Kosten & Hardware**
  Die Basis-Hardware (z.B. ein ESP32-S3-Board mit rundem Touchdisplay) ist mit rund 30 Euro sehr günstig und offen für Erweiterungen.
- **Lerneffekt**
  Durch das Projekt wird hardwarenahe Programmierung, Bluetooth-Kommunikation und das Gestalten von Benutzeroberflächen (UI) auf einem Mikrocontroller erlernt.


  ## 2. Zielsetzung

<!-- BILD: Hier würde eine Mindmap der Smartwatch-Funktionen passen -->

#### 2.1. Hardware

Die Uhr wird aus einem ESP32-S3-Board mit rundem Touchdisplay, Akku, Vibrationsmotor und Magnetometer aufgebaut. Alles wird in ein selbst entworfenes, 3D-gedrucktes Gehäuse mit Armband eingebaut. Die Uhr soll mit einer Akkuladung mindestens einen Tag durchhalten.

#### 2.2. Uhrzeit und Anzeige

Im Mittelpunkt steht das Ziffernblatt. Es zeigt Uhrzeit, Datum und Akkustand an. Es gibt mehrere Ziffernblätter (digital und analog), zwischen denen man wählen kann. Ein Darkmode wechselt von einem hellen Standard-modus auf einen dunklen Modus.

#### 2.3. Menüsystem

Über ein Menü mit Symbolen erreicht man alle Funktionen. Bedient wird per Wischen und Tippen auf dem Touchdisplay.

#### 2.4. Zeit-Funktionen

Wecker mit mehreren Weckzeiten und Schlummerfunktion. Timer mit einstellbarer Dauer und Stoppuhr mit Rundenzeiten.

#### 2.5. Verbindung mit dem Handy

Die Uhr verbindet sich per Bluetooth mit dem Handy und zeigt an, ob sie verbunden ist. Vom Handy bekommt sie die genaue Uhrzeit sowie Wetter und Temperatur.

#### 2.6. Fitness und Sensoren

Ein Schrittzähler zählt die täglichen Schritte. Beim Tracking werden Schritte, Distanz und aktive Minuten über mehrere Tage aufgezeichnet. Ein Kompass zeigt die Himmelsrichtungen an.

#### 2.7. Spiel

Implementierung eines einfachen Spiels (Tic Tac Toe) zur Unterhaltung.


## 3. Funktionale Anforderungen 

Die Smartwatch agiert als eigenständiges Gerät mit einer optionalen Companion-App (oder generischen BLE-Verbindung) auf dem Handy.

<!-- BILD: Hier würde ein Use-Case-Diagramm (UCD) der Smartwatch-Funktionen passen -->

### 3.1 Ziffernblatt & Menüsteuerung

User: wearer (Träger)

Auf dem Hauptbildschirm wird das aktive Ziffernblatt (Uhrzeit, Datum, Akku) angezeigt.
Durch Wischen nach links/rechts oder Tippen auf das Display wird das Menü aufgerufen.
Der Nutzer kann zwischen verschiedenen Ziffernblättern (digital/analog) und Lightmode & Darkmode wechseln.

### 3.2 Zeit-Funktionen (Wecker, Timer, Stoppuhr)

User: wearer

Im Menü gibt es eigene Unterpunkte für Wecker, Timer und Stoppuhr.
Der Nutzer kann mehrere Weckzeiten einstellen und die Schlummerfunktion (Snooze) nutzen.
Der Vibrationsmotor triggert bei Ablauf eines Timers oder Weckers.
Die Stoppuhr unterstützt das Speichern von Rundenzeiten.

### 3.3 Handy-Verbindung & Sync

User: wearer / companion app

Die Uhr sucht automatisch nach dem gekoppelten Handy (BLE).
Der Verbindungsstatus wird auf dem Ziffernblatt angezeigt.
Bei erfolgreicher Verbindung werden Uhrzeit (via RTC/Handy), Wetter und Temperatur synchronisiert und auf dem Display angezeigt.

### 3.4 Fitness-Tracking & Kompass

User: wearer

Der Bewegungssensor (QMI8658) wird kontinuierlich (im energiesparenden Intervall) ausgelesen, um Schritte zu zählen.
Die Daten (Schritte, Distanz, aktive Minuten) werden im internen Speicher über mehrere Tage hinweg aufgezeichnet.
Das Magnetometer-Modul wird ausgelesen, um die Himmelsrichtung auf einem Kompass-UI anzuzeigen.

### 3.5 Spiel (Tic Tac Toe)

User: wearer

Ein Menüpunkt startet das Tic Tac Toe Spiel.
Die Eingabe erfolgt über das Touchdisplay.
Das Spiel wird gegen einen einfachen KI-Gegner oder lokal (wenn später erweitert) gespielt.


## 4. Nicht-funktionale Anforderungen

- **Akkulaufzeit:** Die Uhr muss mit einer 350 mAh Ladung mindestens 24 Stunden im normalen Mixed-Use-Betrieb überstehen.
- **Energiesparen:** Das System muss in den Deep-Sleep-Modus wechseln, wenn das Display aus ist. Der Stromverbrauch im Sleep-Modus muss im Mikroampere-Bereich liegen.
- **UI-Performance:** Touch-Inputs müssen ohne merkliche Latenz (< 100ms) verarbeitet werden.
- **Ergonomie:** Das 3D-gedruckte Gehäuse und das Armband (20/22 mm) müssen angenehm am Handgelenk sitzen und alltagstauglich sein.
- **Zuverlässigkeit:** Die RTC (DS1307) muss die Zeit auch im Deep-Sleep oder bei kurzer Trennung vom Akku korrekt halten.


## 5. Mengengerüst

### 5.1 Speicherbedarf (Flash & RAM)

- **Firmware & Code:** ca. 1,5 - 2 MB (ESP-IDF/Arduino, BLE-Stack, Sensor-Treiber)
- **UI-Assets (LVGL):** ca. 1 - 2 MB (Bilder für Ziffernblätter, Icons, Schriften)
- **Gesamt Flash:** ca. 3 - 4 MB (Das Waveshare Board bietet ausreichend Flash, z.B. 8MB oder 16MB)
- **RAM:** LVGL und BLE-Stack benötigen ca. 100-150 KB RAM dynamisch.

### 5.2 Datenmenge für Tracking

- **Schrittdaten:** ca. 20 Bytes pro Tag (Datum, Schritte, Distanz, aktive Minuten).
- **Speicherung:** Bei 30 Tagen Historie = ca. 600 Bytes.
- **Gesamt:** Vernachlässigbar klein, wird im EEPROM / internen Flash (mit Wear-Leveling) gespeichert.

### 5.3 Energieverbrauch & Akkulaufzeit

- **Aktiver Modus (Display an, Sensoren lesen):** ca. 60 - 100 mA
- **Display aus / Idle:** ca. 10 - 20 mA
- **Deep Sleep (nur RTC & Interrupts):** ca. 0,1 - 0,5 mA
- **Rechnung:** Bei 350 mAh Akku und einem Mix aus 10% aktiver Zeit und 90% Sleep/Idle ist eine Laufzeit von > 24 Stunden realistisch.


## 6. Systemarchitektur

### 6.1 Hardware-Aufbau (Deployment)

<!-- BILD: Hier würde ein Hardware-Blockschaltbild / Deployment Diagram passen, das den ESP32-S3, das Display, den Akku, den Vibrationsmotor, das Magnetometer und die RTC mit ihren Verbindungen (I2C, SPI, GPIO) zeigt. -->

Die Hardware besteht aus dem zentralen ESP32-S3. 
- **I2C-Bus:** QMI8658 (IMU), QMC5883L (Magnetometer), DS1307 (RTC).
- **SPI-Bus:** Waveshare LCD (Display & Touch).
- **GPIO:** Vibrationsmotor (PWM/Transistor), Akku-Lade-Status-Pins.

### 6.2 Software-Architektur & Datenmodell

<!-- BILD: Hier würde ein Klassendiagramm oder eine Software-Architektur-Grafik passen (z.B. FreeRTOS Tasks, LVGL UI Layer, Sensor-Abstraktion, BLE-Stack). -->

- **OS:** FreeRTOS (Task für UI, Task für Sensorik, Task für BLE).
- **UI Framework:** LVGL (Light and Versatile Graphics Library) für das runde Display.
- **Datenmodell (Structs):** 
  - `WatchSettings` (Darkmode, aktives Ziffernblatt, Helligkeit)
  - `AlarmConfig` (Zeit, Wiederholung, aktiv)
  - `FitnessData` (Tageswerte für Schritte, Distanz)
  - `BLEPayload` (Struktur für Wetter, Zeit-Sync vom Handy)

---

## Hardware-Komponenten

| Komponente | Zweck | ca. Preis |
| :--- | :--- | :--- |
| Waveshare ESP32-S3-Touch-LCD-1.28 | Prozessor mit WLAN und Bluetooth, rundes 1,28"-Touchdisplay (240×240), Bewegungssensor QMI8658, Akku-Ladeschaltung | 36,00 € |
| LiPo-Akku 3,7 V, ca. 350 mAh, MX1.25-Stecker | Stromversorgung | 3,90 € |
| Vibrationsmotor 10 mm (Münztyp) | Vibration bei Wecker, Timer, Nachrichten | 3,20 € |
| Magnetometer-Modul (QMC5883L oder LIS3MDL) | Kompass, da der Bewegungssensor kein Magnetfeld misst | 12,80 € |
| 3D-gedrucktes Gehäuse und Armband (20/22 mm) | Tragen am Handgelenk | – |
| Seeed Grove RealTimeClock / RTC (DS1307) | Für die Uhrzeit | 8,20 € |
| Kleinteile (Litze, Stecker) und Versand | Verbindungen | 10,00–18,00 € |

**Gesamtpreis geschätzt: ca. 74,10 € – 82,10 €** (zzgl. 3D-Druck Material)

---

## Software-Architektur

Die Software wird komplett selbst in C/C++ (unter Verwendung von Arduino-Framework oder ESP-IDF) entwickelt. 

- **UI-Layer:** LVGL wird genutzt, um die runden Ziffernblätter, Menüs und das Tic-Tac-Toe-Spiel zu rendern. Touch-Events werden über den integrierten Controller des Displays abgegriffen.
- **Sensor-Layer:** Treiber für I2C-Sensoren (IMU, Magnetometer, RTC). Der IMU wird im Interrupt- oder Polling-Modus für die Schritterkennung (Pedometer-Algorithmus) ausgelesen.
- **Power-Management:** Implementierung von Deep-Sleep-Strategien. Das Display wird abgeschaltet, der ESP32 geht in den Light- oder Deep-Sleep und wird durch den Touch-Interrupt oder einen RTC-Alarm (DS1307) wieder geweckt.
- **Konnektivität:** BLE (Bluetooth Low Energy) Stack. Die Uhr agiert als BLE-Peripheral. Ein Companion-Script oder eine App auf dem Handy (z.B. über Gadgetbridge oder eine Custom-App) sendet als BLE-Central die Uhrzeit und Wetterdaten.

---

## Erweiterungsmöglichkeiten (Zukunftsausblick)

Falls die Kernfunktionen erfolgreich umgesetzt werden und noch Zeit im Projektplan bleibt, sind folgende Erweiterungen geplant oder denkbar:

### Hardware-Erweiterungen
- **Herzfrequenzsensor:** Anbindung eines optischen PPG-Sensors (z.B. MAX30102 via I2C) zur Pulsmessung in Ruhe und bei Aktivität.
- **Schlaftracking:** Kombination aus Bewegungssensor (IMU) und Herzfrequenz zur Analyse der Schlafqualität, Schlafphasen und des allgemeinen Schlafrythmus (auch mit Tiefschlafsmessung beim Weckereinbaubar) .
- **Physische Tasten:** Ergänzung von 1-3 Hardware-Buttons als Fallback oder für Schnellaktionen (z.B. Wecker stummschalten, Taschenlampe), da Touchscreens bei Schweiß oder Nässe am Handgelenk schwerer bedienbar sind.
- **NFC-Modul:** Anbindung eines NFC-Readers (z.B. PN532) für einfache Zugangskontrollen, das Auslesen von Tags oder Bezahlfunktionen (in späteren Ausbaustufen).

### Software- & Feature-Erweiterungen
- **Erweiterte Spiele:** Neben *Tic Tac Toe* weitere kleine Spiele wie *Snake*, *Pong* oder *2048*, die über das Touchdisplay oder (falls vorhanden) physische Buttons gesteuert werden.
- **Smartphone-Benachrichtigungen:** Weiterleitung von Anrufen, SMS oder App-Nachrichten vom Handy auf die Uhr via Bluetooth (BLE).
- **Custom Watchfaces:** Möglichkeit, eigene Ziffernblätter (Bilder/Assets) über die Bluetooth-Verbindung vom Handy auf die Uhr zu laden und zu speichern.
- **Smart-Home-Steuerung:** Einfaches Schalten von kompatiblen Geräten (z.B. via BLE oder WiFi-Relay) direkt vom Handgelenk aus.

### Konnektivität & Datenanalyse
- **GPS / Route-Tracking:** Kopplung mit dem GPS des Smartphones, um Lauf- oder Radstrecken aufzuzeichnen und auf der Uhr anzuzeigen.
- **Cloud-Sync / Dashboard:** Export der Fitness- und Schlafdaten an ein lokales Web-Dashboard oder eine Datenbank, um Langzeitverläufe detaillierter und auf einem größeren Bildschirm auswerten zu können.
- **OTA-Updates (Over-The-Air):** Implementierung einer Funktion, um die Firmware der Smartwatch drahtlos über WLAN oder Bluetooth zu aktualisieren, ohne die Uhr öffnen oder per Kabel anschließen zu müssen.

> Contributors: Victor Ehrenmüller-Jensen, Paul Stolz, Elena Mayer, Annika Neuhauser