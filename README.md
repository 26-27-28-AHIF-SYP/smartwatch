# PROJEKTANTRAG
Projektbezeichnung: Entwicklung einer modularen Open-Source-Smartwatch auf ESP32-S3-Basis
 
---

## 1. Ausgangssituation und Problemstellung
Kommerzielle Smartwatches dominieren den Markt, basieren jedoch fast ausnahmslos auf geschlossenen Systemen. Für Anwender und Entwickler ist es dadurch unmöglich, die Funktionsweise der Software einzusehen, sie datenschutzkonform anzupassen oder zu modifizieren. Zudem führen vordefinierte Funktionsumfänge oft dazu, dass ungenutzte Features Ressourcen verbrauchen, während individuell gewünschte Funktionen fehlen. Gleichzeitig bietet der Markt mittlerweile kostengünstige und leistungsfähige Open-Hardware-Komponenten, die eine maßgeschneiderte Alternative ermöglichen.

---

## 2. Projektziel
Das Ziel dieses Projekts ist die Konzeptionierung, der Bau und die vollständige Eigenentwicklung der Software für eine Smartwatch. Durch die Kombination aus einem ESP32-S3-Mikrocontroller und einem maßgeschneiderten Betriebssystem wird ein transparentes, erweiterbares System geschaffen.

Wesentliche Projektziele:
- **Hardware-Integration:** Aufbau eines funktionalen Prototyps aus Standardmodulen (Touchdisplay, Bewegungssensor, Magnetometer, RTC) in einem maßgefertigten, 3D-gedruckten Gehäuse.
- **Software-Eigenentwicklung:** Programmierung einer ergonomischen Benutzeroberfläche (inklusive Darkmode) sowie der zugrundeliegenden Logik in C++.
- **Praktischer Lerneffekt:** Vertiefung von Kompetenzen in der hardwarenahen Programmierung, der Bluetooth-Kommunikation, dem UI-Design und dem Energiemanagement von Wearables.

---

## 3. Leistungsumfang (Funktionale Anforderungen)
Das finale System soll folgende Kernfunktionen abbilden:
- **Anzeige:** Digitales und analoges Ziffernblatt zur Darstellung von Uhrzeit, Datum und Akkustand mit optionalem Darkmode sowie Touch-Gestensteuerung.
- **Zeitmanagement:** Integrierter Wecker mit Schlummerfunktion, konfigurierbarer Timer und eine Stoppuhr mit Rundenzeitmessung.
- **Konnektivität:** Bluetooth-Verbindung zum Smartphone zur Synchronisierung der Echtzeit sowie zum Abrufen von Wetterdaten.
- **Sensorik & Fitness:** Schrittzähler mit mehrtägiger Aktivitätsaufzeichnung (Distanz, aktive Minuten) sowie eine digitale Kompassfunktion.
- **Erweiterung:** Implementierung eines Tic-Tac-Toe-Spiels zur Demonstration der Anwendungsarchitektur. 
- **Optional bei Zeitüberschuss:** Integration von Herzfrequenzmessung und Schlaftracking.

---

## 4. Projektphasen und Meilensteinplanung
Das Projekt gliedert sich in sechs aufeinander aufbauende Phasen:

- **Phase 1: Hardware-Prototyping & Validierung**
  * Komponentenbeschaffung und Einzeltests der Sensoren.
  * Integration des LiPo-Akkus inklusive Prüfung der Ladeschaltung und Lötarbeiten am Vibrationsmotor.
  * Erste messtechnische Ermittlung des Basis-Stromverbrauchs.
- **Phase 2: Software-Fundament & UI-Basis**
  * Aufsetzen der Entwicklungsumgebung sowie Ansteuerung von Display.
  * Implementierung der grundlegenden GUI (Ziffernblätter, Menüstruktur).
  * Entwicklung von Energiesparmechanismen (Deep-Sleep-Modi).
- **Phase 3: Implementierung der Zeitfunktionen**
  * Softwareseitige Logik für Wecker, Timer und Stoppuhr unter Nutzung der RTC.
- **Phase 4: Konnektivität & Basis-Tracking**
  * Aufbau des Bluetooth-Stacks und Kopplung mit dem Smartphone.
  * Datenparser für Wetterdaten und Implementierung des Schrittzähler-Algorithmus.
- **Phase 5: Sensor-Erweiterung & Applikation**
  * Anbindung des Magnetometers und Kalibrierung des digitalen Kompasses.
  * Programmierung des Aktivitätsverlaufs und der Spiele-Applikation.
- **Phase 6: Systemintegration & Abschluss**
  * CAD-Konstruktion und 3D-Druck des Gehäuses sowie finale Montage aller Komponenten.
  * Durchführung von Langzeittests zur Validierung der Akkulaufzeit (Ziel: > 24 Stunden).
  * Fehlerbehebung, Projektdokumentation und Erstellung der Abschlusspräsentation.

---

## 5. Ressourcen- und Budgetplanung
Für das Projekt wird mit Gesamtkosten zwischen 55,00 € und 85,00 € pro Prototyp kalkuliert. Die Hardwarekosten setzen sich wie folgt zusammen:

- Waveshare ESP32-S3-Touch-LCD-1.28 (inkl. QMI8658 & Ladeschaltung): ca. 36,00 €
- LiPo-Akku (3,7 V, ~350 mAh, MX1.25): ca. 3,90 €
- Magnetometer-Modul (QMC5883L / LIS3MDL): ca. 12,80 €
- Seeed Grove RealTimeClock (DS1307): ca. 8,20 €
- Vibrationsmotor (10 mm Münztyp): ca. 3,20 €
- Gehäusematerial (3D-Druckfilament) & Armband: (vorhanden / intern)
- Kleinteile & Logistik (Litze, Stecker, Versand): ca. 10,00 € – 18,00 €

---

## 6. Risikoanalyse und Gegenmaßnahmen

- **Risiko 1:** Höherer Softwareaufwand bei der Bluetooth-Kopplung.
  * *Gegenmaßnahme:* Frühzeitige Nutzung bewährter Open-Source-Bibliotheken und Schnittstellen (z. B. Gadgetbridge) als Referenz.
- **Risiko 2:** Unzureichende Akkulaufzeit für den Alltagsbetrieb.
  * *Gegenmaßnahme:* Priorisierung von Software-Optimierungen (Display-Timeout, Deaktivierung ungenutzter Peripherie im Tiefschlaf) ab Phase 2.
- **Risiko 3:** Lieferverzögerungen oder Defekte bei Hardware-Komponenten.
  * *Gegenmaßnahme:* Unverzügliche Bestellung aller Kernkomponenten direkt nach der Projektgenehmigung sowie Durchführung strukturierter Einzeltests.

---

## 7. SWOT-Analyse

### Stärken (Strengths)
- Vollständige Eigenentwicklung und volle Kontrolle über die Software (Open Source).
- Hoher Lerneffekt durch die Kombination aus Hardware-Auswahl, C++-Programmierung und 3D-Druck.
- Günstigerer Prototypen-Preis im Vergleich zu kommerziellen Smartwatches.

### Schwächen (Weaknesses)
- Höherer Entwicklungs- und Zeitaufwand bei der Programmierung (insbesondere bei Bluetooth und Energiesparmodi).
- Begrenzte Ressourcen des ESP32-S3 im Vergleich zu kommerziellen High-End-Chips.
- Keine professionelle Massenfertigung (Gehäuse und Montage erfolgen in Eigenregie).

### Chancen (Opportunities)
- Große Community- und Open-Source-Begeisterung für modulare Wearables (z. B. Kompatibilität mit bestehenden Projekten wie Gadgetbridge).
- Individuelle Anpassbarkeit und Erweiterbarkeit der Funktionen nach eigenen Wünschen.
- Wertvolles Vorzeige-Projekt für das Portfolio oder die Abschlussprüfung.

### Risiken (Threats)
- Unzureichende Akkulaufzeit im Alltagsbetrieb trotz Optimierungen.
- Technische Hürden und Komplikationen bei der Bluetooth-Kopplung mit dem Smartphone.
- Lieferverzögerungen oder Defekte bei den bestellten Hardware-Komponenten.