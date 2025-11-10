#ifndef WLED_H
#define WLED_H

#include <Arduino.h>
#include <ArduinoJson.h>
#include "network.h"

struct WLEDState {
    bool on;
    uint8_t brightness;
    uint8_t effectId;
    String effectName;
    uint8_t speed;
    uint8_t intensity;
    uint8_t r, g, b;
    String palette;
    bool valid;
};

struct WLEDInfo {
    String version;
    String name;
    int ledCount;
    bool valid;
};

class WLED {
public:
    WLED(Network* net);
    
    // Device info
    bool getInfo(const String& ip, WLEDInfo& info);
    bool isOnline(const String& ip);
    
    // State management
    bool getState(const String& ip, WLEDState& state);
    bool setState(const String& ip, const WLEDState& state);
    
    // Quick controls
    bool setPower(const String& ip, bool on);
    bool setBrightness(const String& ip, uint8_t brightness);
    bool setColor(const String& ip, uint8_t r, uint8_t g, uint8_t b);
    bool setEffect(const String& ip, uint8_t effectId);
    bool setPreset(const String& ip, uint8_t presetId);
    
    // Effect list
    bool getEffects(const String& ip, std::vector<String>& effects);
    
private:
    Network* network;
    String buildStateJson(const WLEDState& state);
};

#endif
