# iOS Companion App

The app connects to the smartwatch over Bluetooth Low Energy and sends time and weather.
The protocol is described in [docs/BLE_Protocol.md](../docs/BLE_Protocol.md).

## Requirements

1. Mac with a current Xcode.
2. iPhone with iOS 17 or later to test Bluetooth. The iOS Simulator has no Bluetooth.

## Running

1. Open `ios/SmartwatchCompanion.xcodeproj` in Xcode.
2. Run in the simulator: the app uses `MockWatchConnection`, a simulated watch.
3. Run on an iPhone: under Signing and Capabilities, select your own team (Apple ID).
   If the bundle ID is already taken, set your own.
   With a free Apple ID the app only runs for 7 days, then it has to be installed again.

## Structure

| Folder | Content |
| --- | --- |
| `Protocol/` | Encoding of the BLE packets, testable without Bluetooth |
| `BLE/` | `WatchConnection` interface, real CoreBluetooth connection and mock |
| `Services/` | Weather data, currently only `MockWeatherProvider` with fixed test values |
| `Views/` | SwiftUI user interface |

Views access Bluetooth only through `WatchConnection`, never through CoreBluetooth directly.

## Tests

In Xcode with Cmd U, or in the terminal (adjust the device name to an installed simulator):

```bash
xcodebuild test -project ios/SmartwatchCompanion.xcodeproj -scheme SmartwatchCompanion -destination 'platform=iOS Simulator,name=iPhone 17'
```
