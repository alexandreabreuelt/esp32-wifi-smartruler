# ESP32 WiFi Monitor - Technical Architecture

## Project Overview
The ESP32 WiFi Monitor is a robust IoT solution designed to maintain reliable network connectivity through automated monitoring and device control. This document outlines the technical architecture and implementation details of the project.

## System Architecture

### Hardware Components
```
┌─────────────────┐     ┌──────────────┐     ┌───────────────┐
│     ESP32       │────▶│  4G Modem    │────▶│  Internet     │
│  Controller     │     │  (via Relay) │     │  Connectivity │
└─────────────────┘     └──────────────┘     └───────────────┘
        │
        │
┌───────┴─────────┐
│   Relay Module  │
│   (4 Channels)  │
└─────────────────┘
```

### Software Components

#### 1. Core Monitoring System
```cpp
void loop() {
    if (WiFi.status() == WL_CONNECTED) {
        bool pingSuccess = Ping.ping(PING_HOST);
        // Network monitoring logic
    }
    delay(CHECK_INTERVAL);
}
```
- Continuous WiFi connection monitoring
- External connectivity verification via ping
- Automatic recovery mechanisms

#### 2. OTA Update System
```cpp
void checkForUpdates() {
    HTTPClient http;
    // ... update logic
}
```
- HTTP-based firmware updates
- Progress tracking and validation
- Automatic rollback on failure

#### 3. Relay Control System
```cpp
void restartModem() {
    digitalWrite(RELAY1_PIN, LOW);  // Power off
    delay(REBOOT_DELAY);
    digitalWrite(RELAY1_PIN, HIGH); // Power on
}
```
- Precise timing control
- Hardware reset capabilities
- Multiple relay support

## Memory Layout

### Partition Table (partitions_two_ota.csv)
```
# Name,   Type, SubType, Offset,  Size, Flags
nvs,      data, nvs,     0x9000,  0x4000
otadata,  data, ota,     0xd000,  0x2000
phy_init, data, phy,     0xf000,  0x1000
factory,  app,  factory, 0x10000,  1M
ota_0,    app,  ota_0,   0x110000, 1M
ota_1,    app,  ota_1,   0x210000, 1M
coredump, data, coredump,0x310000, 64K
```

## Configuration Parameters

### Network Settings
- SSID: "mublab1"
- Ping Target: 8.8.8.8 (Google DNS)
- Connection Check Interval: 10 seconds

### Timing Parameters
```cpp
#define REBOOT_DELAY 5000        // 5 seconds
#define STABILIZATION_DELAY 180000 // 3 minutes
#define CHECK_INTERVAL 10000     // 10 seconds
#define OTA_CHECK_INTERVAL 3600000 // 1 hour
```

### GPIO Assignments
```cpp
#define RELAY1_PIN 25  // Modem control
#define RELAY2_PIN 32  // Auxiliary
#define RELAY3_PIN 26  // Auxiliary
#define RELAY4_PIN 33  // Auxiliary
```

## Build System

### PlatformIO Configuration
```ini
[env:esp32doit-devkit-v1]
platform = espressif32
board = esp32doit-devkit-v1
framework = arduino
monitor_speed = 115200
lib_deps = 
    marian-craciunescu/ESP32Ping
    bblanchon/ArduinoJson
```

## Recovery Mechanisms

### Network Recovery Flow
```
1. WiFi Disconnection Detected
   ↓
2. Attempt Reconnection (3 tries)
   ↓
3. If Failed → Restart Modem
   ↓
4. Wait for Stabilization
   ↓
5. Reconnect to WiFi
```

### OTA Update Flow
```
1. Check for Updates (hourly)
   ↓
2. Download if Available
   ↓
3. Verify Firmware
   ↓
4. Apply Update
   ↓
5. Verify Boot
   ↓
6. Automatic Rollback if Failed
```

## Dependencies

### Required Libraries
- ESP32Ping: Network connectivity testing
- ArduinoJson: JSON parsing for OTA updates
- Update: ESP32 OTA functionality
- HTTPClient: HTTP communications

## Development Guidelines

### Code Organization
- Modular function design
- Clear state management
- Comprehensive error handling
- Detailed logging

### Best Practices
1. Always check return values
2. Implement timeouts for operations
3. Use constant definitions for configuration
4. Include detailed debug logging
5. Handle all error cases

## Future Enhancements
1. HTTPS support for OTA updates
2. Configuration management via web interface
3. Remote monitoring capabilities
4. Enhanced error reporting
5. Power consumption optimization
