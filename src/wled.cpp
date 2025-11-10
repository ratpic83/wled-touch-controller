#include "wled.h"

WLED::WLED(Network* net) : network(net) {}

bool WLED::isOnline(const String& ip) {
    WLEDInfo info;
    return getInfo(ip, info);
}

bool WLED::getInfo(const String& ip, WLEDInfo& info) {
    String url = "http://" + ip + "/json/info";
    String response;
    int httpCode;
    
    if (!network->httpGet(url, response, httpCode)) {
        info.valid = false;
        return false;
    }
    
    if (httpCode != 200) {
        info.valid = false;
        return false;
    }
    
    DynamicJsonDocument doc(2048);
    DeserializationError error = deserializeJson(doc, response);
    
    if (error) {
        Serial.printf("Failed to parse info JSON: %s\n", error.c_str());
        info.valid = false;
        return false;
    }
    
    info.version = doc["ver"].as<String>();
    info.name = doc["name"].as<String>();
    info.ledCount = doc["leds"]["count"] | 0;
    info.valid = true;
    
    return true;
}

bool WLED::getState(const String& ip, WLEDState& state) {
    String url = "http://" + ip + "/json/state";
    String response;
    int httpCode;
    
    if (!network->httpGet(url, response, httpCode)) {
        state.valid = false;
        return false;
    }
    
    if (httpCode != 200) {
        state.valid = false;
        return false;
    }
    
    DynamicJsonDocument doc(2048);
    DeserializationError error = deserializeJson(doc, response);
    
    if (error) {
        Serial.printf("Failed to parse state JSON: %s\n", error.c_str());
        state.valid = false;
        return false;
    }
    
    state.on = doc["on"] | false;
    state.brightness = doc["bri"] | 128;
    
    // Get segment info
    if (doc.containsKey("seg") && doc["seg"].size() > 0) {
        JsonObject seg = doc["seg"][0];
        state.effectId = seg["fx"] | 0;
        state.speed = seg["sx"] | 128;
        state.intensity = seg["ix"] | 128;
        
        // Get color
        if (seg.containsKey("col") && seg["col"].size() > 0) {
            JsonArray color = seg["col"][0];
            state.r = color[0] | 255;
            state.g = color[1] | 255;
            state.b = color[2] | 255;
        }
    }
    
    state.valid = true;
    return true;
}

String WLED::buildStateJson(const WLEDState& state) {
    DynamicJsonDocument doc(1024);
    
    doc["on"] = state.on;
    doc["bri"] = state.brightness;
    
    JsonArray seg = doc.createNestedArray("seg");
    JsonObject seg0 = seg.createNestedObject();
    
    seg0["fx"] = state.effectId;
    seg0["sx"] = state.speed;
    seg0["ix"] = state.intensity;
    
    JsonArray col = seg0.createNestedArray("col");
    JsonArray color0 = col.createNestedArray();
    color0.add(state.r);
    color0.add(state.g);
    color0.add(state.b);
    
    String output;
    serializeJson(doc, output);
    return output;
}

bool WLED::setState(const String& ip, const WLEDState& state) {
    String url = "http://" + ip + "/json/state";
    String payload = buildStateJson(state);
    String response;
    int httpCode;
    
    Serial.printf("Setting state: %s\n", payload.c_str());
    
    if (!network->httpPost(url, payload, response, httpCode)) {
        return false;
    }
    
    return (httpCode == 200);
}

bool WLED::setPower(const String& ip, bool on) {
    String payload = "{\"on\":" + String(on ? "true" : "false") + "}";
    String url = "http://" + ip + "/json/state";
    String response;
    int httpCode;
    
    return network->httpPost(url, payload, response, httpCode) && (httpCode == 200);
}

bool WLED::setBrightness(const String& ip, uint8_t brightness) {
    String payload = "{\"bri\":" + String(brightness) + "}";
    String url = "http://" + ip + "/json/state";
    String response;
    int httpCode;
    
    return network->httpPost(url, payload, response, httpCode) && (httpCode == 200);
}

bool WLED::setColor(const String& ip, uint8_t r, uint8_t g, uint8_t b) {
    String payload = "{\"seg\":[{\"col\":[[" + 
                     String(r) + "," + String(g) + "," + String(b) + "]]}]}";
    String url = "http://" + ip + "/json/state";
    String response;
    int httpCode;
    
    return network->httpPost(url, payload, response, httpCode) && (httpCode == 200);
}

bool WLED::setEffect(const String& ip, uint8_t effectId) {
    String payload = "{\"seg\":[{\"fx\":" + String(effectId) + "}]}";
    String url = "http://" + ip + "/json/state";
    String response;
    int httpCode;
    
    return network->httpPost(url, payload, response, httpCode) && (httpCode == 200);
}

bool WLED::setPreset(const String& ip, uint8_t presetId) {
    String payload = "{\"ps\":" + String(presetId) + "}";
    String url = "http://" + ip + "/json/state";
    String response;
    int httpCode;
    
    return network->httpPost(url, payload, response, httpCode) && (httpCode == 200);
}

bool WLED::getEffects(const String& ip, std::vector<String>& effects) {
    String url = "http://" + ip + "/json/effects";
    String response;
    int httpCode;
    
    if (!network->httpGet(url, response, httpCode)) {
        return false;
    }
    
    if (httpCode != 200) {
        return false;
    }
    
    DynamicJsonDocument doc(4096);
    DeserializationError error = deserializeJson(doc, response);
    
    if (error) {
        Serial.printf("Failed to parse effects JSON: %s\n", error.c_str());
        return false;
    }
    
    effects.clear();
    JsonArray array = doc.as<JsonArray>();
    for (JsonVariant v : array) {
        effects.push_back(v.as<String>());
    }
    
    return true;
}
