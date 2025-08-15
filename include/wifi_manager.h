#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <WiFi.h>

class WiFiManager {
public:
    static bool connect(const char* ssid, const char* password);
    static bool isConnected();
    static void reconnect();
    static String getIPAddress();
    static int getSignalStrength();
    
private:
    static unsigned long lastConnectionAttempt;
    static const unsigned long RECONNECT_INTERVAL = 30000; // 30초
};

#endif
