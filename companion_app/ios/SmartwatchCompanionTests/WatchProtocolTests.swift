import Foundation
import Testing
@testable import SmartwatchCompanion

struct WatchProtocolTests {
    @Test func timeIsLittleEndian() {
        let payload = TimeSyncPayload(unixSeconds: 0x0102_0304, utcOffsetMinutes: 60)
        #expect([UInt8](payload.encoded()) == [0x04, 0x03, 0x02, 0x01, 0x3C, 0x00])
    }

    @Test func negativeOffsetIsTwosComplement() {
        let payload = TimeSyncPayload(unixSeconds: 0, utcOffsetMinutes: -300)
        #expect([UInt8](payload.encoded()) == [0, 0, 0, 0, 0xD4, 0xFE])
    }

    @Test func timeFromDateUsesWinterOffsetForVienna() throws {
        let vienna = try #require(TimeZone(identifier: "Europe/Vienna"))
        let date = Date(timeIntervalSince1970: 1_767_225_600) // 1. Januar 2026, 00:00 UTC
        let payload = TimeSyncPayload(date: date, timeZone: vienna)
        #expect(payload.unixSeconds == 1_767_225_600)
        #expect(payload.utcOffsetMinutes == 60)
    }

    @Test func weatherEncoding() {
        let payload = WeatherPayload(temperatureCelsius: -12.3, wmoCode: 61, observedAt: Date(timeIntervalSince1970: 0x0A0B_0C0D))
        #expect(payload.temperatureDeciCelsius == -123)
        #expect([UInt8](payload.encoded()) == [0x85, 0xFF, 61, 0x0D, 0x0C, 0x0B, 0x0A])
    }

    @Test func statusDecoding() {
        #expect(WatchStatus(data: Data([1, 80])) == WatchStatus(protocolVersion: 1, batteryPercent: 80))
        #expect(WatchStatus(data: Data([1, 0xFF]))?.batteryPercent == nil)
        #expect(WatchStatus(data: Data([1])) == nil)
    }
}
