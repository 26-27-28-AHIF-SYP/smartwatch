import SwiftUI

@main
struct SmartwatchCompanionApp: App {
    @State private var connection: any WatchConnection = Self.makeConnection()

    var body: some Scene {
        WindowGroup {
            ContentView(connection: connection, weatherProvider: MockWeatherProvider())
        }
    }

    private static func makeConnection() -> any WatchConnection {
        #if targetEnvironment(simulator)
        // The iOS Simulator has no Bluetooth.
        MockWatchConnection()
        #else
        CoreBluetoothWatchConnection()
        #endif
    }
}
