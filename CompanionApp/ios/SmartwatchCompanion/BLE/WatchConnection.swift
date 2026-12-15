import Foundation

enum ConnectionState: Equatable {
    case bluetoothUnavailable
    case idle
    case scanning
    case connecting
    case connected
    case failed(String)

    var label: String {
        switch self {
        case .bluetoothUnavailable: "Bluetooth off"
        case .idle: "Not connected"
        case .scanning: "Searching for watch"
        case .connecting: "Connecting"
        case .connected: "Connected"
        case .failed(let reason): "Error: \(reason)"
        }
    }
}

enum WatchConnectionError: LocalizedError, Equatable {
    case notConnected
    case unsupportedByWatch
    case busy

    var errorDescription: String? {
        switch self {
        case .notConnected: "Watch is not connected"
        case .unsupportedByWatch: "The watch does not support this data"
        case .busy: "Already sending"
        }
    }
}

/// Interface between the UI and Bluetooth.
/// Views only know this protocol, never CoreBluetooth directly.
@MainActor
protocol WatchConnection: AnyObject {
    var state: ConnectionState { get }
    var status: WatchStatus? { get }

    func startScan()
    /// Ends the connection, or cancels a running search or connection attempt.
    func disconnect()
    /// Returns once the watch has confirmed the write, throws otherwise.
    func send(_ time: TimeSyncPayload) async throws
    /// Returns once the watch has confirmed the write, throws otherwise.
    func send(_ weather: WeatherPayload) async throws
}
