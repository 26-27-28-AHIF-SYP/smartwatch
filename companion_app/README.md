# iOS Companion App

The companion app is the link between the iPhone and the smartwatch.
Its job is to keep the watch connected and to send it data from the phone, so the wearer sees what happens on the phone without taking it out.

## Goals

1. **Connection:** Find the watch, pair with it, reconnect automatically and show whether the watch is connected.
2. **Notifications:** When a message arrives on the iPhone, the watch shows it and vibrates.
3. **Time sync:** Send the exact time and time zone, so the watch clock stays correct.
4. **More data later:** Other phone data, for example weather, can be added over the same connection.

## How Notifications Reach the Watch

iOS does not let third party apps read notifications of other apps.
Instead, iOS offers the **Apple Notification Center Service (ANCS)** over BLE:

1. The watch pairs with the iPhone once, started from the companion app.
2. iOS then sends notification events (sender, title, short text, category) directly to the watch.
3. The watch firmware subscribes to ANCS, shows the notification and triggers the vibration motor.

So the app is responsible for pairing and connection, the firmware is responsible for handling ANCS.
The data the app sends itself (time, status) uses the protocol in [docs/BLE_Protocol.md](../docs/BLE_Protocol.md).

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
| `Services/` | Data sources for the watch, currently only mocks |
| `Views/` | SwiftUI user interface |

Views access Bluetooth only through `WatchConnection`, never through CoreBluetooth directly.

## Tests

In Xcode with Cmd U, or in the terminal (adjust the device name to an installed simulator):

```bash
xcodebuild test -project ios/SmartwatchCompanion.xcodeproj -scheme SmartwatchCompanion -destination 'platform=iOS Simulator,name=iPhone 17'
```
