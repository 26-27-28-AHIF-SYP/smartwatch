import CoreBluetooth
import Foundation

/// BLE Vertrag mit der Uhr, Version 1.
/// Muss zu docs/BLE_Protokoll.md und zu BLEPayload in der Firmware passen.
/// Alle Mehrbytewerte sind Little Endian und ohne Fuellbytes.
enum WatchProtocol {
    static let version: UInt8 = 1

    static let serviceUUID = CBUUID(string: "EA7067A6-DDF0-49E3-8778-2412095248CF")
    /// Write: App sendet TimeSyncPayload (6 Bytes).
    static let timeCharacteristicUUID = CBUUID(string: "CC9D0A0E-4589-4373-9FD8-91C939D73452")
    /// Write: App sendet WeatherPayload (7 Bytes).
    static let weatherCharacteristicUUID = CBUUID(string: "A3ED5D1C-2030-4D86-B5AD-1293AAA164D4")
    /// Read und Notify: Uhr meldet WatchStatus (2 Bytes).
    static let statusCharacteristicUUID = CBUUID(string: "ED0D8D4B-5322-439D-838D-9F847A688C70")
}

struct TimeSyncPayload: Equatable {
    /// Sekunden seit 1. Januar 1970, UTC.
    var unixSeconds: UInt32
    /// Abstand der lokalen Zeit zu UTC in Minuten, Sommerzeit eingerechnet.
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
    /// Temperatur in 0,1 Grad Celsius (215 bedeutet 21,5 Grad).
    var temperatureDeciCelsius: Int16
    /// WMO Wettercode 0 bis 99, wie ihn Open Meteo liefert.
    var wmoCode: UInt8
    /// Zeitpunkt der Wetterdaten, Sekunden seit 1. Januar 1970, UTC.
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
    /// Optional: nil, wenn die Uhr keinen Akkustand kennt (0xFF im Protokoll).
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
