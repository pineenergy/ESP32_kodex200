#ifndef API_CLIENT_H
#define API_CLIENT_H

#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>

struct MarketData {
    float currentPrice;
    float previousClose;
    float changeAmount;
    float changePercent;
    String lastUpdate;
    bool isValid;
};

class ApiClient {
public:
    static MarketData getKodex200Data();
    static String getCurrentDate();
    
private:
    static bool makeHttpRequest(const char* url, String& response);
    static MarketData parseJsonResponse(const String& json);
    static String formatDateTime(unsigned long timestamp);
};

#endif
