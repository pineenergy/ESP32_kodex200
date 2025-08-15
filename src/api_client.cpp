#include "api_client.h"
#include "config.h"
#include <time.h>

MarketData ApiClient::getKodex200Data() {
    MarketData data;
    data.isValid = false;
    
    // 네이버 금융 실시간 API 사용 (KODEX200 ETF)
    String url = "https://polling.finance.naver.com/api/realtime?query=SERVICE_ITEM:069500";
    String response;
    
    if (makeHttpRequest(url.c_str(), response)) {
        data = parseJsonResponse(response);
        data.lastUpdate = getCurrentDate();
    } else {
        Serial.println("API 요청 실패");
    }
    
    return data;
}

bool ApiClient::makeHttpRequest(const char* url, String& response) {
    HTTPClient http;
    WiFiClientSecure client;
    
    // SSL 인증서 검증 비활성화 (테스트용)
    client.setInsecure();
    
    http.begin(client, url);
    http.addHeader("User-Agent", "Mozilla/5.0 (ESP32)");
    
    int httpCode = http.GET();
    
    if (httpCode > 0) {
        if (httpCode == HTTP_CODE_OK) {
            response = http.getString();
            http.end();
            return true;
        } else {
            Serial.printf("HTTP 에러 코드: %d\n", httpCode);
        }
    } else {
        Serial.printf("HTTP 요청 실패: %s\n", http.errorToString(httpCode).c_str());
    }
    
    http.end();
    return false;
}

MarketData ApiClient::parseJsonResponse(const String& json) {
    MarketData data;
    data.isValid = false;
    
    Serial.printf("JSON 응답 크기: %d bytes\n", json.length());
    
    // JSON 응답 내용 출력 (처음 1000자만)
    Serial.println("=== JSON 응답 내용 (샘플) ===");
    if (json.length() > 1000) {
        Serial.println(json.substring(0, 1000) + "...[중략]...");
    } else {
        Serial.println(json);
    }
    Serial.println("=== JSON 응답 끝 ===");
    
    // 더 작은 버퍼 사용 (4KB)
    DynamicJsonDocument doc(4096);
    DeserializationError error = deserializeJson(doc, json);
    
    if (error) {
        Serial.print("JSON 파싱 실패: ");
        Serial.println(error.c_str());
        
        // 메모리 부족인 경우 필터링해서 재시도
        if (error == DeserializationError::NoMemory) {
            Serial.println("필터링된 JSON으로 재시도...");
            
            // 필요한 데이터만 파싱하기 위한 필터 (네이버 API용)
            StaticJsonDocument<200> filter;
            filter["result"]["areas"][0]["datas"][0]["nv"] = true;  // 현재가
            filter["result"]["areas"][0]["datas"][0]["sv"] = true;  // 전일종가
            filter["result"]["areas"][0]["datas"][0]["nm"] = true;  // 종목명
            
            StaticJsonDocument<2048> filteredDoc;
            DeserializationError filterError = deserializeJson(filteredDoc, json, DeserializationOption::Filter(filter));
            
            if (!filterError) {
                JsonObject result = filteredDoc["result"];
                if (!result.isNull()) {
                    JsonArray areas = result["areas"];
                    if (areas.size() > 0) {
                        JsonObject area = areas[0];
                        JsonArray datas = area["datas"];
                        
                        if (datas.size() > 0) {
                            JsonObject stockData = datas[0];
                            
                            data.currentPrice = stockData["nv"].as<float>();
                            data.previousClose = stockData["sv"].as<float>();
                            
                            // 등락액과 등락률을 직접 계산
                            data.changeAmount = data.currentPrice - data.previousClose;
                            data.changePercent = (data.changeAmount / data.previousClose) * 100.0;
                            data.isValid = true;
                            
                            Serial.printf("필터링된 현재가: %.0f원\n", data.currentPrice);
                            Serial.printf("필터링된 전일종가: %.0f원\n", data.previousClose);
                            Serial.printf("필터링된 등락액: %.0f원\n", data.changeAmount);
                            Serial.printf("필터링된 등락률: %.2f%%\n", data.changePercent);
                        }
                    }
                }
            }
        }
        return data;
    }
    
    Serial.printf("JSON 메모리 사용량: %d bytes\n", doc.memoryUsage());
    
    // 네이버 API 응답 구조: result -> areas[0] -> datas[0]
    JsonObject result = doc["result"];
    if (!result.isNull()) {
        JsonArray areas = result["areas"];
        if (areas.size() > 0) {
            JsonObject area = areas[0];
            JsonArray datas = area["datas"];
            
            if (datas.size() > 0) {
                JsonObject stockData = datas[0];
                
                data.currentPrice = stockData["nv"].as<float>();      // 현재가 (net value)
                data.previousClose = stockData["sv"].as<float>();     // 전일종가 (standard value)
                
                // 등락액과 등락률을 직접 계산 (네이버 API의 cv, cr 값이 부호를 제대로 표시하지 않음)
                data.changeAmount = data.currentPrice - data.previousClose;
                data.changePercent = (data.changeAmount / data.previousClose) * 100.0;
                
                data.isValid = true;
                
                Serial.printf("종목명: %s\n", stockData["nm"].as<String>().c_str());
                Serial.printf("현재가: %.0f원\n", data.currentPrice);
                Serial.printf("전일종가: %.0f원\n", data.previousClose);
                Serial.printf("등락액: %.0f원\n", data.changeAmount);
                Serial.printf("등락률: %.2f%%\n", data.changePercent);
                Serial.printf("NAV: %.2f원\n", stockData["nav"].as<float>());
                
                // 네이버 API 원본 값도 출력 (비교용)
                Serial.printf("(네이버 원본 cv: %.0f, cr: %.2f)\n", 
                    stockData["cv"].as<float>(), stockData["cr"].as<float>());
            }
        }
    }
    
    return data;
}

String ApiClient::getCurrentDate() {
    time_t now;
    struct tm timeinfo;
    
    time(&now);
    localtime_r(&now, &timeinfo);
    
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeinfo);
    
    return String(buffer);
}

String ApiClient::formatDateTime(unsigned long timestamp) {
    time_t rawtime = timestamp;
    struct tm* timeinfo = localtime(&rawtime);
    
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", timeinfo);
    
    return String(buffer);
}
