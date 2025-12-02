#include <Arduino.h>
#include <WiFi.h>
#include <ESP32Ping.h>
#include <Update.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

// Relay pins definition
#define RELAY1_PIN 25  // Relay 1 for modem control
#define RELAY2_PIN 32  // Relay 2
#define RELAY3_PIN 26  // Relay 3
#define RELAY4_PIN 33  // Relay 4

// Wi-Fi credentials
const char* ssid = "mublab1";
const char* password = "3l3tr0m1d1@";

// Network and timing parameters
#define PING_HOST "8.8.8.8"      // Google DNS for external connectivity check
#define REBOOT_DELAY 5000        // Time to keep the relay off (ms)
#define STABILIZATION_DELAY 180000 // Time for modem stabilization (ms) - 3 minutes
#define CHECK_INTERVAL 10000     // Time between checks (ms)
#define MAX_FAILED_ATTEMPTS 3    // Maximum number of failed connection attempts before modem reset
#define OTA_CHECK_INTERVAL 3600000 // Check for updates every hour

// Global variables
int failedAttempts = 0;         // Counter for failed connection attempts
unsigned long lastUpdateCheck = 0;  // Last time we checked for updates

// Function declarations
void connectToWiFi();
void restartModem();
void checkForUpdates();
bool performUpdate(uint8_t* data, size_t len);

// WiFi connection function
void connectToWiFi() {
    WiFi.begin(ssid, password);
    int attempt = 0;
    while (WiFi.status() != WL_CONNECTED && attempt < 3) { // Retry 3 times
        delay(1000);
        Serial.print(".");
        attempt++;
    }
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\nWi-Fi connected!");
        Serial.print("IP Address: ");
        Serial.println(WiFi.localIP());
    } else {
        Serial.println("\nFailed to connect to Wi-Fi.");
        restartModem();
    }
}

// Modem restart function
void restartModem() {
    Serial.println("Restarting modem...");
    digitalWrite(RELAY1_PIN, LOW);  // Turn off the modem
    delay(REBOOT_DELAY);           // Wait for a defined time
    digitalWrite(RELAY1_PIN, HIGH); // Turn on the modem
    Serial.println("Waiting for modem to stabilize...");
    delay(STABILIZATION_DELAY);    // Wait for modem to stabilize
}

// Update callback
void updateCallback(size_t progress, size_t total) {
    static int lastPercentage = 0;
    int percentage = (progress * 100) / total;
    
    if (percentage != lastPercentage) {
        Serial.printf("Progress: %d%%\n", percentage);
        lastPercentage = percentage;
    }
}

// Perform update function
bool performUpdate(uint8_t* data, size_t len) {
    if (len > 0) {
        if (!Update.begin(UPDATE_SIZE_UNKNOWN)) {
            Serial.println("Not enough space to begin OTA");
            return false;
        }

        Update.onProgress(updateCallback);
        
        if (Update.write(data, len) != len) {
            Serial.println("Writing OTA data failed!");
            return false;
        }

        if (!Update.end(true)) {
            Serial.println("OTA update failed!");
            return false;
        }

        Serial.println("Update complete");
        return true;
    }
    return false;
}

// Check for updates function
void checkForUpdates() {
    HTTPClient http;
    String url = String(CONFIG_OTA_SERVER_URL) + ":" + 
                String(CONFIG_OTA_SERVER_PORT) + 
                CONFIG_OTA_FIRMWARE_UPGRADE_URL;
    
    http.begin(url);
    http.addHeader("Device-Version", String(FIRMWARE_VERSION));
    http.addHeader("Device-Type", "ESP32");
    
    int httpCode = http.GET();
    
    if (httpCode == HTTP_CODE_OK) {
        int len = http.getSize();
        uint8_t buff[128] = { 0 };
        WiFiClient * stream = http.getStreamPtr();
        
        Serial.println("Downloading update...");
        bool success = true;
        
        while (http.connected() && (len > 0 || len == -1)) {
            size_t size = stream->available();
            if (size) {
                int c = stream->readBytes(buff, ((size > sizeof(buff)) ? sizeof(buff) : size));
                if (!performUpdate(buff, c)) {
                    success = false;
                    break;
                }
                if (len > 0) {
                    len -= c;
                }
            }
            delay(1);
        }
        
        if (success) {
            Serial.println("Update successful! Rebooting...");
            delay(1000);
            ESP.restart();
        }
    } else if (httpCode == HTTP_CODE_NOT_MODIFIED) {
        Serial.println("No update available");
    } else {
        Serial.printf("Update check failed, error: %s\n", 
                     http.errorToString(httpCode).c_str());
    }
    
    http.end();
}

void setup() {
    Serial.begin(115200);
    Serial.println("\nESP32 WiFi Monitor with OTA Updates");
    Serial.printf("Current firmware version: %d\n", FIRMWARE_VERSION);

    // Configure relay pins
    pinMode(RELAY1_PIN, OUTPUT);
    pinMode(RELAY2_PIN, OUTPUT);
    pinMode(RELAY3_PIN, OUTPUT);
    pinMode(RELAY4_PIN, OUTPUT);

    // Set initial relay states
    digitalWrite(RELAY1_PIN, HIGH);  // Relay 1 ON (modem power)
    digitalWrite(RELAY2_PIN, LOW);   // Relay 2 OFF
    digitalWrite(RELAY3_PIN, LOW);   // Relay 3 OFF
    digitalWrite(RELAY4_PIN, LOW);   // Relay 4 OFF

    // Connect to Wi-Fi
    Serial.println("Connecting to Wi-Fi...");
    connectToWiFi();
}

void loop() {
    if (WiFi.status() == WL_CONNECTED) {
        bool pingSuccess = Ping.ping(PING_HOST);
        
        if (pingSuccess) {
            Serial.println("Internet connection OK");
            failedAttempts = 0;
        } else {
            Serial.println("Failed to ping external host");
            failedAttempts++;
            
            if (failedAttempts >= MAX_FAILED_ATTEMPTS) {
                Serial.println("Maximum failed attempts reached");
                restartModem();
                failedAttempts = 0;
            }
        }

        // Check for updates periodically
        unsigned long currentMillis = millis();
        if (currentMillis - lastUpdateCheck >= OTA_CHECK_INTERVAL) {
            Serial.println("Checking for updates...");
            checkForUpdates();
            lastUpdateCheck = currentMillis;
        }
    } else {
        Serial.println("WiFi disconnected");
        connectToWiFi();
    }

    delay(CHECK_INTERVAL); // Wait before the next check
}
