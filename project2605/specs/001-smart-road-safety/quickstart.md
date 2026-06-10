# 빠른 시작 (Quickstart): 스마트 도로 안전 관리 서비스

**Date**: 2026-05-30 | **Plan**: [plan.md](./plan.md)

개발자가 로컬에서 서비스를 실행하고 핵심 흐름을 검증하기 위한 절차.

## 사전 요구사항
- Node.js 20 LTS, npm
- MariaDB (로컬 또는 Docker)
- Docker / Docker Compose (통합 실행 시)

## 1. 디자인 시스템 도입
```bash
# 프론트엔드 디렉터리에서 getdesign airbnb 프리셋 추가
cd frontend && npx getdesign@latest add airbnb
```

## 2. 데이터베이스
```bash
# MariaDB 기동(예: Docker)
docker run -d --name road-mariadb -e MARIADB_ROOT_PASSWORD=secret -p 3306:3306 mariadb:latest
# 스키마 마이그레이션
cd backend && npm run db:migrate
```

## 3. 백엔드
```bash
cd backend
npm install
cp .env.example .env   # DB 접속정보, 세션 시크릿 설정
npm run dev            # http://localhost:3000/api/v1
```

## 4. 프론트엔드
```bash
cd frontend
npm install
npm run dev            # http://localhost:5173
```

## 5. AI 분석 워커
```bash
cd ai-worker
# 라이브 스트림 구독 또는 녹화 파일 처리 → 비식별 스냅샷 생성 후
# POST /api/v1/ingest/detections 로 탐지 결과 전송
npm run dev   # (또는 해당 런타임 기동)
```

## 6. 통합 실행 (Docker Compose)
```bash
cd deploy && docker compose up --build
# Nginx 리버스 프록시(HTTPS) → frontend / backend / ai-worker / mariadb
```

## 핵심 흐름 검증 (수락 시나리오 매핑)
1. 운영자 로그인 → 대시보드에서 CCTV 상태·최근 탐지 확인 (FR-009)
2. 워커가 `POST /ingest/detections`로 포트홀 탐지 전송 → 30초 내 대시보드 알림 (SC-001, FR-013)
3. 탐지 상세 확인 후 `POST /detections/{id}/approve` → 신고서 자동 생성·부서 자동 배정 (FR-015/016)
4. 오탐지는 `POST /detections/{id}/reject`(사유) → 통계 반영 (FR-014)
5. 담당자 `PATCH /cases/{id}/status`로 처리 완료 → 처리시간 기록 (FR-018/019)
6. 신뢰도 임계치 미만 탐지는 자동 `pending`(검토 대기)로 분류 (FR-008)
7. 스냅샷은 비식별(마스킹) 상태로만 저장·표시 (FR-026, SC-007)

## 권한 검증
- 역할별(admin/operator/field_officer/manager) 접근 제어 및 관할 구역 스코프 확인 (FR-024/025)
