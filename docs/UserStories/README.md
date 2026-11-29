# User Stories Smartwatch

> Jede User Story ist aus den Anforderungen des Pflichtenhefts abgeleitet und enthält konkrete Akzeptanzkriterien.

Grundlage ist `resources/Pflichtenheft/pflichtenheft.md`. Jede Story nennt die Abschnitte des Pflichtenhefts, aus denen sie abgeleitet ist.

| Rolle | Beschreibung |
| :--- | :--- |
| **Träger** | Person, die die Uhr trägt und bedient |
| **Companion App** | App oder Script auf dem Handy, das per BLE Uhrzeit und Wetter sendet |

## Ziffernblatt und Bedienung

### User Story 1: Ziffernblatt anzeigen

**Als** Träger
**möchte ich** auf dem Hauptbildschirm Uhrzeit, Datum und Akkustand sehen,
**damit** ich die wichtigsten Informationen mit einem Blick ablesen kann.

Referenz: Pflichtenheft 2.2 und 3.1

#### Akzeptanzkriterien

* [ ] Der Hauptbildschirm zeigt das aktive Ziffernblatt mit Uhrzeit, Datum und Akkustand.
* [ ] Es gibt ein digitales und ein analoges Ziffernblatt.
* [ ] Das analoge Ziffernblatt zeigt die Uhrzeit mit sich bewegenden Zeigern.
* [ ] Der Träger kann zwischen digitalem und analogem Ziffernblatt wechseln.
* [ ] Das gewählte Ziffernblatt bleibt aktiv, bis der Träger es wieder ändert.

### User Story 2: Lightmode und Darkmode

**Als** Träger
**möchte ich** zwischen einem hellen und einem dunklen Anzeigemodus wechseln,
**damit** ich die Anzeige an die Umgebung und meine Vorlieben anpassen kann.

Referenz: Pflichtenheft 2.2 und 3.1

#### Akzeptanzkriterien

* [ ] Standardmäßig ist der Lightmode aktiv.
* [ ] Der Träger kann zwischen Lightmode und Darkmode wechseln.
* [ ] Der gewählte Modus gilt für alle Ziffernblätter und Menübildschirme.
* [ ] Texte und Symbole bleiben in beiden Modi gut lesbar.

### User Story 3: Menü und Touchbedienung

**Als** Träger
**möchte ich** über ein Menü mit Symbolen alle Funktionen per Wischen und Tippen erreichen,
**damit** ich die Uhr ohne Tasten bedienen kann.

Referenz: Pflichtenheft 2.3, 3.1 und 4 (UI Performance)

#### Akzeptanzkriterien

* [ ] Wischen nach links oder rechts oder Tippen auf das Ziffernblatt öffnet das Menü.
* [ ] Das Menü zeigt für jede Funktion ein eigenes Symbol (Wecker, Timer, Stoppuhr, Fitness, Kompass, Spiel, Einstellungen).
* [ ] Tippen auf ein Symbol öffnet genau die zugehörige Funktion.
* [ ] Aus jeder Funktion kommt der Träger zurück zum Ziffernblatt.
* [ ] Touch Eingaben werden in weniger als 100 ms verarbeitet.

## Zeitfunktionen

### User Story 4: Wecker

**Als** Träger
**möchte ich** mehrere Weckzeiten einstellen und eine Schlummerfunktion nutzen,
**damit** ich zu verschiedenen Zeiten zuverlässig geweckt oder erinnert werde.

Referenz: Pflichtenheft 2.4 und 3.2

#### Akzeptanzkriterien

* [ ] Der Wecker hat einen eigenen Menüpunkt.
* [ ] Der Träger kann mehrere Weckzeiten anlegen.
* [ ] Jede Weckzeit kann einzeln aktiviert und deaktiviert werden.
* [ ] Bei Erreichen einer aktiven Weckzeit vibriert die Uhr.
* [ ] Der Träger kann den Alarm beenden oder die Schlummerfunktion auslösen.
* [ ] Nach Ablauf der Schlummerzeit wird der Alarm erneut ausgelöst.

### User Story 5: Timer

**Als** Träger
**möchte ich** einen Timer mit einstellbarer Dauer starten,
**damit** ich nach Ablauf einer bestimmten Zeit benachrichtigt werde.

Referenz: Pflichtenheft 2.4 und 3.2

#### Akzeptanzkriterien

* [ ] Der Timer hat einen eigenen Menüpunkt.
* [ ] Der Träger kann die Dauer einstellen.
* [ ] Der Timer kann gestartet, angehalten und zurückgesetzt werden.
* [ ] Die verbleibende Zeit wird während des Laufs angezeigt.
* [ ] Bei Ablauf vibriert die Uhr.

### User Story 6: Stoppuhr

**Als** Träger
**möchte ich** eine Stoppuhr mit Rundenzeiten nutzen,
**damit** ich Zeitintervalle messen und vergleichen kann.

Referenz: Pflichtenheft 2.4 und 3.2

#### Akzeptanzkriterien

* [ ] Die Stoppuhr hat einen eigenen Menüpunkt.
* [ ] Die Stoppuhr kann gestartet, angehalten und zurückgesetzt werden.
* [ ] Während die Stoppuhr läuft, kann der Träger eine Rundenzeit speichern.
* [ ] Die gespeicherten Rundenzeiten werden angezeigt.

## Verbindung mit dem Handy

### User Story 7: Bluetoothverbindung und Verbindungsstatus

**Als** Träger
**möchte ich** dass sich die Uhr per BLE automatisch mit meinem gekoppelten Handy verbindet und den Status anzeigt,
**damit** ich weiß, ob Daten vom Handy aktuell sind.

Referenz: Pflichtenheft 2.5, 3.3 und Software Architektur (Konnektivität)

#### Akzeptanzkriterien

* [ ] Die Uhr kann mit einem Handy gekoppelt werden. Die Uhr ist dabei das BLE Peripheral.
* [ ] Die Uhr sucht automatisch nach dem gekoppelten Handy.
* [ ] Der Verbindungsstatus (verbunden oder nicht verbunden) wird auf dem Ziffernblatt angezeigt.
* [ ] Bei Verbindungsabbruch wechselt die Anzeige auf nicht verbunden.

### User Story 8: Uhrzeit, Wetter und Temperatur synchronisieren

**Als** Träger
**möchte ich** dass die Uhr vom Handy die genaue Uhrzeit sowie Wetter und Temperatur erhält,
**damit** die Uhrzeit stimmt und ich das Wetter an der Uhr ablesen kann.

Referenz: Pflichtenheft 2.5, 3.3 und 4 (Zuverlässigkeit)

#### Akzeptanzkriterien

* [ ] Bei bestehender Verbindung sendet die Companion App Uhrzeit, Wetter und Temperatur an die Uhr.
* [ ] Die empfangene Uhrzeit wird übernommen und in der RTC gespeichert.
* [ ] Wetter und Temperatur werden auf dem Display angezeigt.
* [ ] Ohne Verbindung läuft die Uhrzeit über die RTC korrekt weiter.

## Fitness und Sensoren

### User Story 9: Schrittzähler

**Als** Träger
**möchte ich** dass die Uhr meine täglichen Schritte zählt,
**damit** ich meine körperliche Aktivität verfolgen kann.

Referenz: Pflichtenheft 2.6 und 3.4

#### Akzeptanzkriterien

* [ ] Der Bewegungssensor wird in einem energiesparenden Intervall ausgelesen und Schritte werden erkannt.
* [ ] Die Schritte des aktuellen Tages werden angezeigt.
* [ ] Zusätzlich werden Distanz und aktive Minuten des aktuellen Tages angezeigt.
* [ ] Mit jedem neuen Tag beginnt die Tageszählung neu.

### User Story 10: Aktivitätsverlauf

**Als** Träger
**möchte ich** meine Aktivität der letzten Tage ansehen,
**damit** ich meine Entwicklung über mehrere Tage vergleichen kann.

Referenz: Pflichtenheft 2.6, 3.4 und 5.2

#### Akzeptanzkriterien

* [ ] Schritte, Distanz und aktive Minuten werden pro Tag im internen Speicher abgelegt.
* [ ] Die Daten bleiben über mehrere Tage erhalten; die genaue Aufbewahrungsdauer ist noch festzulegen.
* [ ] Der Träger kann die gespeicherten Tageswerte als Verlauf ansehen.

### User Story 11: Kompass

**Als** Träger
**möchte ich** einen Kompass auf der Uhr sehen,
**damit** ich mich in der Umgebung orientieren kann.

Referenz: Pflichtenheft 2.6 und 3.4

#### Akzeptanzkriterien

* [ ] Der Kompass hat einen eigenen Menüpunkt.
* [ ] Der Kompass zeigt die Himmelsrichtungen auf Basis des Magnetometers an.
* [ ] Wird die Uhr gedreht, passt sich die Anzeige an die neue Ausrichtung an.

## Spiel

### User Story 12: Tic Tac Toe

**Als** Träger
**möchte ich** Tic Tac Toe gegen einen einfachen Computergegner spielen,
**damit** ich mir zwischendurch die Zeit vertreiben kann.

Referenz: Pflichtenheft 2.7 und 3.5

#### Akzeptanzkriterien

* [ ] Ein Menüpunkt startet das Spiel.
* [ ] Das Spielfeld (3 mal 3 Felder) wird angezeigt und per Touch bedient.
* [ ] Nach einem gültigen Zug des Trägers macht der Computergegner einen gültigen Zug, sofern das Spiel noch nicht beendet ist.
* [ ] Sieg, Niederlage und Unentschieden werden erkannt und angezeigt.
* [ ] Der Träger kann ein neues Spiel starten.

## Offene Punkte

1. **Aktive Minuten im Datenmodell:** Pflichtenheft 2.6 und 3.4 verlangen aktive Minuten, das Struct `FitnessData` in 6.2 enthält aber nur Schritte und Distanz. User Story 9 und 10 folgen 2.6 und 3.4.
2. **Benachrichtigungen vom Handy:** `resources/Mockups/Message_Mockup.png` und die Hardwaretabelle (Vibrationsmotor für Nachrichten) deuten auf Benachrichtigungen hin. Im Pflichtenheft sind sie nur eine Erweiterungsmöglichkeit, daher gibt es dafür keine User Story.
3. **Nicht festgelegt im Pflichtenheft:** die maximale Anzahl an Weckzeiten, die Dauer der Schlummerfunktion, die Berechnung der Distanz und die Definition einer aktiven Minute.
4. **Nicht funktionale Anforderungen:** Akkulaufzeit, Deep Sleep und Ergonomie (Pflichtenheft 4) sind keine User Stories. Nur die Touch Latenz ist als Kriterium in User Story 3 enthalten.
