#include "display_manager.h"
#include "config.h"

void DisplayManager::init() {
    M5.dis.setBrightness(BRIGHTNESS);
    clear();
}

void DisplayManager::showMarketData(const MarketData& data) {
    if (!data.isValid) {
        showError("데이터 없음");
        return;
    }
    
    uint32_t color = getColorForChange(data.changePercent);
    
    // 현재가 표시
    String priceText = "KODEX200: " + String(data.currentPrice, 2);
    scrollText(priceText, color);
    delay(2000);
    
    // 등락폭 표시
    String changeText;
    if (data.changeAmount >= 0) {
        changeText = "+" + String(data.changeAmount, 2) + " (+" + String(data.changePercent, 2) + "%)";
    } else {
        changeText = String(data.changeAmount, 2) + " (" + String(data.changePercent, 2) + "%)";
    }
    scrollText(changeText, color);
    delay(2000);
    
    // 업데이트 시간 표시
    scrollText("업데이트: " + data.lastUpdate, COLOR_NEUTRAL);
    delay(2000);
}

void DisplayManager::showWiFiStatus(bool connected) {
    if (connected) {
        setAllPixels(0x00FF00); // 초록색
        delay(500);
        clear();
    } else {
        blinkPixels(0xFF0000, 3); // 빨간색 깜빡임
    }
}

void DisplayManager::showError(const String& message) {
    scrollText("에러: " + message, COLOR_ERROR);
    blinkPixels(COLOR_ERROR, 2);
}

void DisplayManager::showLoading() {
    // 로딩 애니메이션
    for (int i = 0; i < 25; i++) {
        M5.dis.drawpix(i % 5, i / 5, 0x0000FF);
        delay(50);
        M5.dis.drawpix(i % 5, i / 5, 0x000000);
    }
}

void DisplayManager::clear() {
    M5.dis.clear();
}

void DisplayManager::setAllPixels(uint32_t color) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            M5.dis.drawpix(i, j, color);
        }
    }
}

void DisplayManager::scrollText(const String& text, uint32_t color) {
    Serial.println("표시: " + text);
    
    // 텍스트가 길면 스크롤, 짧으면 색상으로만 표시
    if (text.length() > 10) {
        // 스크롤 효과 시뮬레이션 (실제로는 색상으로 표시)
        setAllPixels(color);
        delay(1000);
        clear();
        delay(200);
        setAllPixels(color);
        delay(1000);
        clear();
    } else {
        setAllPixels(color);
        delay(1500);
        clear();
    }
}

uint32_t DisplayManager::getColorForChange(float changePercent) {
    if (changePercent > 0) {
        return COLOR_UP;    // 상승 - 빨간색
    } else if (changePercent < 0) {
        return COLOR_DOWN;  // 하락 - 파란색
    } else {
        return COLOR_NEUTRAL; // 보합 - 흰색
    }
}

void DisplayManager::blinkPixels(uint32_t color, int times) {
    for (int i = 0; i < times; i++) {
        setAllPixels(color);
        delay(300);
        clear();
        delay(300);
    }
}
