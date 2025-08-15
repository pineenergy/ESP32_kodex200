네이버 금융 API JSON 응답 구조 분석
===========================================

## 전체 구조
```
{
  "resultCode": "success",
  "result": {
    "pollingInterval": 70000,
    "areas": [
      {
        "name": "SERVICE_ITEM",
        "datas": [
          {
            // 종목 데이터들...
          }
        ]
      }
    ],
    "time": 1755241597351
  }
}
```

## 종목 데이터 (datas[0]) 상세 분석

### 📊 기본 정보
| 필드 | 값 | 설명 |
|------|----|----|
| cd | "069500" | 종목코드 |
| nm | "KODEX 200" | 종목명 |

### 💰 가격 정보
| 필드 | 값 | 설명 |
|------|----|----|
| sv | 43,760 | 전일 종가 (Standard Value) |
| nv | 43,720 | 현재가 (Net Value) |
| cv | 40 | 전일대비 절댓값 (Change Value) ⚠️ 부호 없음 |
| cr | 0.09 | 등락률 절댓값 (Change Rate) ⚠️ 부호 없음 |
| pcv | 43,760 | 전일 종가 (Previous Close Value) |

### 📈 일중 가격 정보
| 필드 | 값 | 설명 |
|------|----|----|
| ov | 43,870 | 시가 (Opening Value) |
| hv | 43,995 | 고가 (High Value) |
| lv | 43,555 | 저가 (Low Value) |

### 📊 한계가 및 거래량
| 필드 | 값 | 설명 |
|------|----|----|
| ul | 56,885 | 상한가 (Upper Limit) |
| ll | 30,635 | 하한가 (Lower Limit) |
| aq | 6,327,560 | 거래량 (Accumulate Quantity) |
| aa | 276,683,000,000 | 거래대금 (Accumulate Amount) |

### 🏦 ETF 특수 정보
| 필드 | 값 | 설명 |
|------|----|----|
| nav | 43,804.25 | 순자산가치 (Net Asset Value) |
| keps | 0 | 한국 EPS |

### 🔄 거래 상태
| 필드 | 값 | 설명 |
|------|----|----|
| rf | "5" | 리프레시 플래그 |
| mt | "1" | 마켓 타입 |
| ms | "CLOSE" | 마켓 상태 (장 마감) |
| tyn | "N" | 거래정지 여부 |

### ❌ 빈 데이터
| 필드 | 값 | 설명 |
|------|----|----|
| eps | null | 주당순이익 |
| bps | null | 주당순자산 |
| cnsEps | null | 컨센서스 EPS |
| dv | null | 배당 정보 |
| nxtOverMarketPriceInfo | null | 다음 시간외 거래 정보 |

## ⚠️ 주의사항

1. **등락 방향 계산 필요**
   - cv, cr 값은 절댓값만 제공
   - 실제 등락 방향은 nv와 sv를 비교해서 계산해야 함
   - 현재: 43,720 < 43,760 → 하락
   - 실제 등락액: -40원
   - 실제 등락률: -0.09%

2. **시장 상태**
   - ms: "CLOSE" → 장 마감 상태
   - 실시간 데이터이지만 장 마감 후의 데이터

3. **거래량 단위**
   - aq: 6,327,560주
   - aa: 276,683,000,000원 (약 2,767억원)

## 🔧 ESP32에서 사용할 핵심 데이터

```cpp
// 필수 데이터만 추출
float currentPrice = data["nv"];     // 43,720
float previousClose = data["sv"];    // 43,760
float changeAmount = currentPrice - previousClose;  // -40
float changePercent = (changeAmount / previousClose) * 100;  // -0.09%
String stockName = data["nm"];       // "KODEX 200"
```
