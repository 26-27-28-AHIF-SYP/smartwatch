import CoreBluetooth
import Foundation
import Observation

/// Real BLE connection to the watch. The app is BLE central, the watch is peripheral.
/// Runs only on a real iPhone, the simulator uses MockWatchConnection.
@MainActor
@Observable
final class CoreBluetoothWatchConnection: NSObject, WatchConnection {
    private(set) var state: ConnectionState = .bluetoothUnavailable
    private(set) var status: WatchStatus?

    @ObservationIgnored private var central: CBCentralManager!
    @ObservationIgnored private var peripheral: CBPeripheral?
    @ObservationIgnored private var characteristics: [CBUUID: CBCharacteristic] = [:]
    @ObservationIgnored private var scanRequested = false
    @ObservationIgnored private var pendingWrites: [CBUUID: CheckedContinuation<Void, any Error>] = [:]
    @ObservationIgnored private var timeoutTask: Task<Void, Never>?

    /// CoreBluetooth never gives up on its own, neither when scanning nor when connecting.
    private static let timeout: Duration = .seconds(20)

    override init() {
        super.init()
        // queue nil: all delegate callbacks arrive on the main thread.
        central = CBCentralManager(delegate: self, queue: nil)
    }

    func startScan() {
        guard central.state == .poweredOn else {
            scanRequested = true
            return
        }
        scanRequested = false
        state = .scanning
        central.scanForPeripherals(withServices: [WatchProtocol.serviceUUID])
        startTimeout(message: "Watch not found")
    }

    func disconnect() {
        close(with: central.state == .poweredOn ? .idle : .bluetoothUnavailable)
    }

    func send(_ time: TimeSyncPayload) async throws {
        try await write(time.encoded(), to: WatchProtocol.timeCharacteristicUUID)
    }

    func send(_ weather: WeatherPayload) async throws {
        try await write(weather.encoded(), to: WatchProtocol.weatherCharacteristicUUID)
    }

    private func write(_ data: Data, to uuid: CBUUID) async throws {
        guard state == .connected, let peripheral else { throw WatchConnectionError.notConnected }
        guard let characteristic = characteristics[uuid] else { throw WatchConnectionError.unsupportedByWatch }
        guard pendingWrites[uuid] == nil else { throw WatchConnectionError.busy }
        try await withCheckedThrowingContinuation { continuation in
            pendingWrites[uuid] = continuation
            peripheral.writeValue(data, for: characteristic, type: .withResponse)
        }
    }

    private func startTimeout(message: String) {
        timeoutTask?.cancel()
        timeoutTask = Task { [weak self] in
            try? await Task.sleep(for: Self.timeout)
            guard !Task.isCancelled else { return }
            self?.close(with: .failed(message))
        }
    }

    /// Stops scanning, drops the link and then shows the given state.
    private func close(with newState: ConnectionState) {
        scanRequested = false
        if central.isScanning { central.stopScan() }
        if let peripheral { central.cancelPeripheralConnection(peripheral) }
        reset(to: newState)
    }

    private func reset(to newState: ConnectionState) {
        timeoutTask?.cancel()
        timeoutTask = nil
        let interruptedWrites = pendingWrites.values
        pendingWrites.removeAll()
        interruptedWrites.forEach { $0.resume(throwing: WatchConnectionError.notConnected) }
        peripheral = nil
        characteristics.removeAll()
        status = nil
        state = newState
    }
}

extension CoreBluetoothWatchConnection: @preconcurrency CBCentralManagerDelegate {
    func centralManagerDidUpdateState(_ central: CBCentralManager) {
        guard central.state == .poweredOn else {
            reset(to: .bluetoothUnavailable)
            return
        }
        if state == .bluetoothUnavailable { state = .idle }
        if scanRequested { startScan() }
    }

    func centralManager(
        _ central: CBCentralManager,
        didDiscover peripheral: CBPeripheral,
        advertisementData: [String: Any],
        rssi RSSI: NSNumber
    ) {
        // Results can still arrive after the search was cancelled.
        guard state == .scanning else { return }
        central.stopScan()
        self.peripheral = peripheral
        peripheral.delegate = self
        state = .connecting
        central.connect(peripheral)
        startTimeout(message: "Connection timed out")
    }

    func centralManager(_ central: CBCentralManager, didConnect peripheral: CBPeripheral) {
        guard peripheral === self.peripheral else { return }
        peripheral.discoverServices([WatchProtocol.serviceUUID])
    }

    func centralManager(_ central: CBCentralManager, didFailToConnect peripheral: CBPeripheral, error: Error?) {
        guard peripheral === self.peripheral else { return }
        reset(to: .failed(error?.localizedDescription ?? "Connection failed"))
    }

    func centralManager(_ central: CBCentralManager, didDisconnectPeripheral peripheral: CBPeripheral, error: Error?) {
        // After close(with:) the state is already final, a late callback must not overwrite it.
        guard peripheral === self.peripheral else { return }
        reset(to: .idle)
    }
}

extension CoreBluetoothWatchConnection: @preconcurrency CBPeripheralDelegate {
    func peripheral(_ peripheral: CBPeripheral, didDiscoverServices error: Error?) {
        guard peripheral === self.peripheral else { return }
        guard let service = peripheral.services?.first(where: { $0.uuid == WatchProtocol.serviceUUID }) else {
            close(with: .failed(error?.localizedDescription ?? "Smartwatch service not found"))
            return
        }
        peripheral.discoverCharacteristics(
            [
                WatchProtocol.timeCharacteristicUUID,
                WatchProtocol.weatherCharacteristicUUID,
                WatchProtocol.statusCharacteristicUUID,
            ],
            for: service
        )
    }

    func peripheral(_ peripheral: CBPeripheral, didDiscoverCharacteristicsFor service: CBService, error: Error?) {
        guard peripheral === self.peripheral else { return }
        for characteristic in service.characteristics ?? [] {
            characteristics[characteristic.uuid] = characteristic
        }
        // Weather is optional in the protocol, time and status are required.
        guard
            characteristics[WatchProtocol.timeCharacteristicUUID] != nil,
            let status = characteristics[WatchProtocol.statusCharacteristicUUID]
        else {
            close(with: .failed(error?.localizedDescription ?? "Smartwatch service is incomplete"))
            return
        }
        timeoutTask?.cancel()
        state = .connected
        peripheral.setNotifyValue(true, for: status)
        // Encrypted, so this first access triggers the iOS pairing dialog.
        peripheral.readValue(for: status)
    }

    func peripheral(_ peripheral: CBPeripheral, didUpdateValueFor characteristic: CBCharacteristic, error: Error?) {
        guard peripheral === self.peripheral, characteristic.uuid == WatchProtocol.statusCharacteristicUUID else { return }
        if let error {
            // For example when the user declines pairing.
            close(with: .failed(error.localizedDescription))
            return
        }
        guard let data = characteristic.value else { return }
        status = WatchStatus(data: data)
    }

    func peripheral(_ peripheral: CBPeripheral, didWriteValueFor characteristic: CBCharacteristic, error: Error?) {
        guard peripheral === self.peripheral,
              let continuation = pendingWrites.removeValue(forKey: characteristic.uuid) else { return }
        if let error {
            continuation.resume(throwing: error)
        } else {
            continuation.resume()
        }
    }
}
