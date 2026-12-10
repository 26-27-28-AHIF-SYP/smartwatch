# BLE Protocol between Watch and iPhone

**Status:** Draft, protocol version 1. Must be agreed with the firmware side before it is implemented.

This document is the contract between the firmware on the ESP32 S3, the iPhone and the [iOS companion app](../companion_app/README.md).
It is based on sections 2.5, 3.3 and 6.2 of the [Pflichtenheft](Pflichtenheft/README.md).

## 1. Overview

The watch gets data from the iPhone over two channels:

| Channel | Source | Data | Who implements it |
| --- | --- | --- | --- |
| Smartwatch service | Companion app | Time sync, watch status, later more data | App and firmware |
| ANCS | iOS itself | Notifications of all apps (messages, calls, calendar) | Firmware only |

iOS does not allow third party apps to read notifications of other apps.
That is why notifications do not go through the companion app, but through the **Apple Notification Center Service (ANCS)** that iOS offers to every paired accessory.

## 2. Roles

1. The watch is **BLE peripheral** and advertises the smartwatch service UUID.
2. The companion app is **BLE central**, scans for the service UUID and connects.
3. For the smartwatch service, the watch is the **GATT server**: the app writes time, the watch reports its status.
4. For ANCS, the watch is the **GATT client**: it discovers the ANCS service on the iPhone and subscribes to it.

## 3. Pairing and Connection

1. ANCS only works on an encrypted, bonded connection. Pairing is therefore required.
2. The characteristics of the smartwatch service require encryption. The first access from the app triggers the iOS pairing dialog.
3. After bonding, the watch reconnects automatically. The app shows the connection state, the watch shows it as a UI state (see `BLEPayload.connected`).
4. When the app is closed, iOS keeps the bond. ANCS notifications keep arriving as long as the watch is connected to the iPhone.

## 4. Notifications (ANCS)

ANCS is defined by Apple, see the [ANCS specification](https://developer.apple.com/library/archive/documentation/CoreBluetooth/Reference/AppleNotificationCenterServiceSpecification/Introduction/Introduction.html).

| Name | UUID | Use on the watch |
| --- | --- | --- |
| ANCS service | `7905F431-B5CE-4E99-A40F-4B1E122D00D0` | Discover on the iPhone after bonding |
| Notification Source | `9FBF120D-6301-42D9-8C58-25E699A21DBD` | Subscribe: event added, modified or removed, with category and notification UID |
| Control Point | `69D1D8F3-45E1-49A8-9821-9BBDFDAAD9D9` | Write: request title, message and app identifier for a notification UID |
| Data Source | `22EAC6E9-24D6-4BB5-BE44-B36ACE7C7BFB` | Subscribe: receives the requested attributes |

Flow on the watch:

1. Notification Source reports a new event with its category (for example social, incoming call, email).
2. The firmware requests title and message through the Control Point, with a maximum length.
3. Data Source delivers the attributes. The firmware fills a `WatchNotification` and triggers the vibration interface.
4. The UI shows the notification. It never parses raw ANCS packets.

## 5. Smartwatch Service

| Name | UUID | Direction | Properties | Length |
| --- | --- | --- | --- | --- |
| Smartwatch service | `EA7067A6-DDF0-49E3-8778-2412095248CF` | | | |
| Time | `CC9D0A0E-4589-4373-9FD8-91C939D73452` | App to watch | Write, encrypted | 6 bytes |
| Status | `ED0D8D4B-5322-439D-838D-9F847A688C70` | Watch to app | Read, Notify, encrypted | 2 bytes |
| Weather (optional, later) | `A3ED5D1C-2030-4D86-B5AD-1293AAA164D4` | App to watch | Write, encrypted | 7 bytes |

### 5.1 Encoding

1. All multi byte values are **little endian** (ESP32 and iPhone are both little endian).
2. Packets are packed, there are no padding bytes.
3. Points in time are seconds since 1 January 1970 in **UTC** (Unix time, `uint32`, valid until 2106).

### 5.2 Time (6 bytes)

| Offset | Type | Field | Unit |
| --- | --- | --- | --- |
| 0 | `uint32` | `unix_time_utc` | Seconds since 1970, UTC |
| 4 | `int16` | `utc_offset_min` | Minutes, daylight saving time included (Vienna: 60 in winter, 120 in summer) |

Local time on the watch: `unix_time_utc + utc_offset_min * 60`.
The app sends the time right after connecting.

### 5.3 Status (2 bytes)

| Offset | Type | Field | Unit |
| --- | --- | --- | --- |
| 0 | `uint8` | `protocol_version` | Currently 1 |
| 1 | `uint8` | `battery_percent` | 0 to 100, optional: 255 means unknown |

### 5.4 Weather (7 bytes, optional, later)

Not part of the current milestone. Kept here so the layout is fixed when it is needed.

| Offset | Type | Field | Unit |
| --- | --- | --- | --- |
| 0 | `int16` | `temperature_deci_c` | 0.1 degrees Celsius (215 means 21.5 degrees) |
| 2 | `uint8` | `weather_code` | WMO weather code 0 to 99, as delivered by [Open Meteo](https://open-meteo.com/en/docs) |
| 3 | `uint32` | `weather_time_utc` | Time of the weather data, seconds since 1970, UTC |

## 6. Proposal for Shared Structs

Proposal for the firmware (see section 6.2 of the [Pflichtenheft](Pflichtenheft/README.md)).
The BLE layer fills these structs, the UI only reads them.
`WatchNotification` would be a new shared struct and must be agreed with the UI side.

```c
typedef struct {
    bool     connected;           /* connection status for the UI */
    bool     time_valid;          /* false until the first time sync */
    uint32_t unix_time_utc;       /* seconds since 1970, UTC */
    int16_t  utc_offset_min;      /* minutes, daylight saving time included */

    bool     weather_valid;       /* optional, later: false means fallback display */
    int16_t  temperature_deci_c;  /* 0.1 degrees Celsius */
    uint8_t  weather_code;        /* WMO code 0 to 99 */
    uint32_t weather_time_utc;    /* time of the weather data, UTC */
} BLEPayload;

typedef struct {
    uint32_t uid;                 /* ANCS notification UID */
    uint8_t  category;            /* ANCS category ID (0 other, 1 incoming call, 4 social, 6 email, ...) */
    char     title[32];           /* sender or title, UTF 8, cut to fit */
    char     message[96];         /* message text, UTF 8, cut to fit */
    uint32_t received_ms;         /* local uptime when received */
} WatchNotification;
```

## 7. Testing without the Other Side

1. **Firmware without the app:** Use the [nRF Connect](https://www.nordicsemi.com/Products/Development-tools/nRF-Connect-for-mobile) app to find the characteristics and write bytes by hand.
2. **ANCS without the app:** Pair the watch from the iPhone Bluetooth settings. ANCS works without the companion app.
3. **App without the watch:** In the iOS Simulator the app uses a mock connection. On an iPhone, an ESP32 dev board with a minimal GATT server can stand in for the watch.
4. **UI without hardware:** In the PC simulator, notifications come from a mock such as `mock_notification_source`, never from ANCS.

## 8. Open Questions

1. Which notification categories should the watch show, and which only vibrate?
2. How many notifications does the watch keep in memory?
3. Should the watch be able to dismiss a notification on the iPhone (ANCS negative action)?
4. What is the watch's name in the advertising data (device name)?
