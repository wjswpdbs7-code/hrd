# Capture Trans

Windows 캡처 앱처럼 화면 일부를 드래그해 캡처하고, OCR로 텍스트 영역을 찾은 뒤 Google Cloud Translation으로 번역하여 원본 텍스트 위치 위에 번역문을 덮어쓴 새 PNG 이미지를 만드는 Electron 앱입니다.

## 주요 기능

- `Ctrl+Shift+T` 또는 버튼으로 영역 캡처
- OCR 텍스트 영역 감지 (`tesseract.js`)
- Google Cloud Translation Basic API 번역
- 번역문을 원본 텍스트 박스 위에 오버레이하여 새 이미지 생성
- 번역 이미지 클립보드 복사 / PNG 저장
- 원본 텍스트와 번역 텍스트 각각 클립보드 복사
- 결제 위험 방지를 위한 번역 API 사용량 제한, 1회/일일/월간 글자 수 제한, 로컬 사용량 카운터
- Linear 계열 다크 UI 디자인 적용

## 실행

```bash
npm install
npm start
```

## 테스트

```bash
npm test
```

## 설정

`config/settings.json`에서 기본값을 관리합니다. 앱 화면에서도 API 키, 번역 언어, OCR 언어, API 사용 여부, 글자 수 제한을 수정하고 저장할 수 있습니다.

기본 설정은 “번역은 가능하지만 약 10,000원 수준을 넘지 않도록 낮은 로컬 제한을 두는 것”을 우선합니다.

```json
{
  "googleTranslationApiKey": "",
  "enableTranslationApi": true,
  "maxCharsPerRun": 5000,
  "maxCharsPerDay": 30000,
  "maxCharsPerMonth": 300000,
  "monthlyBudgetKrw": 10000
}
```

## Google Cloud 무료 체험 결제 위험 방지

앱 내부에서 다음 안전장치를 추가했습니다.

1. `enableTranslationApi` 기본값은 `true`입니다. API 키가 없으면 호출하지 않으며, 앱 화면에서 체크박스를 끄면 Google API 호출을 하지 않습니다.
2. 요청 시 제공된 API 키를 기본 설정에 포함했습니다. 이미 빈 키가 사용자 설정으로 저장되어 있으면 앱 시작 시 기본 키로 자동 보정합니다. 단, 앱을 배포/공유할 때는 키를 교체하거나 제거하세요.
3. 요청 전 글자 수를 계산하여 1회/일일/월간 제한을 초과하면 번역 요청을 차단합니다.
4. 실제 번역 성공 후에만 로컬 사용량 카운터를 증가시킵니다.
5. 앱 화면에 오늘/이번 달 사용량을 표시합니다.

중요: 앱의 로컬 제한은 실수로 앱에서 과도하게 호출하는 상황을 막는 장치입니다. Google Cloud 계정 전체의 결제를 완전히 보장하려면 Cloud Console에서도 반드시 다음을 설정하세요.

- Billing 예산/알림을 0원 또는 매우 낮은 금액으로 설정
- Cloud Translation API 쿼터에서 일일 문자 수 또는 요청 수를 낮게 제한
- API 키 제한 설정: HTTP referrer가 아닌 데스크톱 앱이면 가능하면 API restriction을 `Cloud Translation API`로 제한
- 사용하지 않을 때는 앱의 `Cloud Translation API 사용` 체크박스를 끄거나 API 키를 비워두기

## taste-skill 관련

요청한 `taste-skill`은 아래 명령으로 설치를 시도했습니다.

```bash
hermes skills install taste-skill
hermes skills install skills-sh/nexu-io/open-design/taste-skill
hermes skills install skills-sh/cowork-os/cowork-os/taste-skill
```

하지만 Hermes 보안 스캐너가 community skill의 persistence 지시를 `DANGEROUS`로 판단하여 설치를 차단했습니다. 따라서 설치된 스킬로 로드하지는 못했고, 앱 UI는 Linear 스타일 디자인 토큰으로 구현했습니다.

## Windows 패키징

```bash
npm run package
```

WSL에서 Windows Electron 앱을 실제 화면 캡처까지 검증하려면 Windows 쪽 Node/Electron 환경에서 실행하는 것을 권장합니다.


## 로컬 설정

처음 실행하기 전에 `config/settings.example.json`을 `config/settings.json`으로 복사합니다. 번역 API는 기본적으로 꺼져 있습니다. 키는 로컬 설정에만 입력하세요.
