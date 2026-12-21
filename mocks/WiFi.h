#pragma once

#include <string>

class IPAddress {
public:
    std::string toString() const { return "192.168.1.100"; }
};

class WiFiClass {
public:
    void begin(const char* ssid, const char* password) {}
    int status() const { return 3; } // pretend connected (WL_CONNECTED = 3)
    void disconnect() {}
    bool isConnected() const { return true; }
    IPAddress localIP() const { return IPAddress(); }
};

extern WiFiClass WiFi;