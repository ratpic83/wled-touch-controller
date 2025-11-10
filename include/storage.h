#ifndef STORAGE_H
#define STORAGE_H

#include <Arduino.h>
#include <ArduinoJson.h>
#include <LittleFS.h>
#include <vector>

struct WLEDDevice {
    String name;
    String ip;
    bool online;
};

struct AppSettings {
    String theme;
    uint8_t brightness;
    uint16_t sleepTimeout;
};

class Storage {
public:
    Storage();
    bool begin();
    bool loadConfig();
    bool saveConfig();
    
    // WiFi credentials
    String getWiFiSSID() const { return wifiSSID; }
    String getWiFiPassword() const { return wifiPassword; }
    void setWiFiCredentials(const String& ssid, const String& password);
    
    // Devices
    std::vector<WLEDDevice>& getDevices() { return devices; }
    bool addDevice(const String& name, const String& ip);
    bool removeDevice(size_t index);
    bool updateDevice(size_t index, const String& name, const String& ip);
    void clearDevices();
    
    // Settings
    AppSettings& getSettings() { return settings; }
    void setSettings(const AppSettings& newSettings);
    
private:
    String wifiSSID;
    String wifiPassword;
    std::vector<WLEDDevice> devices;
    AppSettings settings;
    
    const char* CONFIG_FILE = "/config.json";
};

#endif
