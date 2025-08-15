#include <M5Atom.h>
#include "config.h"
#include "wifi_manager.h"
#include "api_client.h"
#include "display_manager.h"

unsigned long lastUpdate = 0;
MarketData currentData;

void setup() {
    // M5Atom 초기화
    M5.begin(true, false, true);
    Serial.begin(115200);
    Serial.println("ESP32 KODEX200 모니터 시작");
    
    // 디스플레이 초기화
    DisplayManager::init();
    DisplayManager::showLoading();
    
    // WiFi 연결
    Serial.println("WiFi 연결 중...");
    if (WiFiManager::connect(WIFI_SSID, WIFI_PASSWORD)) {
        DisplayManager::showWiFiStatus(true);
        Serial.println("시스템 준비 완료!");
    } else {
        DisplayManager::showWiFiStatus(false);
        DisplayManager::showError("WiFi 연결 실패");
    }
    
    // 시간 동기화 설정
    configTime(9 * 3600, 0, "pool.ntp.org", "time.nist.gov");
    
    // 첫 번째 데이터 가져오기
    if (WiFiManager::isConnected()) {
        Serial.println("초기 데이터 로딩...");
        currentData = ApiClient::getKodex200Data();
        if (currentData.isValid) {
            DisplayManager::showMarketData(currentData);
        } else {
            DisplayManager::showError("데이터 로딩 실패");
        }
        lastUpdate = millis();
    }
}

void loop() {
    M5.update();
    
    // WiFi 연결 상태 확인 및 재연결
    if (!WiFiManager::isConnected()) {
        Serial.println("WiFi 연결이 끊어짐");
        DisplayManager::showWiFiStatus(false);
        WiFiManager::reconnect();
        delay(1000);
        return;
    }
    
    // 정기적으로 데이터 업데이트
    unsigned long currentTime = millis();
    if (currentTime - lastUpdate >= UPDATE_INTERVAL) {
        Serial.println("데이터 업데이트 중...");
        DisplayManager::showLoading();
        
        MarketData newData = ApiClient::getKodex200Data();
        if (newData.isValid) {
            currentData = newData;
            DisplayManager::showMarketData(currentData);
            Serial.println("데이터 업데이트 완료");
        } else {
            DisplayManager::showError("업데이트 실패");
            Serial.println("데이터 업데이트 실패");
        }
        
        lastUpdate = currentTime;
    }
    
    // 버튼 클릭 시 즉시 업데이트
    if (M5.Btn.wasPressed()) {
        Serial.println("수동 업데이트 요청");
        DisplayManager::showLoading();
        
        MarketData newData = ApiClient::getKodex200Data();
        if (newData.isValid) {
            currentData = newData;
            DisplayManager::showMarketData(currentData);
            Serial.println("수동 업데이트 완료");
        } else {
            DisplayManager::showError("수동 업데이트 실패");
        }
        
        lastUpdate = millis();
    }
    
    delay(100);
}
