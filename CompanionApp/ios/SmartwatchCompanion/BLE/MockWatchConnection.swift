import Foundation
import Observation

/// Mock watch for the iOS Simulator and SwiftUI previews, which have no Bluetooth.
/// On a real iPhone, CoreBluetoothWatchConnection replaces this class.
@MainActor
@Observable
final class MockWatchConnection: WatchConnection {
    private(set) var state: ConnectionState = .idle
    private(set) var status: WatchStatus?

    /// Sent packets, so the simulator and tests can show what went out.
    private(set) var sentTimes: [TimeSyncPayload] = []
    private(set) var sentWeather: [WeatherPayload] = []

    func startScan() {
        state = .scanning
        Task {
            try? await Task.sleep(for: .milliseconds(500))
            guard state == .scanning else { return }
            state = .connected
            status = WatchStatus(protocolVersion: WatchProtocol.version, batteryPercent: 80)
        }
    }

    func disconnect() {
        state = .idle
        status = nil
    }

    func send(_ time: TimeSyncPayload) async throws {
        guard state == .connected else { throw WatchConnectionError.notConnected }
        sentTimes.append(time)
    }

    func send(_ weather: WeatherPayload) async throws {
        guard state == .connected else { throw WatchConnectionError.notConnected }
        sentWeather.append(weather)
    }
}
