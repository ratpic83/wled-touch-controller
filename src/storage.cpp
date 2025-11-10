#include "storage.h"

Storage::Storage() {
    settings.theme = "dark";
    settings.brightness = 128;
    settings.sleepTimeout = 60;
}

bool Storage::begin() {
    if (!LittleFS.begin(true)) {
        Serial.println("LittleFS Mount Failed");
        return false;
    }
    Serial.println("LittleFS mounted successfully");
    return true;
}

bool Storage::loadConfig() {
    File file = LittleFS.open(CONFIG_FILE, "r");
    if (!file) {
        Serial.println("Failed to open config file");
        return false;
    }
    
    DynamicJsonDocument doc(2048);
    DeserializationError error = deserializeJson(doc, file);
    file.close();
    
    if (error) {
        Serial.print("Failed to parse config: ");
        Serial.println(error.c_str());
        return false;
    }
    
    // Load WiFi credentials
    wifiSSID = doc["wifi"]["ssid"].as<String>();
    wifiPassword = doc["wifi"]["password"].as<String>();
    
    // Load devices
    devices.clear();
    JsonArray devicesArray = doc["devices"].as<JsonArray>();
    for (JsonObject device : devicesArray) {
        WLEDDevice dev;
        dev.name = device["name"].as<String>();
        dev.ip = device["ip"].as<String>();
        dev.online = false;
        devices.push_back(dev);
    }
    
    // Load settings
    if (doc.containsKey("settings")) {
        settings.theme = doc["settings"]["theme"].as<String>();
        settings.brightness = doc["settings"]["brightness"] | 128;
        settings.sleepTimeout = doc["settings"]["sleep_timeout"] | 60;
    }
    
    Serial.printf("Loaded %d devices from config\n", devices.size());
    return true;
}

bool Storage::saveConfig() {
    DynamicJsonDocument doc(2048);
    
    // Save WiFi credentials
    doc["wifi"]["ssid"] = wifiSSID;
    doc["wifi"]["password"] = wifiPassword;
    
    // Save devices
    JsonArray devicesArray = doc.createNestedArray("devices");
    for (const auto& device : devices) {
        JsonObject dev = devicesArray.createNestedObject();
        dev["name"] = device.name;
        dev["ip"] = device.ip;
    }
    
    // Save settings
    JsonObject settingsObj = doc.createNestedObject("settings");
    settingsObj["theme"] = settings.theme;
    settingsObj["brightness"] = settings.brightness;
    settingsObj["sleep_timeout"] = settings.sleepTimeout;
    
    File file = LittleFS.open(CONFIG_FILE, "w");
    if (!file) {
        Serial.println("Failed to open config file for writing");
        return false;
    }
    
    if (serializeJson(doc, file) == 0) {
        Serial.println("Failed to write config");
        file.close();
        return false;
    }
    
    file.close();
    Serial.println("Config saved successfully");
    return true;
}

void Storage::setWiFiCredentials(const String& ssid, const String& password) {
    wifiSSID = ssid;
    wifiPassword = password;
}

bool Storage::addDevice(const String& name, const String& ip) {
    WLEDDevice device;
    device.name = name;
    device.ip = ip;
    device.online = false;
    devices.push_back(device);
    return saveConfig();
}

bool Storage::removeDevice(size_t index) {
    if (index >= devices.size()) return false;
    devices.erase(devices.begin() + index);
    return saveConfig();
}

bool Storage::updateDevice(size_t index, const String& name, const String& ip) {
    if (index >= devices.size()) return false;
    devices[index].name = name;
    devices[index].ip = ip;
    return saveConfig();
}

void Storage::clearDevices() {
    devices.clear();
    saveConfig();
}

void Storage::setSettings(const AppSettings& newSettings) {
    settings = newSettings;
    saveConfig();
}
