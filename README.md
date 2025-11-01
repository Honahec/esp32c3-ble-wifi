# Configure WiFi for ESP32-C3 through BLE

A simple Arduino sketch that allows you to configure WiFi credentials for an ESP32-C3 device via Bluetooth Low Energy (BLE). 

## Usage

### Step 1: Power On

After uploading the sketch, the ESP32-C3 will start advertising as `ESP32C3_Config`.

### Step 2: Connect via BLE

Use a BLE scanning app on your smartphone or computer:

**iOS**: 
- nRF Connect
- LightBlue

**Android**: 
- nRF Connect
- BLE Scanner

**Desktop**: 
- nRF Connect (Windows/macOS/Linux)
- Web Bluetooth (Chrome browser)

### Step 3: Configure WiFi

1. Scan for BLE devices and connect to `ESP32C3_Config`
2. Find the service with UUID: `6E400001-B5A3-F393-E0A9-E50E24DCCA9E`
3. Write your WiFi SSID to characteristic: `6E400002-B5A3-F393-E0A9-E50E24DCCA9E`
4. Write your WiFi password to characteristic: `6E400003-B5A3-F393-E0A9-E50E24DCCA9E`
5. Subscribe to notifications on status characteristic: `6E400004-B5A3-F393-E0A9-E50E24DCCA9E`

### Step 4: Monitor Status

The ESP32-C3 will:
- Attempt to connect to the WiFi network
- Send a notification with status: `CONNECTED` or `FAILED`
- Print connection details (including IP address) to the Serial Monitor

## BLE Service Details

| Component | UUID | Properties | Description |
|-----------|------|------------|-------------|
| Service | `6E400001-B5A3-F393-E0A9-E50E24DCCA9E` | - | Main configuration service |
| SSID Characteristic | `6E400002-B5A3-F393-E0A9-E50E24DCCA9E` | WRITE | Write WiFi SSID here |
| Password Characteristic | `6E400003-B5A3-F393-E0A9-E50E24DCCA9E` | WRITE | Write WiFi password here |
| Status Characteristic | `6E400004-B5A3-F393-E0A9-E50E24DCCA9E` | NOTIFY | Receive connection status |

## Serial Monitor Output

Open the Serial Monitor (9600 baud) to see debug information:

```
BLE Config Service started!
Write event from UUID: 6e400002-b5a3-f393-e0a9-e50e24dcca9e
Value: MyWiFiNetwork
SSID received.
Write event from UUID: 6e400003-b5a3-f393-e0a9-e50e24dcca9e
Value: MyPassword123
Password received.
Resetting WiFi config...
Connecting to WiFi SSID: MyWiFiNetwork
.....
WiFi Connected!
IP: 192.168.1.100
```

---

Welcome Stars and PRs