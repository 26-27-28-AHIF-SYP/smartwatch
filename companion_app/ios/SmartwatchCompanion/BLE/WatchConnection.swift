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

/// Interface between the UI and Bluetooth.
/// Views only know this protocol, never CoreBluetooth directly.
@MainActor
protocol WatchConnection: AnyObject {
    var state: ConnectionState { get }
    var status: WatchStatus? { get }

    func startScan()
    func disconnect()
    func send(_ time: TimeSyncPayload)
    func send(_ weather: WeatherPayload)
}
