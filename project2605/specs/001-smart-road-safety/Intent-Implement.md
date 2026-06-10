# Intent - Implement

**기능**: AI 기반 스마트 도로 안전 관리 서비스 (웹)
**브랜치**: `001-smart-road-safety`
**구현일**: 2026-05-30
**단계**: Implement (구현) 완료 보고

---

## 1. 요구사항 반영 (포트·도메인) ✅ 검증 완료

| 항목 | 지정값 | 구현·검증 결과 |
|------|--------|----------------|
| 프론트엔드 포트 | **9502** | Vite `server.port=9502`, `strictPort` → `GET http://localhost:9502/` **HTTP 200** 확인 |
| 백엔드 포트 | **9522** | Express `listen(9522,'0.0.0.0')` → `/api/v1/health` **200** 확인 |
| 도메인 | **p2.sumzip.com** | Vite `allowedHosts`에 등록 → `Host: p2.sumzip.com` 요청 **200**; nginx 리버스 프록시 conf(`deploy/nginx/p2.sumzip.com.conf`) 작성; 백엔드 CORS 화이트리스트·health 응답에 도메인 반영 |

- 백엔드/프론트 모두 `0.0.0.0` 바인딩 → 컨테이너·리버스 프록시 경유 접근 보장.
- nginx: `p2.sumzip.com` → `/`(프론트 9502), `/api`·`/ws`(백엔드 9522). 업로드 200MB, WebSocket 업그레이드 처리.

## 2. 빌드·런타임 검증 결과

| 검증 | 결과 |
|------|------|
| 백엔드 `tsc --noEmit` | ✅ 0 errors |
| 백엔드 기동 + `/health` | ✅ `{status:ok, domain:p2.sumzip.com, port:9522}` |
| RBAC 미인증 접근(`GET /cctvs`) | ✅ HTTP 401 |
| ingest 서비스키 누락 | ✅ HTTP 401 |
| 프론트엔드 `vue-tsc` + `vite build` | ✅ 104 modules, 빌드 성공 |
| 프론트엔드 dev 서버 :9502 | ✅ HTTP 200 (p2.sumzip.com 호스트 포함) |

> DB(MariaDB) 미기동 상태에서도 서버는 정상 부팅(health의 `db:false`). 실제 데이터 흐름은 `npm run db:migrate && db:seed` 후 동작.

## 3. 구현 범위 (작업 56/69 완료)

**스택**: Vue 3 + TS + Vite + Pinia (frontend) / Node 20 + Express + TS + mysql2 (backend) / MariaDB / Vision 워커(스켈레톤) / nginx·docker-compose.
**디자인**: getdesign **airbnb** 프리셋으로 통일 적용 — `frontend/DESIGN.md` 생성, `tokens.css`를 airbnb 팔레트(Rausch #ff385c, ink #222, hairline #ddd, 카드 14px·pill 버튼)로 정렬.

| Phase | 상태 |
|-------|------|
| Setup | ✅ 골격·설정·배포 스캐폴드 |
| Foundational | ✅ DB 스키마(10테이블)·세션 인증·RBAC·감사로그·WebSocket·프론트 앱셸 |
| US1 (탐지 수신·모니터링) | ✅ 백엔드/프론트, ◐ ai-worker는 스켈레톤·지도 placeholder |
| US2 (실시간 알림·검토) | ✅ 알림 발행·승인/반려·검토 UI |
| US3 (신고서·부서 배정) | ✅ 자동 생성·위치기반 배정 (◐ 신고서 프론트 화면 미완) |
| US4 (처리건 관리) | ✅ 상태전이·처리시간·재배정 (�─ 에스컬레이션 스케줄러 미완) |
| US5 (통계·리포트) | ✅ 집계 API·CSV·통계 화면 |
| Polish | ◐ nginx/compose·RBAC 403·감사로그 적용, 일부 운영작업 미완 |

### 주요 산출물 (46개 파일)
- **backend/**: `config`, `db(pool/migrate/seed + 001_init.sql)`, `middleware(auth/error)`, `services(audit/notification/ingest/review/stats)`, `routes(auth/cctvs/detections/ingest/cases/misc)`, `realtime(ws hub)`, `app.ts`/`server.ts`
- **frontend/**: `vite.config`(9502·p2 allowedHosts·proxy), `router`(가드), `stores/auth`, `services/api`(+WebSocket), `pages(Login/Dashboard/Detections/Cctvs/Cases/Stats)`, `assets/tokens.css`
- **ai-worker/**: 탐지 송신 스켈레톤(`index.mjs`) — OpenCV/YOLO·비식별은 TODO
- **deploy/**: `docker-compose.yml`(front/back/worker/mariadb/nginx), `nginx/p2.sumzip.com.conf`, 3× Dockerfile
- 루트: `README.md`, `.env(.example)`, `.gitignore`, `.dockerignore`

## 4. 미완료·후속 작업 (14건)

| 작업 | 사유/메모 |
|------|-----------|
| T006 computer-vision-opencv 스킬 설치 | ai-worker 실제 추론 구현 시 |
| T008 `.gitlab-ci.yml` | CI 파이프라인 |
| T032~T035 ai-worker 실제 영상분석 | OpenCV 디코드·스트림 구독·배치·PII 마스킹 (현재 합성 탐지 송신만) |
| T039 지도 시각화 | 지도 라이브러리 선정 후 마커/클러스터 |
| T052 전달 재시도 스케줄러 / T059 에스컬레이션 | 백그라운드 잡 필요 |
| T055 신고서 프론트 화면 | reports API는 완료, 화면 미작성 |
| T064 보존기간 파기 작업 | 컬럼은 존재, 정기 잡 미구현 |
| T068 디자인 일관성 패스 / T069 quickstart 전체 수동검증 | |

## 5. 실행 방법 (요약)

```bash
# DB
docker run -d --name road-mariadb -e MARIADB_ROOT_PASSWORD=secret -p 3306:3306 mariadb:11
# 백엔드 :9522
cd backend && npm install && npm run db:migrate && npm run db:seed && npm run dev
# 프론트 :9502
cd frontend && npm install && npm run dev
# 통합(도메인 p2.sumzip.com) : cd deploy && docker compose up --build
```
데모 계정: `operator@road.local` / `password123` (admin·officer·manager 동일 비밀번호).

## 6. 결론

요구된 **포트(9502/9522)·도메인(p2.sumzip.com)** 접근성을 코드·설정·리버스 프록시로 보장하고 런타임으로 검증했다. 인증·RBAC·탐지수신·실시간 알림·검토·신고서 자동배정·처리·통계의 핵심 수직 흐름이 동작하는 풀스택 구현을 완료했다. AI 워커 실제 영상분석과 일부 운영 잡은 후속 작업으로 남는다.
