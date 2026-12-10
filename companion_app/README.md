# iOS Companion App

Die App verbindet sich per Bluetooth Low Energy mit der Smartwatch und sendet Uhrzeit und Wetter.
Das Protokoll steht in [docs/BLE_Protokoll.md](../docs/BLE_Protokoll.md).

## Voraussetzungen

1. Mac mit aktuellem Xcode.
2. iPhone ab iOS 17 zum Testen von Bluetooth. Der iOS Simulator hat kein Bluetooth.

## Starten

1. `ios/SmartwatchCompanion.xcodeproj` in Xcode öffnen.
2. Im Simulator starten: Die App nutzt dort `MockWatchConnection`, eine simulierte Uhr.
3. Auf dem iPhone starten: Unter Signing and Capabilities das eigene Team (Apple ID) wählen.
   Falls die Bundle ID schon vergeben ist, eine eigene setzen.
   Mit einer kostenlosen Apple ID läuft die App nur 7 Tage, danach neu installieren.

## Struktur

| Ordner | Inhalt |
| --- | --- |
| `Protocol/` | Kodierung der BLE Pakete, ohne Bluetooth testbar |
| `BLE/` | Schnittstelle `WatchConnection`, echte CoreBluetooth Verbindung und Mock |
| `Services/` | Wetterdaten, aktuell nur `MockWeatherProvider` mit festen Testwerten |
| `Views/` | SwiftUI Oberfläche |

Views greifen nur über `WatchConnection` auf Bluetooth zu, nie direkt auf CoreBluetooth.

## Tests

In Xcode mit Cmd U, oder im Terminal (Gerätename an einen installierten Simulator anpassen):

```bash
xcodebuild test -project ios/SmartwatchCompanion.xcodeproj -scheme SmartwatchCompanion -destination 'platform=iOS Simulator,name=iPhone 17'
```
