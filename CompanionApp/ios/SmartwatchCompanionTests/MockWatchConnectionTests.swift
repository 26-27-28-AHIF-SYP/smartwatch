import Foundation
import Testing
@testable import SmartwatchCompanion

/// Covers the WatchConnection contract with the mock. Real Bluetooth needs hardware.
@MainActor
struct MockWatchConnectionTests {
    private let time = TimeSyncPayload(unixSeconds: 0, utcOffsetMinutes: 60)

    @Test func sendingWithoutConnectionThrows() async {
        let connection = MockWatchConnection()
        await #expect(throws: WatchConnectionError.notConnected) { try await connection.send(time) }
        #expect(connection.sentTimes.isEmpty)
    }

    @Test func sendingWhileConnectedDelivers() async throws {
        let connection = MockWatchConnection()
        connection.startScan()
        for _ in 0..<100 where connection.state != .connected {
            try await Task.sleep(for: .milliseconds(50))
        }
        try #require(connection.state == .connected)
        try await connection.send(time)
        #expect(connection.sentTimes == [time])
    }

    @Test func cancelledSearchStaysIdle() async throws {
        let connection = MockWatchConnection()
        connection.startScan()
        connection.disconnect()
        try await Task.sleep(for: .milliseconds(800))
        #expect(connection.state == .idle)
    }
}
