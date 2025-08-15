# ESP32 KODEX200 가격 모니터

ESP32 ATOMIC 보드를 사용하여 KODEX200 ETF의 실시간 가격 정보를 모니터링하는 프로젝트입니다.

## 🚀 기능

- **실시간 KODEX200 가격 조회**: 야후 파이낸스 API를 통한 실시간 데이터
- **등락폭 표시**: 전일 대비 등락액과 등락률 표시
- **시각적 표시**: LED 매트릭스를 통한 상승(빨강)/하락(파랑) 색상 표시
- **자동 업데이트**: 1분마다 자동으로 데이터 갱신
- **수동 업데이트**: 버튼 클릭으로 즉시 업데이트 가능
- **WiFi 자동 재연결**: 연결 끊김 시 자동 재연결

## 📋 필요한 하드웨어

- ESP32 ATOMIC 보드 (M5Stack ATOM)
- WiFi 네트워크 환경

## 🛠️ 개발 환경 설정

### PlatformIO 설치
1. Visual Studio Code 설치
2. PlatformIO IDE 확장프로그램 설치

### 프로젝트 빌드 및 업로드
```bash
# 프로젝트 빌드
pio run

# 보드에 업로드
pio run --target upload

# 시리얼 모니터 실행
pio device monitor
```

## ⚙️ 설정

`include/config.h` 파일에서 다음 설정을 수정하세요:

```cpp
// WiFi 설정
const char* WIFI_SSID = "YOUR_WIFI_SSID";        // 실제 WiFi SSID로 변경
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD"; // 실제 WiFi 비밀번호로 변경

// 업데이트 주기 (밀리초)
const unsigned long UPDATE_INTERVAL = 60000; // 1분마다 업데이트

// LED 밝기 (0-255)
const int BRIGHTNESS = 50;
```

## 🎯 사용법

1. **전원 연결**: ESP32 ATOMIC 보드에 전원을 연결합니다.
2. **WiFi 연결**: 자동으로 설정된 WiFi에 연결을 시도합니다.
   - 성공: 초록색 LED 점등
   - 실패: 빨간색 LED 깜빡임
3. **데이터 표시**: 
   - 상승: 빨간색으로 표시
   - 하락: 파란색으로 표시
   - 보합: 흰색으로 표시
4. **수동 업데이트**: 버튼을 눌러 즉시 데이터를 갱신할 수 있습니다.

## 📊 표시 정보

디스플레이는 다음 순서로 정보를 표시합니다:
1. **현재가**: "KODEX200: 현재가격"
2. **등락폭**: "+/-변동액 (+/-변동률%)"
3. **업데이트 시간**: "업데이트: 년-월-일 시:분:초"

## 🔧 프로젝트 구조

```
ESP32_kodex200/
├── platformio.ini          # PlatformIO 설정
├── include/
│   ├── config.h            # 전역 설정
│   ├── wifi_manager.h      # WiFi 관리
│   ├── api_client.h        # API 클라이언트
│   └── display_manager.h   # 디스플레이 제어
├── src/
│   ├── main.cpp            # 메인 프로그램
│   ├── wifi_manager.cpp    # WiFi 관리 구현
│   ├── api_client.cpp      # API 클라이언트 구현
│   └── display_manager.cpp # 디스플레이 제어 구현
└── README.md               # 프로젝트 설명
```

## 🌐 API 정보

- **데이터 소스**: Yahoo Finance API
- **대상 종목**: KODEX200 ETF (069500.KS)
- **업데이트 주기**: 실시간 (1분마다 갱신)

## 🚨 주의사항

1. **WiFi 설정**: `config.h`에서 반드시 실제 WiFi 정보로 수정하세요.
2. **API 제한**: 과도한 요청을 피하기 위해 1분 간격으로 업데이트합니다.
3. **시장 시간**: 주식 시장 개장 시간에만 실시간 데이터가 제공됩니다.

## 📝 라이선스

이 프로젝트는 교육 및 개인 사용 목적으로 제작되었습니다.

## 🤝 기여

버그 리포트나 기능 개선 제안은 언제든 환영합니다!
