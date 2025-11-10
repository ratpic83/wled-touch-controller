#ifndef NETWORK_H
#define NETWORK_H

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>

class Network {
public:
    Network();
    bool begin();
    bool connect(const String& ssid, const String& password, uint32_t timeout = 10000);
    bool isConnected();
    void disconnect();
    String getLocalIP();
    
    // HTTP methods
    bool httpGet(const String& url, String& response, int& httpCode);
    bool httpPost(const String& url, const String& payload, String& response, int& httpCode);
    
    // mDNS Discovery (optional)
    bool discoverWLEDDevices(std::vector<String>& foundIPs);
    
private:
    HTTPClient http;
    bool wifiConnected;
};

#endif
