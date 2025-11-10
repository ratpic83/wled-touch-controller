#include "network.h"
#include <ESPmDNS.h>

Network::Network() : wifiConnected(false) {}

bool Network::begin() {
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);
    return true;
}

bool Network::connect(const String& ssid, const String& password, uint32_t timeout) {
    if (ssid.isEmpty()) {
        Serial.println("WiFi SSID is empty");
        return false;
    }
    
    Serial.printf("Connecting to WiFi: %s\n", ssid.c_str());
    WiFi.begin(ssid.c_str(), password.c_str());
    
    uint32_t startTime = millis();
    while (WiFi.status() != WL_CONNECTED && (millis() - startTime) < timeout) {
        delay(100);
        Serial.print(".");
    }
    Serial.println();
    
    wifiConnected = (WiFi.status() == WL_CONNECTED);
    
    if (wifiConnected) {
        Serial.print("Connected! IP: ");
        Serial.println(WiFi.localIP());
        
        // Start mDNS
        if (MDNS.begin("wledremote")) {
            Serial.println("mDNS responder started as wledremote.local");
        }
    } else {
        Serial.println("WiFi connection failed");
    }
    
    return wifiConnected;
}

bool Network::isConnected() {
    return WiFi.status() == WL_CONNECTED;
}

void Network::disconnect() {
    WiFi.disconnect();
    wifiConnected = false;
}

String Network::getLocalIP() {
    return WiFi.localIP().toString();
}

bool Network::httpGet(const String& url, String& response, int& httpCode) {
    if (!isConnected()) {
        Serial.println("WiFi not connected");
        return false;
    }
    
    http.begin(url);
    http.setTimeout(5000);
    httpCode = http.GET();
    
    if (httpCode > 0) {
        response = http.getString();
        http.end();
        return true;
    }
    
    Serial.printf("HTTP GET failed: %s\n", http.errorToString(httpCode).c_str());
    http.end();
    return false;
}

bool Network::httpPost(const String& url, const String& payload, String& response, int& httpCode) {
    if (!isConnected()) {
        Serial.println("WiFi not connected");
        return false;
    }
    
    http.begin(url);
    http.setTimeout(5000);
    http.addHeader("Content-Type", "application/json");
    httpCode = http.POST(payload);
    
    if (httpCode > 0) {
        response = http.getString();
        http.end();
        return true;
    }
    
    Serial.printf("HTTP POST failed: %s\n", http.errorToString(httpCode).c_str());
    http.end();
    return false;
}

bool Network::discoverWLEDDevices(std::vector<String>& foundIPs) {
    if (!isConnected()) return false;
    
    Serial.println("Discovering WLED devices via mDNS (_wled._tcp)...");
    Serial.println("Scanning multiple times to find all devices...");
    
    // Scan multiple times to find more devices (mDNS can be unreliable)
    for (int attempt = 1; attempt <= 3; attempt++) {
        Serial.printf("\nScan attempt %d/3...\n", attempt);
        
        // Query for WLED-specific service
        int n = MDNS.queryService("wled", "tcp");
        
        if (n == 0 && attempt == 1) {
            Serial.println("No WLED services found, trying generic http...");
            // Fallback: try generic http and filter by hostname
            n = MDNS.queryService("http", "tcp");
        }
        
        if (n > 0) {
            Serial.printf("Found %d service(s) in this scan\n", n);
            
            for (int i = 0; i < n; ++i) {
                String hostname = MDNS.hostname(i);
                String ip = MDNS.IP(i).toString();
                
                // Check if IP already exists
                bool alreadyAdded = false;
                for (const auto& existingIP : foundIPs) {
                    if (existingIP == ip) {
                        alreadyAdded = true;
                        break;
                    }
                }
                
                if (!alreadyAdded) {
                    Serial.printf("  New device: %s at %s\n", hostname.c_str(), ip.c_str());
                    foundIPs.push_back(ip);
                } else {
                    Serial.printf("  Already found: %s at %s\n", hostname.c_str(), ip.c_str());
                }
            }
        }
        
        // Wait between scans
        if (attempt < 3) {
            delay(1000);
        }
    }
    
    Serial.printf("\nTotal unique WLED devices found: %d\n", foundIPs.size());
    return foundIPs.size() > 0;
}
