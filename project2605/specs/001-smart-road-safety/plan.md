# 구현 계획 (Implementation Plan): AI 기반 스마트 도로 안전 관리 서비스

**Branch**: `001-smart-road-safety` | **Date**: 2026-05-30 | **Spec**: [spec.md](./spec.md)
**Input**: Feature specification (`spec.md`) + 기술 의도 문서(`Intent-Plan.md`)

## 요약 (Summary)

공공 CCTV 영상(라이브 스트림 + 녹화 업로드)을 분석해 도로 위험요소를 탐지하고, 위험도 분류·위치 식별·대시보드 알림·신고서 자동 생성·위치 기반 부서 자동 배정까지 처리하는 웹 서비스. 프론트엔드/백엔드 분리형 풀스택(REST API) 구조에, 영상 추론을 담당하는 **별도 AI 분석 워커**를 결합한다. 1차 운영 규모는 동시 라이브 분석 최대 약 50채널.

## 기술 컨텍스트 (Technical Context)

| 항목 | 결정 |
|------|------|
| **프론트엔드 언어/런타임** | TypeScript 5.x, Vue.js 3.4+ (Composition API) |
| **빌드/개발 도구** | Vite 5.x |
| **상태 관리** | Pinia 2.x |
| **디자인 시스템** | getdesign "airbnb" 프리셋 (`npx getdesign@latest add airbnb`) — 전 화면 일관 적용 |
| **백엔드 언어/런타임** | TypeScript 5.x, Node.js 20 LTS, Express.js 4.x |
| **DB 드라이버** | mysql2 3.x (Promise 기반) |
| **데이터베이스** | MariaDB (MySQL 호환 관계형) |
| **AI 분석 서비스** | 별도 워커(Vision 추론). 입력: 라이브 스트림/녹화 파일 → 출력: 탐지 결과. 백엔드와 큐/HTTP 콜백 연동 |
| **지도 시각화** | 웹 지도 컴포넌트(좌표 기반 마커) — 구현 단계에서 라이브러리 선정 |
| **실시간 알림 전달** | 대시보드 내(시스템 내) 통지. WebSocket/SSE 중 택1 (research) |
| **인증/권한** | 세션 기반 인증 + 역할 기반 접근제어(RBAC) |
| **배포/인프라** | Docker 컨테이너, Nginx(리버스 프록시·HTTPS), GitLab CI/CD |
| **저장소 구조** | Web application (frontend + backend) + ai-worker |
| **성능 목표** | 라이브 탐지→대시보드 알림 ≤30초(SC-001), 동시 ~50채널(SC-009), 부서전달 성공률 ≥99%(SC-010) |
| **규모/범위** | FR-001~028, 9개 핵심 엔터티, 4개 사용자 역할 |

## 헌법 점검 (Constitution Check)

> 프로젝트에 `.specify/memory/constitution.md`가 없어 정식 헌법은 부재. 아래는 본 도메인에 맞춰 적용하는 **기본 원칙 게이트**다.

| 원칙 | 게이트 | 상태 |
|------|--------|------|
| 사용자 가치 우선 | 모든 요구사항이 spec의 사용자 시나리오에 매핑됨 | ✅ Pass |
| 단순성(Simplicity) | 3개 프로젝트(frontend/backend/ai-worker)로 제한, 불필요한 계층 배제 | ✅ Pass |
| 관찰가능성(Observability) | 감사 로그(FR-027), 처리 이력·통계(FR-022) 포함 | ✅ Pass |
| 개인정보·보안 | 비식별 처리(FR-026), RBAC(FR-024/025), 보존정책(FR-028) | ✅ Pass |
| 테스트 가능성 | 모든 FR이 검증 가능, SC가 측정 가능 | ✅ Pass |

**위반(Violation) 없음** — 진행 가능.

## 프로젝트 구조 (Project Structure)

```
project2605/
├── frontend/                  # Vue 3 + TS + Vite + Pinia
│   ├── src/
│   │   ├── pages/             # 대시보드, 탐지목록/상세, 지도, 신고관리, 통계, 관리(CCTV/사용자)
│   │   ├── components/        # getdesign(airbnb) 기반 UI 컴포넌트
│   │   ├── stores/            # Pinia 스토어(인증, 탐지, 신고, 알림)
│   │   ├── services/          # API 클라이언트
│   │   └── router/
│   └── tests/
├── backend/                   # Node 20 + Express + TS + mysql2
│   ├── src/
│   │   ├── routes/            # REST 엔드포인트(contracts 기반)
│   │   ├── controllers/
│   │   ├── services/          # 도메인 로직(탐지처리, 신고생성, 부서배정, 통지)
│   │   ├── repositories/      # mysql2 쿼리 계층
│   │   ├── models/            # 엔터티 타입
│   │   ├── middleware/        # 인증·RBAC·감사로그
│   │   └── realtime/          # WebSocket/SSE 알림 발행
│   ├── db/migrations/         # MariaDB 스키마
│   └── tests/
├── ai-worker/                 # Vision 추론 워커(별도 서비스)
│   ├── src/                   # 라이브 스트림 구독 / 녹화 파일 처리 → 탐지 결과 전송
│   └── tests/
├── deploy/
│   ├── docker-compose.yml     # frontend/backend/ai-worker/mariadb/nginx
│   ├── nginx/                 # 리버스 프록시·HTTPS
│   └── .gitlab-ci.yml         # CI/CD
└── specs/001-smart-road-safety/
    ├── spec.md
    ├── plan.md
    ├── research.md
    ├── data-model.md
    ├── quickstart.md
    └── contracts/openapi.yaml
```

**구조 결정**: 프론트/백 분리 + AI 워커 3-서비스. 영상 추론은 부하 특성과 언어 생태계가 달라 워커로 분리하여 백엔드와 비동기(큐/콜백) 연동한다.

## Phase 0: Outline & Research → `research.md`

미해결/결정 필요 항목을 조사로 확정:
- 실시간 알림 전송: WebSocket vs SSE
- 라이브 스트림 수집 방식 및 ~50채널 동시 처리 자원 모델
- 영상 내 개인정보 비식별(번호판·얼굴) 처리 위치(워커 단계)
- 지도 시각화 라이브러리 선정 기준
- getdesign(airbnb) 프리셋 적용 방식과 일관성 가이드
- 녹화 업로드 배치 처리 파이프라인

**산출물**: [research.md](./research.md)

## Phase 1: Design & Contracts

- 엔터티·관계·상태전이·검증규칙 → [data-model.md](./data-model.md)
- REST API 계약(사용자 액션→엔드포인트) → [contracts/openapi.yaml](./contracts/openapi.yaml)
- 개발자 온보딩·실행 절차 → [quickstart.md](./quickstart.md)

**산출물**: data-model.md, contracts/openapi.yaml, quickstart.md

## Phase 2 이후 (다음 명령)

본 계획은 Phase 2(작업 분해) 직전까지를 다룬다. 작업 목록 생성은 `/speckit.tasks`에서 수행한다.

## 진행 상태 (Progress Tracking)

- [x] 기술 컨텍스트 작성
- [x] 헌법 점검(기본 원칙) 통과
- [x] Phase 0: research.md
- [x] Phase 1: data-model.md / contracts / quickstart.md
- [ ] Phase 2: tasks.md (`/speckit.tasks`에서)
