#include "api_client.h"
#include "config.h"
#include <time.h>

// 네이버 금융 API 사용 예시
MarketData ApiClient::getKodex200DataFromNaver() {
    MarketData data;
    data.isValid = false;
    
    // 네이버 금융 실시간 API (비공식)
    String url = "https://polling.finance.naver.com/api/realtime?query=SERVICE_ITEM:069500";
    String response;
    
    if (makeHttpRequest(url.c_str(), response)) {
        data = parseNaverJsonResponse(response);
        data.lastUpdate = getCurrentDate();
    } else {
        Serial.println("네이버 API 요청 실패");
    }
    
    return data;
}

// 한국투자증권 API 사용 예시 (OAuth 토큰 필요)
MarketData ApiClient::getKodex200DataFromKIS() {
    MarketData data;
    data.isValid = false;
    
    // 먼저 OAuth 토큰 획득 필요
    String accessToken = getKISAccessToken();
    if (accessToken.length() == 0) {
        Serial.println("KIS 토큰 획득 실패");
        return data;
    }
    
    // 실제 시세 조회
    String url = "https://openapi.koreainvestment.com:9443/uapi/domestic-stock/v1/quotations/inquire-price";
    String response;
    
    HTTPClient http;
    WiFiClientSecure client;
    client.setInsecure();
    
    http.begin(client, url);
    http.addHeader("Content-Type", "application/json; utf-8");
    http.addHeader("authorization", "Bearer " + accessToken);
    http.addHeader("appkey", KIS_APP_KEY);
    http.addHeader("appsecret", KIS_APP_SECRET);
    http.addHeader("tr_id", "FHKST01010100");
    
    // 쿼리 파라미터로 종목코드 전송
    String queryParams = "?fid_cond_mrkt_div_code=J&fid_input_iscd=069500";
    
    int httpCode = http.GET();
    if (httpCode == HTTP_CODE_OK) {
        response = http.getString();
        data = parseKISJsonResponse(response);
        data.lastUpdate = getCurrentDate();
    }
    
    http.end();
    return data;
}

String ApiClient::getKISAccessToken() {
    HTTPClient http;
    WiFiClientSecure client;
    client.setInsecure();
    
    String url = "https://openapi.koreainvestment.com:9443/oauth2/tokenP";
    http.begin(client, url);
    http.addHeader("Content-Type", "application/json");
    
    // OAuth 요청 본문
    String postData = "{";
    postData += "\"grant_type\":\"client_credentials\",";
    postData += "\"appkey\":\"" + String(KIS_APP_KEY) + "\",";
    postData += "\"appsecret\":\"" + String(KIS_APP_SECRET) + "\"";
    postData += "}";
    
    int httpCode = http.POST(postData);
    String token = "";
    
    if (httpCode == HTTP_CODE_OK) {
        String response = http.getString();
        
        DynamicJsonDocument doc(1024);
        DeserializationError error = deserializeJson(doc, response);
        
        if (!error) {
            token = doc["access_token"].as<String>();
        }
    }
    
    http.end();
    return token;
}

MarketData ApiClient::parseNaverJsonResponse(const String& json) {
    MarketData data;
    data.isValid = false;
    
    // 네이버 금융 JSON 구조 파싱
    DynamicJsonDocument doc(2048);
    DeserializationError error = deserializeJson(doc, json);
    
    if (!error) {
        JsonObject result = doc["result"];
        if (!result.isNull()) {
            JsonArray areas = result["areas"];
            if (areas.size() > 0) {
                JsonObject datas = areas[0]["datas"];
                if (!datas.isNull()) {
                    data.currentPrice = datas["nv"].as<float>();      // 현재가
                    data.previousClose = datas["sv"].as<float>();     // 전일종가
                    data.changeAmount = datas["cv"].as<float>();      // 전일대비
                    data.changePercent = datas["cr"].as<float>();     // 등락률
                    data.isValid = true;
                }
            }
        }
    }
    
    return data;
}

MarketData ApiClient::parseKISJsonResponse(const String& json) {
    MarketData data;
    data.isValid = false;
    
    // 한국투자증권 JSON 구조 파싱
    DynamicJsonDocument doc(2048);
    DeserializationError error = deserializeJson(doc, json);
    
    if (!error) {
        JsonObject output = doc["output"];
        if (!output.isNull()) {
            data.currentPrice = output["stck_prpr"].as<float>();      // 주식 현재가
            data.previousClose = output["stck_sdpr"].as<float>();     // 주식 전일종가
            data.changeAmount = output["prdy_vrss"].as<float>();      // 전일 대비
            data.changePercent = output["prdy_ctrt"].as<float>();     // 전일 대비율
            data.isValid = true;
        }
    }
    
    return data;
}
