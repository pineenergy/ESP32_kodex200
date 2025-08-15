#include "config.h"
#include <cstdint>

// WiFi 설정 - 실제 검색된 네트워크 사용
const char* WIFI_SSID = "KT_GiGA_9D47";  // 실제 검색된 네트워크
const char* WIFI_PASSWORD = "abcabc1234";  // 실제 비밀번호로 변경하세요

// API 설정 (야후 파이낸스 API 사용)
const char* API_HOST = "query1.finance.yahoo.com";
const char* API_PATH = "/v8/finance/chart/069500.KS"; // KODEX200 ETF
const int API_PORT = 443;

// 업데이트 주기 (밀리초)
const unsigned long UPDATE_INTERVAL = 60000; // 1분마다 업데이트

// 디스플레이 설정
const int SCROLL_SPEED = 100; // 텍스트 스크롤 속도 (ms)
const int BRIGHTNESS = 50;    // LED 밝기 (0-255)

// 색상 정의 (RGB)
const uint32_t COLOR_UP = 0xFF0000;     // 빨간색 (상승)
const uint32_t COLOR_DOWN = 0x0000FF;   // 파란색 (하락)
const uint32_t COLOR_NEUTRAL = 0xFFFFFF; // 흰색 (변동없음)
const uint32_t COLOR_ERROR = 0xFF00FF;   // 자홍색 (에러)
