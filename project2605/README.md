# 스마트 도로 안전 관리 서비스

공공 CCTV 영상을 AI로 분석해 도로 위험요소(포트홀·낙하물·폐타이어·파손 시설물)를 탐지하고,
대시보드 알림 → 신고서 자동 생성 → 위치 기반 부서 배정까지 처리하는 웹 서비스.

## 네트워크 (요구사항)

| 구성 | 포트 | 접근 |
|------|------|------|
| 프론트엔드(Vue3/Vite) | **9502** | http://localhost:9502 |
| 백엔드(Express API) | **9522** | http://localhost:9522/api/v1 |
| 도메인 | **p2.sumzip.com** | http://p2.sumzip.com (nginx → 9502/9522) |
| MariaDB | 3306 | |

- 백엔드는 `0.0.0.0:9522` 바인딩 + CORS 화이트리스트(`p2.sumzip.com`, `localhost:9502`).
- 프론트엔드 Vite는 `0.0.0.0:9502` + `allowedHosts: p2.sumzip.com`, `/api`·`/ws`를 백엔드로 프록시.
- nginx(`deploy/nginx/p2.sumzip.com.conf`)가 `p2.sumzip.com`을 프론트/백엔드로 리버스 프록시.

## 빠른 시작 (로컬)

```bash
cp .env.example .env            # 필요시 값 수정

# 1) DB (Docker 예시)
docker run -d --name road-mariadb -e MARIADB_ROOT_PASSWORD=secret -p 3306:3306 mariadb:11

# 2) 백엔드 (:9522)
cd backend && npm install && npm run db:migrate && npm run db:seed && npm run dev

# 3) 프론트엔드 (:9502)
cd frontend && npm install && npm run dev
# (선택) getdesign 프리셋: npx getdesign@latest add airbnb

# 4) AI 워커 (데모 탐지 송신)
cd ai-worker && npm install && npm start
```

브라우저에서 **http://localhost:9502** 접속 → 데모 계정 `operator@road.local` / `password123`.

## 통합 실행 (도메인 포함)

```bash
cd deploy && docker compose up --build
# /etc/hosts 에 'p2.sumzip.com' → 서버 IP 매핑 시 http://p2.sumzip.com 으로 접근
```

## 구조

```
backend/    Express + mysql2 (auth/RBAC/감사로그, cctv·detection·ingest·report·case·stats, WebSocket)
frontend/   Vue3 + Vite + Pinia (로그인·대시보드·탐지·CCTV·처리건·통계)
ai-worker/  Vision 추론 워커 스켈레톤 (OpenCV/YOLO TODO) → /ingest/detections
deploy/     docker-compose + nginx(p2.sumzip.com) + Dockerfile
specs/001-smart-road-safety/  spec·plan·tasks·data-model·contracts
```

## 데모 계정 (seed)

| 역할 | 이메일 | 비밀번호 |
|------|--------|----------|
| admin | admin@road.local | password123 |
| operator | operator@road.local | password123 |
| field_officer | officer@road.local | password123 |
| manager | manager@road.local | password123 |
