#include "wifi_manager.h"
#include "config.h"

unsigned long WiFiManager::lastConnectionAttempt = 0;

bool WiFiManager::connect(const char* ssid, const char* password) {
    Serial.println("=== WiFi 연결 시도 ===");
    Serial.print("SSID: ");
    Serial.println(ssid);
    
    // 주변 WiFi 네트워크 스캔
    Serial.println("주변 WiFi 네트워크 스캔 중...");
    int networkCount = WiFi.scanNetworks();
    Serial.printf("발견된 네트워크 수: %d\n", networkCount);
    
    bool targetFound = false;
    for (int i = 0; i < networkCount; i++) {
        String foundSSID = WiFi.SSID(i);
        Serial.printf("  %d: %s (신호세기: %d dBm)\n", i, foundSSID.c_str(), WiFi.RSSI(i));
        if (foundSSID == String(ssid)) {
            targetFound = true;
            Serial.println("  -> 대상 네트워크 발견!");
        }
    }
    
    if (!targetFound) {
        Serial.println("ERROR: 대상 WiFi 네트워크를 찾을 수 없습니다!");
        return false;
    }
    
    // WiFi 모드 설정
    WiFi.mode(WIFI_STA);
    WiFi.disconnect(true);
    delay(1000);
    
    Serial.println("WiFi 연결 시작...");
    WiFi.begin(ssid, password);
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 30) {
        delay(500);
        Serial.print(".");
        attempts++;
        
        // 연결 상태 확인
        if (attempts % 10 == 0) {
            Serial.printf("\n연결 시도 %d/30, 상태: %d\n", attempts, WiFi.status());
        }
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("");
        Serial.println("=== WiFi 연결 성공! ===");
        Serial.print("IP 주소: ");
        Serial.println(WiFi.localIP());
        Serial.print("게이트웨이: ");
        Serial.println(WiFi.gatewayIP());
        Serial.print("서브넷 마스크: ");
        Serial.println(WiFi.subnetMask());
        Serial.print("DNS: ");
        Serial.println(WiFi.dnsIP());
        Serial.printf("신호 세기: %d dBm\n", WiFi.RSSI());
        return true;
    } else {
        Serial.println("");
        Serial.println("=== WiFi 연결 실패! ===");
        Serial.printf("최종 상태: %d\n", WiFi.status());
        return false;
    }
}

bool WiFiManager::isConnected() {
    return WiFi.status() == WL_CONNECTED;
}

void WiFiManager::reconnect() {
    unsigned long currentTime = millis();
    
    if (currentTime - lastConnectionAttempt >= RECONNECT_INTERVAL) {
        lastConnectionAttempt = currentTime;
        
        if (!isConnected()) {
            Serial.println("=== WiFi 재연결 시도 ===");
            
            // WiFi 완전 리셋
            WiFi.disconnect(true);
            WiFi.mode(WIFI_OFF);
            delay(1000);
            
            // WiFi 다시 시작
            WiFi.mode(WIFI_STA);
            delay(1000);
            
            // 전체 연결 과정 다시 시도
            connect(WIFI_SSID, WIFI_PASSWORD);
        }
    }
}

String WiFiManager::getIPAddress() {
    if (isConnected()) {
        return WiFi.localIP().toString();
    }
    return "연결 안됨";
}

int WiFiManager::getSignalStrength() {
    if (isConnected()) {
        return WiFi.RSSI();
    }
    return 0;
}
