# Intent - Report

**기능**: AI 기반 스마트 도로 안전 관리 서비스 (웹)
**브랜치**: `001-smart-road-safety`
**보고일**: 2026-05-30
**단계**: Plan (계획) 완료 보고

---

## 1. 개요

공공 CCTV 영상(라이브 스트림 + 녹화 업로드)을 분석해 도로 위험요소(포트홀·낙하물·폐타이어·파손 시설물)를 자동 탐지하고, 위험도 분류 → 위치 식별 → 대시보드 알림 → 신고서 자동 생성 → 위치 기반 부서 자동 배정까지 처리하는 웹 서비스의 구현 계획을 수립했다. 1차 운영 규모는 동시 라이브 분석 최대 약 50채널.

`/speckit.plan` 워크플로우를 `Intent-Plan.md`(기술 의도) + `spec.md`(기능 명세) 기반으로 실행하여 Phase 0(연구)·Phase 1(설계/계약) 산출물을 완비했다.

## 2. 아키텍처 결정

- **구조**: `frontend` + `backend` + `ai-worker`(Vision 추론 분리) 3-서비스
- **연동**: 프론트/백 REST API 분리, AI 워커는 큐/HTTP 콜백으로 비동기 연동

| 영역 | 기술 스택 (Intent-Plan.md 반영) |
|------|------|
| 프론트엔드 | Vue 3.4+ / TypeScript 5 / Vite 5 / Pinia 2 |
| 디자인 시스템 | getdesign **airbnb** 프리셋 (`npx getdesign@latest add airbnb`) — 전 화면 일관 |
| 백엔드 | Node.js 20 LTS / Express 4 / TypeScript 5 / mysql2 3 |
| 데이터베이스 | MariaDB |
| 실시간 알림 | WebSocket (대시보드 내 통지, 외부 채널 제외) |
| 인증/권한 | 세션 기반 + 역할 기반 접근제어(RBAC) |
| 배포/인프라 | Docker / Nginx(리버스 프록시·HTTPS) / GitLab CI/CD |

## 3. 게이트 점검 결과

- **헌법 점검**: `.specify/memory/constitution.md` 부재 → 도메인 기본 원칙 게이트(사용자 가치·단순성·관찰가능성·개인정보보안·테스트가능성) 적용. **위반 없음(Pass)**
- **NEEDS CLARIFICATION**: 전부 해소 (Phase 0 연구 8건)

## 4. Phase 0 연구 결정 요약 (research.md)

| # | 항목 | 결정 |
|---|------|------|
| R-1 | 실시간 알림 | WebSocket(양방향 푸시) |
| R-2 | ~50채널 처리 | 워커 풀 + 프레임 샘플링 추론, 큐 분배 |
| R-3 | 개인정보 비식별 | AI 워커가 스냅샷 생성 시점에 번호판·얼굴 마스킹(원본 미보존) |
| R-4 | 지도 시각화 | 좌표 기반 마커·클러스터링 컴포넌트 |
| R-5 | 디자인 | getdesign airbnb 프리셋을 토큰 레이어로 일관 적용 |
| R-6 | 녹화 업로드 | 큐 적재 후 배치 분석, 손상·미지원 형식 거부 |
| R-7 | 인증·권한 | 세션 + RBAC + 구역/배정 스코프 + 감사 로그 |
| R-8 | 부서 배정 | 구역↔부서 매핑 테이블 기반 위치 자동 배정 |

## 5. Phase 1 설계 산출물

| 산출물 | 내용 |
|--------|------|
| `data-model.md` | 엔터티 10종(Region·Department·User·Cctv·Detection·Incident·Report·Case·Notification·AuditLog) + 상태전이 + 보존정책 |
| `contracts/openapi.yaml` | REST API v0.1.0, 엔드포인트 20개(auth·cctvs·detections·reports·cases·notifications·stats·ingest) |
| `quickstart.md` | 로컬 실행 절차 + 수락 시나리오 매핑 검증 |

## 6. 생성 산출물 목록 (`specs/001-smart-road-safety/`)

- [x] `plan.md` — 구현 계획 본문
- [x] `research.md` — Phase 0 연구
- [x] `data-model.md` — 데이터 모델
- [x] `contracts/openapi.yaml` — API 계약
- [x] `quickstart.md` — 빠른 시작 가이드

## 7. 진행 상태 및 다음 단계

- [x] Phase 0: research.md
- [x] Phase 1: data-model.md / contracts / quickstart.md
- [ ] Phase 2: tasks.md — **다음 단계** (`/speckit.tasks`)

**권장 다음 명령**
- `/speckit.tasks` — 의존성 정렬 작업 목록 생성
- `/speckit.analyze` — spec/plan/tasks 정합성 점검

## 8. 결론

계획 단계는 Phase 1까지 정상 완료되었으며 모든 산출물이 `Intent-Plan.md` 기술 의도와 일관됨을 확인했다. 작업 분해(Phase 2)를 진행할 준비가 완료되었다.
