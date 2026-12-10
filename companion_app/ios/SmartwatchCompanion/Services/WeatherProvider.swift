import Foundation

protocol WeatherProvider {
    func currentWeather() async throws -> WeatherPayload
}

/// Fixed test values, not real weather data.
/// Will be replaced by a provider that queries Open Meteo with the iPhone's location.
struct MockWeatherProvider: WeatherProvider {
    func currentWeather() async throws -> WeatherPayload {
        // WMO code 2: partly cloudy.
        WeatherPayload(temperatureCelsius: 21.5, wmoCode: 2, observedAt: .now)
    }
}
