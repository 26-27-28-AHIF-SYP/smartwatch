# Pflichtenheft Smartwatch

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

