import CoreBluetooth
import Foundation
import Observation

/// Echte BLE Verbindung zur Uhr. Die App ist BLE Central, die Uhr ist Peripheral.
/// Laeuft nur auf einem echten iPhone, im Simulator wird MockWatchConnection genutzt.
@MainActor
@Observable
final class CoreBluetoothWatchConnection: NSObject, WatchConnection {
    private(set) var state: ConnectionState = .bluetoothUnavailable
    private(set) var status: WatchStatus?

    @ObservationIgnored private var central: CBCentralManager!
    @ObservationIgnored private var peripheral: CBPeripheral?
    @ObservationIgnored private var characteristics: [CBUUID: CBCharacteristic] = [:]
    @ObservationIgnored private var scanRequested = false

    override init() {
        super.init()
        // queue nil: alle Delegate Aufrufe kommen auf dem Main Thread.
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
    }

    func disconnect() {
        scanRequested = false
        if central.isScanning { central.stopScan() }
        if let peripheral { central.cancelPeripheralConnection(peripheral) }
        reset(to: central.state == .poweredOn ? .idle : .bluetoothUnavailable)
    }

    func send(_ time: TimeSyncPayload) {
        write(time.encoded(), to: WatchProtocol.timeCharacteristicUUID)
    }

    func send(_ weather: WeatherPayload) {
        write(weather.encoded(), to: WatchProtocol.weatherCharacteristicUUID)
    }

    private func write(_ data: Data, to uuid: CBUUID) {
        guard state == .connected, let peripheral, let characteristic = characteristics[uuid] else { return }
        peripheral.writeValue(data, for: characteristic, type: .withResponse)
    }

    private func reset(to newState: ConnectionState) {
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
        central.stopScan()
        self.peripheral = peripheral
        peripheral.delegate = self
        state = .connecting
        central.connect(peripheral)
    }

    func centralManager(_ central: CBCentralManager, didConnect peripheral: CBPeripheral) {
        peripheral.discoverServices([WatchProtocol.serviceUUID])
    }

    func centralManager(_ central: CBCentralManager, didFailToConnect peripheral: CBPeripheral, error: Error?) {
        reset(to: .failed(error?.localizedDescription ?? "Verbindung fehlgeschlagen"))
    }

    func centralManager(_ central: CBCentralManager, didDisconnectPeripheral peripheral: CBPeripheral, error: Error?) {
        reset(to: .idle)
    }
}

extension CoreBluetoothWatchConnection: @preconcurrency CBPeripheralDelegate {
    func peripheral(_ peripheral: CBPeripheral, didDiscoverServices error: Error?) {
        guard let service = peripheral.services?.first(where: { $0.uuid == WatchProtocol.serviceUUID }) else {
            state = .failed("Smartwatch Service nicht gefunden")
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
        for characteristic in service.characteristics ?? [] {
            characteristics[characteristic.uuid] = characteristic
            if characteristic.uuid == WatchProtocol.statusCharacteristicUUID {
                peripheral.setNotifyValue(true, for: characteristic)
                peripheral.readValue(for: characteristic)
            }
        }
        state = .connected
    }

    func peripheral(_ peripheral: CBPeripheral, didUpdateValueFor characteristic: CBCharacteristic, error: Error?) {
        guard characteristic.uuid == WatchProtocol.statusCharacteristicUUID, let data = characteristic.value else { return }
        status = WatchStatus(data: data)
    }
}
