import CoreBluetooth
import Foundation

/// BLE contract with the watch, version 1.
/// Must match docs/BLE_Protocol.md and BLEPayload in the firmware.
/// All multi byte values are little endian without padding.
enum WatchProtocol {
    static let version: UInt8 = 1

    static let serviceUUID = CBUUID(string: "EA7067A6-DDF0-49E3-8778-2412095248CF")
    /// Write: app sends TimeSyncPayload (6 bytes).
    static let timeCharacteristicUUID = CBUUID(string: "CC9D0A0E-4589-4373-9FD8-91C939D73452")
    /// Write: app sends WeatherPayload (7 bytes).
    static let weatherCharacteristicUUID = CBUUID(string: "A3ED5D1C-2030-4D86-B5AD-1293AAA164D4")
    /// Read and notify: watch reports WatchStatus (2 bytes).
    static let statusCharacteristicUUID = CBUUID(string: "ED0D8D4B-5322-439D-838D-9F847A688C70")
}

struct TimeSyncPayload: Equatable {
    /// Seconds since 1 January 1970, UTC.
    var unixSeconds: UInt32
    /// Offset of local time from UTC in minutes, daylight saving time included.
    var utcOffsetMinutes: Int16

    init(unixSeconds: UInt32, utcOffsetMinutes: Int16) {
        self.unixSeconds = unixSeconds
        self.utcOffsetMinutes = utcOffsetMinutes
    }

    init(date: Date, timeZone: TimeZone) {
        unixSeconds = UInt32(clamping: Int64(date.timeIntervalSince1970))
        utcOffsetMinutes = Int16(clamping: timeZone.secondsFromGMT(for: date) / 60)
    }

    func encoded() -> Data {
        var data = Data()
        data.appendLittleEndian(unixSeconds)
        data.appendLittleEndian(utcOffsetMinutes)
        return data
    }
}

struct WeatherPayload: Equatable {
    /// Temperature in 0.1 degrees Celsius (215 means 21.5 degrees).
    var temperatureDeciCelsius: Int16
    /// WMO weather code 0 to 99, as delivered by Open Meteo.
    var wmoCode: UInt8
    /// Time of the weather data, seconds since 1 January 1970, UTC.
    var observedUnixSeconds: UInt32

    init(temperatureDeciCelsius: Int16, wmoCode: UInt8, observedUnixSeconds: UInt32) {
        self.temperatureDeciCelsius = temperatureDeciCelsius
        self.wmoCode = wmoCode
        self.observedUnixSeconds = observedUnixSeconds
    }

    init(temperatureCelsius: Double, wmoCode: UInt8, observedAt: Date) {
        let deci = temperatureCelsius.isFinite ? (temperatureCelsius * 10).rounded() : 0
        temperatureDeciCelsius = Int16(clamping: Int(max(min(deci, 32767), -32768)))
        self.wmoCode = wmoCode
        observedUnixSeconds = UInt32(clamping: Int64(observedAt.timeIntervalSince1970))
    }

    func encoded() -> Data {
        var data = Data()
        data.appendLittleEndian(temperatureDeciCelsius)
        data.append(wmoCode)
        data.appendLittleEndian(observedUnixSeconds)
        return data
    }
}

struct WatchStatus: Equatable {
    var protocolVersion: UInt8
    /// Optional: nil when the watch does not know its battery level (0xFF in the protocol).
    var batteryPercent: UInt8?

    init(protocolVersion: UInt8, batteryPercent: UInt8?) {
        self.protocolVersion = protocolVersion
        self.batteryPercent = batteryPercent
    }

    init?(data: Data) {
        guard data.count >= 2 else { return nil }
        let bytes = [UInt8](data)
        protocolVersion = bytes[0]
        batteryPercent = bytes[1] == 0xFF ? nil : bytes[1]
    }
}

private extension Data {
    mutating func appendLittleEndian<T: FixedWidthInteger>(_ value: T) {
        Swift.withUnsafeBytes(of: value.littleEndian) { append(contentsOf: $0) }
    }
}
