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
        case .bluetoothUnavailable: "Bluetooth aus"
        case .idle: "Nicht verbunden"
        case .scanning: "Suche Uhr"
        case .connecting: "Verbinde"
        case .connected: "Verbunden"
        case .failed(let reason): "Fehler: \(reason)"
        }
    }
}

/// Schnittstelle zwischen Oberflaeche und Bluetooth.
/// Views kennen nur dieses Protokoll, nie CoreBluetooth direkt.
@MainActor
protocol WatchConnection: AnyObject {
    var state: ConnectionState { get }
    var status: WatchStatus? { get }

    func startScan()
    func disconnect()
    func send(_ time: TimeSyncPayload)
    func send(_ weather: WeatherPayload)
}
