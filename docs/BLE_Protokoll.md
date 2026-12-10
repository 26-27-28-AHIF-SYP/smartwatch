# BLE Protokoll zwischen Uhr und iOS App

**Status:** Entwurf, Protokollversion 1. Muss mit der Firmware abgestimmt werden, bevor er umgesetzt wird.

Dieses Dokument ist der Vertrag zwischen der Firmware auf dem ESP32 S3 und der [iOS Companion App](../companion_app/README.md).
Grundlage sind die Abschnitte 2.5, 3.3 und 6.2 im [Pflichtenheft](Pflichtenheft/README.md).

## 1. Rollen

1. Die Uhr ist **BLE Peripheral** und sendet Advertising mit der Service UUID.
2. Die App ist **BLE Central**, sucht nach der Service UUID und verbindet sich.
3. Die App schreibt Uhrzeit und Wetter. Die Uhr meldet ihren Status.

## 2. Service und Characteristics

| Name | UUID | Richtung | Eigenschaften | Länge |
| --- | --- | --- | --- | --- |
| Smartwatch Service | `EA7067A6-DDF0-49E3-8778-2412095248CF` | | | |
| Zeit | `CC9D0A0E-4589-4373-9FD8-91C939D73452` | App zu Uhr | Write | 6 Bytes |
| Wetter | `A3ED5D1C-2030-4D86-B5AD-1293AAA164D4` | App zu Uhr | Write | 7 Bytes |
| Status | `ED0D8D4B-5322-439D-838D-9F847A688C70` | Uhr zu App | Read, Notify | 2 Bytes |

## 3. Kodierung

1. Alle Mehrbytewerte sind **Little Endian** (ESP32 und iPhone sind beide Little Endian).
2. Die Pakete sind gepackt, es gibt keine Füllbytes.
3. Zeitpunkte sind Sekunden seit 1. Januar 1970 in **UTC** (Unix Zeit, `uint32`, reicht bis 2106).

### 3.1 Zeit (6 Bytes)

| Offset | Typ | Feld | Einheit |
| --- | --- | --- | --- |
| 0 | `uint32` | `unix_time_utc` | Sekunden seit 1970, UTC |
| 4 | `int16` | `utc_offset_min` | Minuten, Sommerzeit eingerechnet (Wien: 60 im Winter, 120 im Sommer) |

Lokale Zeit auf der Uhr: `unix_time_utc + utc_offset_min * 60`.

### 3.2 Wetter (7 Bytes)

| Offset | Typ | Feld | Einheit |
| --- | --- | --- | --- |
| 0 | `int16` | `temperature_deci_c` | 0,1 Grad Celsius (215 bedeutet 21,5 Grad) |
| 2 | `uint8` | `weather_code` | WMO Wettercode 0 bis 99, wie ihn [Open Meteo](https://open-meteo.com/en/docs) liefert |
| 3 | `uint32` | `weather_time_utc` | Zeitpunkt der Wetterdaten, Sekunden seit 1970, UTC |

### 3.3 Status (2 Bytes)

| Offset | Typ | Feld | Einheit |
| --- | --- | --- | --- |
| 0 | `uint8` | `protocol_version` | aktuell 1 |
| 1 | `uint8` | `battery_percent` | 0 bis 100, optional: 255 bedeutet unbekannt |

## 4. Vorschlag für `BLEPayload`

Vorschlag für das gemeinsame Struct in der Firmware (siehe Abschnitt 6.2 im [Pflichtenheft](Pflichtenheft/README.md)).
Die BLE Schicht füllt es, die UI liest es nur.

```c
typedef struct {
    bool     time_valid;          /* false bis zur ersten Zeitsynchronisierung */
    uint32_t unix_time_utc;       /* Sekunden seit 1970, UTC */
    int16_t  utc_offset_min;      /* Minuten, Sommerzeit eingerechnet */

    bool     weather_valid;       /* optional: false bedeutet Fallback Anzeige */
    int16_t  temperature_deci_c;  /* 0,1 Grad Celsius */
    uint8_t  weather_code;        /* WMO Code 0 bis 99 */
    uint32_t weather_time_utc;    /* Zeitpunkt der Wetterdaten, UTC */

    bool     connected;           /* Verbindungsstatus fuer die UI */
} BLEPayload;
```

## 5. Testen ohne die andere Seite

1. **Firmware ohne App:** Mit der App [nRF Connect](https://www.nordicsemi.com/Products/Development-tools/nRF-Connect-for-mobile) die Characteristics finden und Bytes von Hand schreiben.
2. **App ohne Uhr:** Im iOS Simulator nutzt die App eine Mock Verbindung. Auf dem iPhone kann ein ESP32 Dev Board mit einem minimalen GATT Server die Uhr ersetzen.

## 6. Offene Fragen

1. Ab welchem Alter gelten Wetterdaten als veraltet und was zeigt die Uhr dann an?
2. Soll die App beim Verbinden automatisch Zeit und Wetter senden?
3. Braucht die Verbindung Pairing mit Verschlüsselung oder reicht eine offene Verbindung?
4. Wie heißt die Uhr im Advertising (Gerätename)?
