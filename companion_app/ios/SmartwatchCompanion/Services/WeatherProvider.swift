import Foundation

protocol WeatherProvider {
    func currentWeather() async throws -> WeatherPayload
}

/// Feste Testwerte, keine echten Wetterdaten.
/// Wird spaeter durch einen Provider ersetzt, der Open Meteo mit dem Standort des iPhones abfragt.
struct MockWeatherProvider: WeatherProvider {
    func currentWeather() async throws -> WeatherPayload {
        // WMO Code 2: teilweise bewoelkt.
        WeatherPayload(temperatureCelsius: 21.5, wmoCode: 2, observedAt: .now)
    }
}
