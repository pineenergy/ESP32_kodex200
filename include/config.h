#ifndef CONFIG_H
#define CONFIG_H

#include <cstdint>

// WiFi 설정
extern const char* WIFI_SSID;
extern const char* WIFI_PASSWORD;

// API 설정 (야후 파이낸스 API 사용)
extern const char* API_HOST;
extern const char* API_PATH;
extern const int API_PORT;

// 업데이트 주기 (밀리초)
extern const unsigned long UPDATE_INTERVAL;

// 디스플레이 설정
extern const int SCROLL_SPEED;
extern const int BRIGHTNESS;

// 색상 정의 (RGB)
extern const uint32_t COLOR_UP;
extern const uint32_t COLOR_DOWN;
extern const uint32_t COLOR_NEUTRAL;
extern const uint32_t COLOR_ERROR;

#endif
