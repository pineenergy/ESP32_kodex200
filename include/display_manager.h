#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <M5Atom.h>
#include "api_client.h"

class DisplayManager {
public:
    static void init();
    static void showMarketData(const MarketData& data);
    static void showWiFiStatus(bool connected);
    static void showError(const String& message);
    static void showLoading();
    static void clear();
    
private:
    static void setAllPixels(uint32_t color);
    static void scrollText(const String& text, uint32_t color);
    static uint32_t getColorForChange(float changePercent);
    static void blinkPixels(uint32_t color, int times);
};

#endif
