# BLE Protocol between Watch and iOS App

**Status:** Draft, protocol version 1. Must be agreed with the firmware side before it is implemented.

This document is the contract between the firmware on the ESP32 S3 and the [iOS companion app](../companion_app/README.md).
It is based on sections 2.5, 3.3 and 6.2 of the [Pflichtenheft](Pflichtenheft/README.md).

## 1. Roles

1. The watch is the **BLE peripheral** and advertises the service UUID.
2. The app is the **BLE central**, scans for the service UUID and connects.
3. The app writes time and weather. The watch reports its status.

## 2. Service and Characteristics

| Name | UUID | Direction | Properties | Length |
| --- | --- | --- | --- | --- |
| Smartwatch service | `EA7067A6-DDF0-49E3-8778-2412095248CF` | | | |
| Time | `CC9D0A0E-4589-4373-9FD8-91C939D73452` | App to watch | Write | 6 bytes |
| Weather | `A3ED5D1C-2030-4D86-B5AD-1293AAA164D4` | App to watch | Write | 7 bytes |
| Status | `ED0D8D4B-5322-439D-838D-9F847A688C70` | Watch to app | Read, Notify | 2 bytes |

## 3. Encoding

1. All multi byte values are **little endian** (ESP32 and iPhone are both little endian).
2. Packets are packed, there are no padding bytes.
3. Points in time are seconds since 1 January 1970 in **UTC** (Unix time, `uint32`, valid until 2106).

### 3.1 Time (6 bytes)

| Offset | Type | Field | Unit |
| --- | --- | --- | --- |
| 0 | `uint32` | `unix_time_utc` | Seconds since 1970, UTC |
| 4 | `int16` | `utc_offset_min` | Minutes, daylight saving time included (Vienna: 60 in winter, 120 in summer) |

Local time on the watch: `unix_time_utc + utc_offset_min * 60`.

### 3.2 Weather (7 bytes)

| Offset | Type | Field | Unit |
| --- | --- | --- | --- |
| 0 | `int16` | `temperature_deci_c` | 0.1 degrees Celsius (215 means 21.5 degrees) |
| 2 | `uint8` | `weather_code` | WMO weather code 0 to 99, as delivered by [Open Meteo](https://open-meteo.com/en/docs) |
| 3 | `uint32` | `weather_time_utc` | Time of the weather data, seconds since 1970, UTC |

### 3.3 Status (2 bytes)

| Offset | Type | Field | Unit |
| --- | --- | --- | --- |
| 0 | `uint8` | `protocol_version` | Currently 1 |
| 1 | `uint8` | `battery_percent` | 0 to 100, optional: 255 means unknown |

## 4. Proposal for `BLEPayload`

Proposal for the shared struct in the firmware (see section 6.2 of the [Pflichtenheft](Pflichtenheft/README.md)).
The BLE layer fills it, the UI only reads it.

```c
typedef struct {
    bool     time_valid;          /* false until the first time sync */
    uint32_t unix_time_utc;       /* seconds since 1970, UTC */
    int16_t  utc_offset_min;      /* minutes, daylight saving time included */

    bool     weather_valid;       /* optional: false means fallback display */
    int16_t  temperature_deci_c;  /* 0.1 degrees Celsius */
    uint8_t  weather_code;        /* WMO code 0 to 99 */
    uint32_t weather_time_utc;    /* time of the weather data, UTC */

    bool     connected;           /* connection status for the UI */
} BLEPayload;
```

## 5. Testing without the Other Side

1. **Firmware without the app:** Use the [nRF Connect](https://www.nordicsemi.com/Products/Development-tools/nRF-Connect-for-mobile) app to find the characteristics and write bytes by hand.
2. **App without the watch:** In the iOS Simulator the app uses a mock connection. On an iPhone, an ESP32 dev board with a minimal GATT server can stand in for the watch.

## 6. Open Questions

1. After how long is weather data considered stale, and what does the watch show then?
2. Should the app send time and weather automatically on connect?
3. Does the connection need pairing with encryption, or is an open connection enough?
4. What is the watch's name in the advertising data (device name)?
