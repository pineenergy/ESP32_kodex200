한국 ETF 데이터 소스 비교

=== 1. 한국투자증권 Open API ===
- URL: https://apiportal.koreainvestment.com/
- 장점: 공식 API, 실시간, 전 종목 지원
- 단점: 회원가입 필요, OAuth 인증 복잡
- 사용료: 무료 (일일 제한 있음)

API 예시:
- 종목 시세: /uapi/domestic-stock/v1/quotations/inquire-price
- ETF 정보: /uapi/domestic-stock/v1/quotations/inquire-daily-price

=== 2. 네이버 금융 ===
- URL: https://finance.naver.com/
- 크롤링 URL 예시: 
  * KODEX200: https://finance.naver.com/item/main.nhn?code=069500
  * 실시간: https://polling.finance.naver.com/api/realtime?query=SERVICE_ITEM:069500

장점: 한국어, 풍부한 정보
단점: 공식 API 아님, 크롤링 정책 변경 가능

=== 3. 다음 금융 ===
- URL: https://finance.daum.net/
- 크롤링 가능하나 비공식

=== 4. 금융감독원 오픈API ===
- URL: https://opendart.fss.or.kr/
- 장점: 공식, 무료
- 단점: 실시간 아님, 공시 정보 위주

=== 5. 한국거래소 정보데이터시스템 ===
- URL: http://data.krx.co.kr/
- 장점: 공식 데이터
- 단점: 실시간 아님, API 제한적

=== 6. Alpha Vantage (한국 주식 지원) ===
- URL: https://www.alphavantage.co/
- 한국 종목도 일부 지원
- API Key 필요

=== 추천 순서 ===
1. 한국투자증권 Open API (가장 공식적)
2. 네이버 금융 크롤링 (간단함)
3. Yahoo Finance (현재 사용중, 계속 사용 가능)
