# 작업 목록 (Tasks): AI 기반 스마트 도로 안전 관리 서비스

**Branch**: `001-smart-road-safety` | **Date**: 2026-05-30
**Input**: [plan.md](./plan.md), [spec.md](./spec.md), [data-model.md](./data-model.md), [contracts/openapi.yaml](./contracts/openapi.yaml), [research.md](./research.md), [quickstart.md](./quickstart.md), [Intent-Tasks.md](./Intent-Tasks.md)

## 범례 (Legend)
- **[P]**: 다른 파일을 다루어 **병렬 실행 가능**한 작업 (같은 파일은 순차).
- **[USx]**: 해당 작업이 속한 사용자 스토리.
- 경로는 모두 `project2605/` 기준 절대 경로 의미.
- **테스트**: spec.md에 TDD/테스트 요구가 명시되지 않아 전용 테스트 작업은 생성하지 않음(선택). 검증은 Phase 8의 quickstart 수동 검증으로 대체.

## 의도 문서 충돌·검토 (Intent-Tasks.md)
1. **디자인 프리셋 통일 완료(✅)**: `Intent-Tasks.md`의 `airtable` → **`airbnb`로 통일**(plan.md/research.md와 일치). `npx getdesign@latest add airbnb` 적용 완료(`frontend/DESIGN.md`), 디자인 토큰(`tokens.css`)을 airbnb 팔레트(Rausch #ff385c, ink #222, hairline #ddd, 14px 카드)로 정렬.
2. **ros2-robotics 스킬**: `Intent-Tasks.md`에 로봇 운용(ROS2) 스킬 설치가 언급되나, 본 CCTV 도로안전 웹서비스 범위(spec.md)와 직접 연관이 없음. → 핵심 작업에서 제외, 필요 시 별도 확인.
3. **인증 방식**: `Intent-Tasks.md`의 Authentication 스킬은 JWT/OAuth/세션을 모두 언급하나, `plan.md`/`research.md(R-7)`는 **세션 기반 RBAC** 확정. → 세션 기반으로 구현(T017).

---

## Phase 1: Setup (공유 인프라 초기화)

- [X] **T001** [P] 모노레포 디렉터리 골격 생성: `frontend/`, `backend/`, `ai-worker/`, `deploy/` 및 루트 `README.md`, `.gitignore`.
- [X] **T002** [P] `backend/` 초기화 — Node 20 LTS + TypeScript 5 + Express 4 + mysql2 3, `tsconfig.json`, ESLint/Prettier, npm scripts(`dev`/`build`/`db:migrate`).
- [X] **T003** [P] `frontend/` 초기화 — Vue 3.4 + TypeScript 5 + Vite 5 + Pinia 2 + vue-router, ESLint/Prettier.
- [X] **T004** [P] `ai-worker/` 초기화 — 영상처리 런타임(OpenCV 기반) 프로젝트 골격 및 실행 스크립트.
- [X] **T005** `frontend/`에 디자인 시스템 도입 — `npx getdesign@latest add airbnb` 실행(`DESIGN.md` 생성) 후 디자인 토큰(`tokens.css`)을 airbnb 팔레트로 단일 소스화. ✅ 완료
- [ ] **T006** [P] OpenCV 스킬 설치 — `npx skills add https://github.com/mindrally/skills --skill computer-vision-opencv` (ai-worker 영상처리 구현 참고용, `Intent-Tasks.md`).
- [X] **T007** [P] `deploy/` 골격 — `docker-compose.yml`(frontend/backend/ai-worker/mariadb/nginx 스텁), `.env.example`, `nginx/` 리버스 프록시 conf 스텁.
- [ ] **T008** [P] `deploy/.gitlab-ci.yml` 스텁 — lint/build 스테이지(GitLab CI/CD).
- [X] **T009** [P] 공통 설정/환경 로더 및 API base URL 규약(`/api/v1`) 문서화 — `backend/src/config`, `frontend/src/services/api`.

---

## Phase 2: Foundational (모든 스토리의 선행 차단 작업)

> ⚠️ 이 단계가 완료되어야 어떤 사용자 스토리도 시작할 수 있다.

- [X] **T010** mysql2 커넥션 풀 + 마이그레이션 러너 구성 — `backend/src/db/`.
- [X] **T011** 마이그레이션: `Region`, `Department` 테이블(FK Region→Department) — `backend/db/migrations/`.
- [X] **T012** 마이그레이션: `User` 테이블(role ENUM, department/region FK, password_hash, is_active).
- [X] **T013** 마이그레이션: `Cctv`, `Incident`, `Detection` 테이블(ENUM·FK·인덱스).
- [X] **T014** 마이그레이션: `Report`, `Case`, `Notification`, `AuditLog` 테이블 + 보존기간 컬럼(FR-028).
- [X] **T015** 시드 스크립트 — 기본 Region/Department, admin 계정 — `backend/db/seed`.
- [X] **T016** Express 앱 부트스트랩 + 전역 에러 핸들러 + 요청 로깅 — `backend/src/app.ts`.
- [X] **T017** 세션 기반 인증(미들웨어·비밀번호 해시) + `/auth/login`·`/auth/logout`·`/auth/me` — `backend/src/routes/auth`, `middleware/auth`.
- [X] **T018** RBAC 미들웨어(역할 게이트) + 데이터 스코프(region/department) 헬퍼 — `backend/src/middleware/rbac` (FR-024/025).
- [X] **T019** 감사 로그 서비스/미들웨어(AuditLog 기록) — `backend/src/services/audit` (FR-027).
- [X] **T020** WebSocket 실시간 서버 + 사용자별 채널 구독(알림 발행 기반) — `backend/src/realtime` (R-1).
- [X] **T021** [P] `frontend/` 앱 셸 — router, Pinia, 레이아웃, 디자인 토큰 적용, API 클라이언트, 인증 스토어, 로그인 화면, 라우트 가드.
- [X] **T022** [P] `frontend/` 공통 컴포넌트(데이터 테이블/필터/위험도 배지/지도 래퍼) — 디자인 토큰 기반.

**Checkpoint**: 로그인·권한·DB·실시간 채널 동작 → 사용자 스토리 착수 가능.

---

## Phase 3: User Story 1 (P1) — CCTV 관리 + AI 탐지 수신 + 모니터링 대시보드 🎯 MVP

**목표**: CCTV를 등록하고, AI 워커가 위험요소를 탐지·수신하며, 운영자가 대시보드/지도/이력에서 탐지 현황을 확인한다.
**독립 테스트 기준**: 워커가 `POST /ingest/detections`로 포트홀 탐지를 보내면 30초 내 대시보드·지도·이력에 표시되고, 임계치 미만은 `pending`으로 분류된다(SC-001, FR-008).

### Backend
- [X] **T023** [P] [US1] `Cctv` 모델/리포지토리(mysql2) — `backend/src/repositories/cctv`.
- [X] **T024** [US1] `Cctv` 서비스 — 등록/수정/비활성, 스트림 상태 모니터링(normal/disconnected/degraded) (FR-001/002).
- [X] **T025** [US1] CCTV 엔드포인트 — `GET /cctvs`, `POST /cctvs`(admin), `PATCH /cctvs/{id}`(admin).
- [X] **T026** [US1] 녹화 업로드 — `POST /cctvs/recordings`(multipart) + 배치 큐 적재, 손상/미지원 형식 거부(415) (FR-004, R-6).
- [X] **T027** [P] [US1] `Detection`·`Incident` 모델/리포지토리 — `backend/src/repositories/detection`.
- [X] **T028** [US1] Ingest 서비스 — 신뢰도 임계치 미만→`pending`(FR-008), 동일 위치·유형 중복→`Incident` 그룹화(FR-021), 비식별 스냅샷 저장(FR-003).
- [X] **T029** [US1] Ingest 엔드포인트 — `POST /ingest/detections`(서비스 인증) (FR-004~007).
- [X] **T030** [US1] Detection 조회 서비스 — 기간·구역·유형·위험도·상태 검색/필터/정렬/페이지(FR-011).
- [X] **T031** [US1] Detection 엔드포인트 — `GET /detections`, `GET /detections/{id}` (FR-012).

### AI Worker (영상 분석)
- [ ] **T032** [P] [US1] OpenCV 영상 디코드 + 프레임 샘플링 파이프라인 — `ai-worker/src/pipeline` (R-2, T006 스킬 참조).
- [ ] **T033** [US1] 라이브 스트림 구독 — 워커 풀에 ~50채널 분배, 큐 기반 작업 분배(SC-009).
- [ ] **T034** [US1] 녹화 파일 배치 처리 컨슈머 — 진행 상태(대기/처리중/완료/실패) 노출.
- [ ] **T035** [US1] PII 비식별 — 번호판·얼굴 검출·마스킹 후 스냅샷 생성(원본 미보존) (FR-026, SC-007, R-3).
- [X] **T036** [US1] 탐지 결과 전송 클라이언트 — 분류·신뢰도·위치·비식별 스냅샷 URL → `POST /ingest/detections`.

### Frontend
- [X] **T037** [P] [US1] 탐지/CCTV Pinia 스토어 + API 서비스 — `frontend/src/stores`, `services`.
- [X] **T038** [US1] 대시보드 페이지 — CCTV 분석 상태 + 최근 탐지 요약(FR-009).
- [ ] **T039** [US1] 지도 기반 탐지 위치 시각화 — 마커/클러스터(FR-010, R-4).
- [X] **T040** [US1] 탐지 이력 목록(검색/필터/정렬) + 상세 패널(스냅샷·위험도·신뢰도·위치·이력) (FR-011/012).
- [X] **T041** [US1] CCTV 관리 화면(admin) — 등록/수정/비활성/상태 표시.

**Checkpoint US1**: 탐지 수집→대시보드/지도/이력 표시까지 독립 동작(MVP 후보).

---

## Phase 4: User Story 2 (P1) — 실시간 알림 + 탐지 검토(승인/반려)

**목표**: 임계치 이상 탐지 시 대시보드 내 실시간 알림을 띄우고, 운영자가 승인 또는 오탐지 반려한다.
**독립 테스트 기준**: 고위험 탐지 수신 시 운영자 화면에 실시간 알림이 뜨고, 승인 시 `approved`·반려 시 사유와 함께 `rejected`로 기록되며 통계 오탐지에 반영된다(FR-013/014).

- [X] **T042** [P] [US2] `Notification` 모델/리포지토리/서비스 — `backend/src/repositories/notification`.
- [X] **T043** [US2] 알림 발행 — 임계치 이상 탐지 시 `detection_alert` WebSocket 푸시 + Notification 저장(FR-013). *(T020/T028 의존)*
- [X] **T044** [US2] 검토 서비스 — approve(→`approved`+감사로그), reject(사유 필수+감사로그) — `backend/src/services/review` (FR-014).
- [X] **T045** [US2] 엔드포인트 — `POST /detections/{id}/approve`, `POST /detections/{id}/reject`.
- [X] **T046** [US2] 알림 엔드포인트 — `GET /notifications`, `POST /notifications/{id}/read`.
- [X] **T047** [P] [US2] frontend 알림 센터 — WebSocket 실시간 수신/배지/읽음 처리.
- [X] **T048** [US2] 탐지 검토 UI — 승인/반려(사유 입력) + 실시간 목록 갱신.

**Checkpoint US2**: 탐지→실시간 알림→승인/반려까지 완결(실사용 가능한 핵심 루프 완성).

---

## Phase 5: User Story 3 (P2) — 신고서 자동 생성 + 부서 자동 배정·전달

**목표**: 승인된 탐지로 신고서를 자동 생성하고 위치 기반으로 관할 부서에 자동 배정·통지한다.
**독립 테스트 기준**: 탐지 승인 시 위치·유형·위험도·증빙이 채워진 신고서가 생성되고, 위치 구역에 매핑된 부서로 배정·통지되며, 통지 실패 시 재시도된다(FR-015/016/017, SC-010).

- [X] **T049** [P] [US3] `Report`·`Case` 모델/리포지토리 — `backend/src/repositories/report`.
- [X] **T050** [US3] 위치→부서 자동 배정 서비스 — Region↔Department 매핑 기반(R-8, FR-016).
- [X] **T051** [US3] 신고서 자동 생성 서비스 — approve 시 Report 생성 + Case 생성 + 담당 부서 assignment 통지(FR-015/016).
- [ ] **T052** [US3] 전달 실패 재시도 — `delivery_status`/`retry_count` 기록, `delivery_failed` 알림(FR-017, SC-010).
- [X] **T053** [US3] approve 엔드포인트에 신고서 생성 훅 연결 — 응답 Report 반환(T045 확장).
- [X] **T054** [US3] reports 엔드포인트 — `GET /reports`, `GET /reports/{id}`.
- [ ] **T055** [P] [US3] frontend 신고서 목록/상세 화면.

**Checkpoint US3**: 승인→신고서→부서 배정·통지(재시도 포함) 자동화 완결.

---

## Phase 6: User Story 4 (P2) — 처리건 처리·이력 관리

**목표**: 담당자가 배정 건을 처리·완료 보고하고, 장시간 미처리 건은 에스컬레이션한다.
**독립 테스트 기준**: 담당자가 `PATCH /cases/{id}/status`로 완료하면 상태·처리 소요시간이 기록되고, 미처리 방치 시 상위 책임자에게 에스컬레이션 알림이 발생한다(FR-018/019/020).

- [X] **T056** [P] [US4] Case 서비스 — 상태전이(received→in_progress→completed/rejected), `processing_seconds` 계산(FR-018/019).
- [X] **T057** [US4] cases 엔드포인트 — `GET /cases`(배정/구역 스코프), `PATCH /cases/{id}/status`(field_officer).
- [X] **T058** [US4] 재배정 엔드포인트 — `PATCH /cases/{id}/assign`(manager).
- [ ] **T059** [US4] 에스컬레이션 스케줄러 — 장시간 미처리→`escalation` 알림(FR-020).
- [X] **T060** [P] [US4] frontend 처리건 관리 화면 — 담당자 처리/완료 보고 + 책임자 배정·현황.

**Checkpoint US4**: 신고건의 접수→처리→완료/에스컬레이션 수명주기 관리 완결.

---

## Phase 7: User Story 5 (P3) — 통계·리포트

**목표**: 구역·기간·유형별 탐지/처리 통계와 리포트 내보내기를 제공한다.
**독립 테스트 기준**: `GET /stats/summary`가 탐지건수·처리율·평균 처리시간·오탐지율을 반환하고, `GET /stats/export`로 CSV를 내려받을 수 있다(FR-022/023).

- [X] **T061** [P] [US5] 통계 집계 서비스 — 탐지건수/처리율/평균 처리시간/오탐지율(구역·기간·유형) (FR-022).
- [X] **T062** [US5] stats 엔드포인트 — `GET /stats/summary`, `GET /stats/export`(CSV) (FR-023).
- [X] **T063** [P] [US5] frontend 통계 대시보드(차트) + 리포트 내보내기 버튼.

**Checkpoint US5**: 데이터 기반 의사결정용 통계·리포트 제공.

---

## Phase 8: Polish & Cross-Cutting (마무리·교차 관심사)

- [ ] **T064** 보존기간 정책 적용 + 만료 데이터 정기 파기 작업(FR-028).
- [X] **T065** 감사 로그 커버리지 점검 — 승인/반려/신고서 생성·전달/상태 변경 전 행위 기록 확인(FR-027).
- [X] **T066** 전역 에러/검증/권한 거부(403) 응답 표준화 — 타 구역 접근 거부 검증(수락 시나리오 7, FR-025).
- [X] **T067** deploy 마무리 — docker-compose 통합 기동, nginx HTTPS 리버스 프록시, `.gitlab-ci.yml` 배포 스테이지.
- [ ] **T068** 디자인 일관성 패스 — getdesign 토큰을 대시보드/목록/지도/통계/관리 전 화면에 일관 적용 점검(R-5).
- [ ] **T069** `quickstart.md` 수락 시나리오 수동 검증(7개 핵심 흐름) — SC-001/004/007 등 확인.

---

## 의존성 그래프 (Dependencies)

```
Setup(P1) → Foundational(P2) → ┬─ US1(P3) ─ MVP
                               ├─ US2(P4)  [T043←T020,T028 | T044←T028]
                               ├─ US3(P5)  [T051,T053←US2 approve]
                               ├─ US4(P6)  [T056←US3 Case 생성]
                               └─ US5(P7)  [집계←US1~US4 데이터]
모든 스토리 완료 → Polish(P8)
```

- **US1**은 Foundational 완료 후 독립 진행 가능(MVP).
- **US2**는 US1의 탐지 수신(T028)·실시간 채널(T020)에 의존.
- **US3**은 US2의 승인(approve) 경로에 신고서 생성 훅을 연결(T053).
- **US4**는 US3에서 생성된 Case에 의존.
- **US5**는 US1~US4 누적 데이터에 의존(가장 마지막).

## 병렬 실행 예시 (Parallel Examples)

- **Setup**: T001~T004, T006~T009 동시(서로 다른 서비스/파일).
- **Foundational**: 백엔드(T010~T020) 진행과 동시에 프론트 셸 T021/T022 병렬.
- **US1**: 백엔드 트랙(T023·T027 [P] 시작) ∥ ai-worker 트랙(T032 [P]) ∥ 프론트 트랙(T037 [P]) 3트랙 병행.
- **US2**: T042 [P], T047 [P] 선행 가능.
- **스토리 간**: 팀이 충분하면 US1 완료 후 US3·US4 백엔드와 US5 통계 화면을 부분 병렬 가능(단 데이터 의존 주의).

## 구현 전략 (Implementation Strategy)

1. **MVP 우선**: Phase 1+2+**US1**까지 완료 → "탐지가 보이는" 최소 제품. 단독 데모/검증 가능.
2. **핵심 루프 완성**: **US2** 추가 → 알림·검토까지 실사용 가능한 운영 루프.
3. **자동화 확장**: **US3→US4** → 신고서·부서 배정·처리 수명주기 자동화.
4. **인사이트**: **US5** → 통계·리포트.
5. **운영 견고화**: Phase 8 → 보존정책·감사·배포·디자인 일관성.

각 스토리 Checkpoint에서 독립적으로 통합·검증 후 다음 스토리로 진행한다.

---

## 요약 (Summary)

| 구분 | 작업 수 |
|------|---------|
| Phase 1 Setup | 9 (T001–T009) |
| Phase 2 Foundational | 13 (T010–T022) |
| US1 (P1, MVP) | 19 (T023–T041) |
| US2 (P1) | 7 (T042–T048) |
| US3 (P2) | 7 (T049–T055) |
| US4 (P2) | 5 (T056–T060) |
| US5 (P3) | 3 (T061–T063) |
| Phase 8 Polish | 6 (T064–T069) |
| **합계** | **69** |

- **MVP 권장 범위**: Phase 1 + Phase 2 + US1 (T001–T041).
- **병렬 기회**: 서비스(frontend/backend/ai-worker) 3트랙 분리로 Setup·Foundational·US1에서 대규모 병렬 가능.
- **테스트**: 미요청 → 전용 테스트 작업 없음. 필요 시 `/speckit.tasks`에 TDD 요청으로 재생성 가능.
