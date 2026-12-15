import SwiftUI

struct ContentView: View {
    let connection: any WatchConnection
    let weatherProvider: any WeatherProvider

    @State private var lastAction: String?
    @State private var isSending = false

    private var isConnected: Bool { connection.state == .connected }
    private var isSearching: Bool { connection.state == .scanning || connection.state == .connecting }

    var body: some View {
        NavigationStack {
            List {
                Section("Watch") {
                    LabeledContent("Status", value: connection.state.label)
                    if let battery = connection.status?.batteryPercent {
                        LabeledContent("Battery", value: "\(battery) %")
                    }
                    if isConnected {
                        Button("Disconnect", role: .destructive) { connection.disconnect() }
                    } else if isSearching {
                        Button("Cancel", role: .cancel) { connection.disconnect() }
                    } else {
                        Button("Find watch") {
                            lastAction = nil
                            connection.startScan()
                        }
                    }
                }

                Section("Sync") {
                    Button("Send time") {
                        send("Time") {
                            try await connection.send(TimeSyncPayload(date: .now, timeZone: .current))
                        }
                    }
                    Button("Send weather (test data)") {
                        send("Weather") {
                            try await connection.send(weatherProvider.currentWeather())
                        }
                    }
                }
                .disabled(!isConnected || isSending)

                if let lastAction {
                    Section {
                        Text(lastAction).foregroundStyle(.secondary)
                    }
                }
            }
            .navigationTitle("Smartwatch")
        }
    }

    private func send(_ name: String, action: @escaping @MainActor () async throws -> Void) {
        isSending = true
        Task {
            do {
                try await action()
                lastAction = "\(name) sent"
            } catch {
                lastAction = "\(name) not sent: \(error.localizedDescription)"
            }
            isSending = false
        }
    }
}

#Preview {
    ContentView(connection: MockWatchConnection(), weatherProvider: MockWeatherProvider())
}
