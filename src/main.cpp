#include <Arduino.h>
#include "storage.h"
#include "network.h"
#include "wled.h"
#include "gui.h"

// Global objects
Storage storage;
Network network;
WLED wled(&network);
GUI gui(&storage, &wled);

// Timing
unsigned long lastDeviceCheck = 0;
unsigned long lastStateUpdate = 0;
const unsigned long DEVICE_CHECK_INTERVAL = 30000;  // Check device status every 30s (reduced for performance)
const unsigned long STATE_UPDATE_INTERVAL = 5000;   // Update current device state every 5s (reduced for performance)

// Sleep management
unsigned long lastActivity = 0;
bool sleeping = false;

void checkDeviceStatus();
void updateCurrentDeviceState();
void enterSleep();
void wakeUp();

void setup() {
    Serial.begin(115200);
    delay(2000);
    
    Serial.println("\n\n=================================");
    Serial.println("WLED Remote Controller");
    Serial.println("ESP32-C3 + LVGL + 1.28\" Display");
    Serial.println("=================================");
    Serial.printf("Free Heap: %d bytes\n", ESP.getFreeHeap());
    Serial.printf("Chip Model: %s\n", ESP.getChipModel());
    Serial.println("=================================\n");
    Serial.flush();
    
    // Initialize storage
    Serial.println("Initializing storage...");
    if (!storage.begin()) {
        Serial.println("ERROR: Storage initialization failed!");
        while(1) delay(1000);
    }
    
    if (!storage.loadConfig()) {
        Serial.println("WARNING: Could not load config, using defaults");
    }
    
    // Initialize network BEFORE GUI (so devices are discovered first)
    Serial.println("Initializing network...");
    network.begin();
    
    String ssid = storage.getWiFiSSID();
    String password = storage.getWiFiPassword();
    
    if (ssid.isEmpty()) {
        Serial.println("WARNING: No WiFi credentials configured!");
        Serial.println("Please edit data/config.json and upload filesystem");
    } else {
        Serial.printf("Connecting to WiFi: %s\n", ssid.c_str());
        
        if (network.connect(ssid, password, 15000)) {
            Serial.println("WiFi connected successfully!");
            Serial.printf("IP Address: %s\n", network.getLocalIP().c_str());
            
            // Force rescan: clear devices and scan again
            Serial.println("\nForcing device rescan...");
            storage.clearDevices();
            
            if (true) {  // Always scan
                Serial.println("\nNo devices configured. Searching for WLED devices via mDNS...");
                
                std::vector<String> foundIPs;
                if (network.discoverWLEDDevices(foundIPs)) {
                    Serial.printf("Found %d WLED device(s)!\n", foundIPs.size());
                    
                    // Add discovered devices to storage and get real names
                    for (size_t i = 0; i < foundIPs.size(); i++) {
                        // Try to get real device name from WLED API
                        WLEDInfo info;
                        String deviceName = "WLED-" + String(i + 1);
                        
                        if (wled.getInfo(foundIPs[i], info)) {
                            deviceName = info.name;
                            Serial.printf("  Found: %s (%d LEDs) at %s\n", deviceName.c_str(), info.ledCount, foundIPs[i].c_str());
                        } else {
                            Serial.printf("  Found: Device at %s (using default name)\n", foundIPs[i].c_str());
                        }
                        
                        storage.addDevice(deviceName, foundIPs[i]);
                    }
                    
                    Serial.println("Devices saved to config.json");
                } else {
                    Serial.println("No WLED devices found via mDNS");
                    Serial.println("You can add devices manually in config.json");
                }
            } else {
                Serial.printf("Using %d configured device(s) from config.json\n", storage.getDevices().size());
            }
        } else {
            Serial.println("WARNING: WiFi connection failed!");
            Serial.println("Controller will work in offline mode");
        }
    }
    
    // Initialize GUI AFTER discovery (so all devices are known)
    Serial.println("Initializing GUI...");
    Serial.flush();
    if (!gui.begin()) {
        Serial.println("WARNING: GUI initialization failed!");
        Serial.println("Continuing without display...");
    } else {
        Serial.println("GUI initialized successfully");
    }
    
    // Show splash screen
    gui.showSplash();
    delay(2000);
    
    // Show device list
    gui.showDeviceList();
    
    // Initial device status check
    checkDeviceStatus();
    
    Serial.println("\nSetup complete!");
    Serial.println("Ready to control WLED devices\n");
    
    lastActivity = millis();
}

void loop() {
    // LVGL tick increment (required for LVGL timing)
    lv_tick_inc(5);
    
    // Update GUI
    gui.update();
    
    unsigned long now = millis();
    
    // Periodic device status check
    if (now - lastDeviceCheck >= DEVICE_CHECK_INTERVAL) {
        lastDeviceCheck = now;
        checkDeviceStatus();
    }
    
    // Update current device state (if on control screen)
    if (now - lastStateUpdate >= STATE_UPDATE_INTERVAL) {
        lastStateUpdate = now;
        updateCurrentDeviceState();
    }
    
    // Sleep management
    AppSettings& settings = storage.getSettings();
    if (!sleeping && (now - lastActivity) > (settings.sleepTimeout * 1000)) {
        enterSleep();
    }
    
    delay(5);
}

void checkDeviceStatus() {
    if (!network.isConnected()) {
        Serial.println("Network not connected, skipping device check");
        return;
    }
    
    Serial.println("Checking device status...");
    auto& devices = storage.getDevices();
    
    for (size_t i = 0; i < devices.size(); i++) {
        WLEDInfo info;
        bool online = wled.getInfo(devices[i].ip, info);
        
        devices[i].online = online;
        
        // Get current color if online
        uint8_t r = 0, g = 0, b = 0;
        if (online) {
            WLEDState state;
            if (wled.getState(devices[i].ip, state)) {
                r = state.r;
                g = state.g;
                b = state.b;
            }
        }
        
        gui.updateDeviceStatus(i, online, r, g, b);
        
        if (online) {
            Serial.printf("  ✓ %s (%s) - Online [%s, %d LEDs, RGB(%d,%d,%d)]\n", 
                         devices[i].name.c_str(), 
                         devices[i].ip.c_str(),
                         info.name.c_str(),
                         info.ledCount,
                         r, g, b);
        } else {
            Serial.printf("  ✗ %s (%s) - Offline\n", 
                         devices[i].name.c_str(), 
                         devices[i].ip.c_str());
        }
    }
}

void updateCurrentDeviceState() {
    if (!network.isConnected()) return;
    
    // Only update if we're on the control screen
    // This would need to be tracked in GUI, simplified here
    auto& devices = storage.getDevices();
    
    // For demonstration, update first device
    // In production, track which device is currently being controlled
    if (devices.size() > 0 && devices[0].online) {
        WLEDState state;
        if (wled.getState(devices[0].ip, state)) {
            gui.updateCurrentState(state);
        }
    }
}

void enterSleep() {
    Serial.println("Entering sleep mode...");
    sleeping = true;
    gui.setBrightness(0);
    
    // In a real implementation, you would:
    // - Put ESP32 into light sleep
    // - Wake on touch interrupt
    // For now, just dim the display
}

void wakeUp() {
    Serial.println("Waking up...");
    sleeping = false;
    gui.setBrightness(storage.getSettings().brightness);
    lastActivity = millis();
}
