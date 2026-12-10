import SwiftUI

struct ContentView: View {
    let connection: any WatchConnection
    let weatherProvider: any WeatherProvider

    @State private var lastAction: String?

    private var isConnected: Bool { connection.state == .connected }

    var body: some View {
        NavigationStack {
            List {
                Section("Uhr") {
                    LabeledContent("Status", value: connection.state.label)
                    if let battery = connection.status?.batteryPercent {
                        LabeledContent("Akku", value: "\(battery) %")
                    }
                    if isConnected {
                        Button("Trennen", role: .destructive) { connection.disconnect() }
                    } else {
                        Button("Uhr suchen") { connection.startScan() }
                            .disabled(connection.state == .scanning || connection.state == .connecting)
                    }
                }

                Section("Synchronisieren") {
                    Button("Uhrzeit senden") {
                        connection.send(TimeSyncPayload(date: .now, timeZone: .current))
                        lastAction = "Uhrzeit gesendet"
                    }
                    Button("Wetter senden (Testdaten)") {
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
            lastAction = "Wetter gesendet"
        } catch {
            lastAction = "Wetter nicht verfuegbar: \(error.localizedDescription)"
        }
    }
}

#Preview {
    ContentView(connection: MockWatchConnection(), weatherProvider: MockWeatherProvider())
}
