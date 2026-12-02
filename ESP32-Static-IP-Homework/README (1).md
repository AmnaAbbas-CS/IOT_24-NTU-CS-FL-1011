# ESP32 Static IP Homework

## Objective
Connect an ESP32 to Wi-Fi using a manually assigned Static IP address (instead of DHCP) and show the network details on the Serial Monitor.

## Hardware / Simulation Setup
- ESP32 DevKit (simulated in Wokwi)
- VS Code with PlatformIO and the Wokwi extension
- No extra components are needed

## Wi-Fi Configuration
- SSID: `Wokwi-GUEST`
- Password: none (open network)

## Static IP Parameters
| Setting | Value |
|---|---|
| IP Address | 10.10.0.50 |
| Gateway | 10.10.0.1 |
| Subnet Mask | 255.255.255.0 |
| Primary DNS | 8.8.8.8 |
| Secondary DNS | 8.8.4.4 |

`WiFi.config()` is called before `WiFi.begin()`, as required.

## How to Run
1. Clone this repository and open the folder in VS Code.
2. Build the project with PlatformIO (`PlatformIO: Build`).
3. Press F1 and run `Wokwi: Start Simulator`.
4. Open the Serial Monitor to see the output.

## Expected Output
```
ESP32 Static IP Wi-Fi Connection
Connecting to Wokwi-GUEST
....
Wi-Fi Connected Successfully!
IP Address  : 10.10.0.50
Gateway     : 10.10.0.1
Subnet Mask : 255.255.255.0
Primary DNS : 8.8.8.8
Second. DNS : 8.8.4.4
```

## Note
Wokwi uses its own virtual network, so a static IP may not behave exactly like on a real router. For full testing, use a physical ESP32 and router.
