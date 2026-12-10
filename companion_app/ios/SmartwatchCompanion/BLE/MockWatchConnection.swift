import Foundation
import Observation

/// Mock Uhr fuer iOS Simulator und SwiftUI Previews, dort gibt es kein Bluetooth.
/// Auf dem echten iPhone ersetzt CoreBluetoothWatchConnection diese Klasse.
@MainActor
@Observable
final class MockWatchConnection: WatchConnection {
    private(set) var state: ConnectionState = .idle
    private(set) var status: WatchStatus?

    /// Gesendete Pakete, damit man im Simulator und in Tests sieht, was rausging.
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

    func send(_ time: TimeSyncPayload) {
        guard state == .connected else { return }
        sentTimes.append(time)
    }

    func send(_ weather: WeatherPayload) {
        guard state == .connected else { return }
        sentWeather.append(weather)
    }
}
