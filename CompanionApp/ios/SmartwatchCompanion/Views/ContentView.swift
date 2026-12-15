import SwiftUI

struct ContentView: View {
    let connection: any WatchConnection
    let weatherProvider: any WeatherProvider

    @State private var lastAction: String?

    private var isConnected: Bool { connection.state == .connected }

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
                    } else {
                        Button("Find watch") { connection.startScan() }
                            .disabled(connection.state == .scanning || connection.state == .connecting)
                    }
                }

                Section("Sync") {
                    Button("Send time") {
                        connection.send(TimeSyncPayload(date: .now, timeZone: .current))
                        lastAction = "Time sent"
                    }
                    Button("Send weather (test data)") {
                        Task { await sendWeather() }
                    }
                }
                .disabled(!isConnected)

                if let lastAction {
                    Section {
                        Text(lastAction).foregroundStyle(.secondary)
                    }
                }
            }
            .navigationTitle("Smartwatch")
        }
    }

    private func sendWeather() async {
        do {
            let weather = try await weatherProvider.currentWeather()
            connection.send(weather)
            lastAction = "Weather sent"
        } catch {
            lastAction = "Weather unavailable: \(error.localizedDescription)"
        }
    }
}

#Preview {
    ContentView(connection: MockWatchConnection(), weatherProvider: MockWeatherProvider())
}
