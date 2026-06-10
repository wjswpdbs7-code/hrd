# 데이터 모델 (Data Model): 스마트 도로 안전 관리 서비스

**Date**: 2026-05-30 | **Plan**: [plan.md](./plan.md) | DB: MariaDB

표기: PK=기본키, FK=외래키. 모든 테이블에 `created_at`, `updated_at` 포함(생략 표기).

## 엔터티 개요 (ERD 관계)

```
Region 1──N Department 1──N User
Region 1──N Cctv 1──N Detection N──1 Incident
Detection 1──1 Report 1──1 Case ──N> User(담당자)
User/시스템 ──N> Notification
모든 주요 행위 ──N> AuditLog
```

## 1. Region (구역)
| 필드 | 타입 | 제약 |
|------|------|------|
| id | BIGINT | PK |
| name | VARCHAR(100) | NOT NULL, UNIQUE |
| boundary | TEXT/JSON | 관할 범위(선택) |

## 2. Department (부서)
| 필드 | 타입 | 제약 |
|------|------|------|
| id | BIGINT | PK |
| name | VARCHAR(100) | NOT NULL |
| region_id | BIGINT | FK→Region (자동 배정 매핑) |

- 규칙: Region↔Department 매핑으로 위치 기반 자동 배정(FR-016, R-8).

## 3. User (사용자)
| 필드 | 타입 | 제약 |
|------|------|------|
| id | BIGINT | PK |
| email | VARCHAR(255) | NOT NULL, UNIQUE |
| password_hash | VARCHAR(255) | NOT NULL |
| name | VARCHAR(100) | NOT NULL |
| role | ENUM('admin','operator','field_officer','manager') | NOT NULL |
| department_id | BIGINT | FK→Department, NULL 허용 |
| region_id | BIGINT | FK→Region, NULL 허용(데이터 스코프) |
| is_active | BOOLEAN | DEFAULT true |

- 규칙: role 기반 RBAC, region/department 기준 데이터 스코프(FR-024/025).

## 4. Cctv (영상 소스)
| 필드 | 타입 | 제약 |
|------|------|------|
| id | BIGINT | PK |
| name | VARCHAR(150) | NOT NULL |
| source_type | ENUM('live_stream','recorded_upload') | NOT NULL |
| stream_url | VARCHAR(500) | live_stream 시 사용 |
| latitude | DECIMAL(10,7) | 위치 |
| longitude | DECIMAL(10,7) | 위치 |
| region_id | BIGINT | FK→Region |
| status | ENUM('normal','disconnected','degraded') | DEFAULT 'normal' |
| is_active | BOOLEAN | DEFAULT true |

- 규칙: 두 입력 방식 지원(FR-004). 상태 모니터링(FR-002).

## 5. Detection (탐지 결과)
| 필드 | 타입 | 제약 |
|------|------|------|
| id | BIGINT | PK |
| cctv_id | BIGINT | FK→Cctv |
| incident_id | BIGINT | FK→Incident, NULL 허용 |
| hazard_type | ENUM('pothole','obstacle','waste_tire','damaged_facility') | NOT NULL |
| risk_level | ENUM('high','medium','low') | NOT NULL |
| confidence | DECIMAL(5,4) | 0~1 |
| latitude | DECIMAL(10,7) | |
| longitude | DECIMAL(10,7) | |
| snapshot_url | VARCHAR(500) | 비식별 처리된 이미지(R-3) |
| detected_at | DATETIME | NOT NULL |
| review_status | ENUM('pending','approved','rejected') | DEFAULT 'pending' |
| reject_reason | VARCHAR(255) | rejected 시 |
| reviewed_by | BIGINT | FK→User, NULL 허용 |

- 상태전이: `pending → approved` 또는 `pending → rejected`(사유 필수). 신뢰도 임계치 미만은 자동 `pending`(FR-008).

## 6. Incident (사건)
| 필드 | 타입 | 제약 |
|------|------|------|
| id | BIGINT | PK |
| hazard_type | ENUM(...) | 대표 유형 |
| representative_risk | ENUM('high','medium','low') | |
| latitude / longitude | DECIMAL | 대표 위치 |
| started_at / ended_at | DATETIME | ended_at NULL=진행중 |

- 규칙: 동일 위치·유형 탐지를 그룹화(FR-021, 엣지 케이스).

## 7. Report (신고서)
| 필드 | 타입 | 제약 |
|------|------|------|
| id | BIGINT | PK |
| detection_id | BIGINT | FK→Detection |
| incident_id | BIGINT | FK→Incident, NULL 허용 |
| hazard_type | ENUM(...) | |
| risk_level | ENUM(...) | |
| latitude / longitude | DECIMAL | |
| snapshot_url | VARCHAR(500) | 증빙 |
| occurred_at | DATETIME | 발생시각 |
| department_id | BIGINT | FK→Department(자동 배정) |
| delivery_status | ENUM('pending','delivered','failed') | DEFAULT 'pending' |
| retry_count | INT | DEFAULT 0 |

- 규칙: 승인된 탐지에서 자동 생성(FR-015), 위치 기반 부서 자동 배정·통지(FR-016/017).

## 8. Case (처리건)
| 필드 | 타입 | 제약 |
|------|------|------|
| id | BIGINT | PK |
| report_id | BIGINT | FK→Report, UNIQUE |
| department_id | BIGINT | FK→Department |
| assignee_id | BIGINT | FK→User, NULL 허용 |
| status | ENUM('received','in_progress','completed','rejected') | DEFAULT 'received' |
| result_note | TEXT | 처리 결과 |
| assigned_at / completed_at | DATETIME | |
| processing_seconds | INT | 처리 소요시간(파생) |

- 상태전이: `received → in_progress → completed`(또는 `rejected`). 장시간 미처리 시 에스컬레이션(FR-018/019/020).

## 9. Notification (알림)
| 필드 | 타입 | 제약 |
|------|------|------|
| id | BIGINT | PK |
| target_user_id | BIGINT | FK→User |
| type | ENUM('detection_alert','assignment','escalation','delivery_failed') | NOT NULL |
| ref_type | VARCHAR(50) | 연결 객체 종류 |
| ref_id | BIGINT | 연결 객체 id |
| status | ENUM('unread','read') | DEFAULT 'unread' |
| sent_at | DATETIME | |
| retry_count | INT | DEFAULT 0 |

- 규칙: 대시보드 내 통지(FR-013). 실패 재시도 이력(FR-017).

## 10. AuditLog (감사 로그)
| 필드 | 타입 | 제약 |
|------|------|------|
| id | BIGINT | PK |
| actor_id | BIGINT | FK→User |
| action | VARCHAR(100) | approve/reject/report_create/deliver/status_change 등 |
| target_type | VARCHAR(50) | |
| target_id | BIGINT | |
| occurred_at | DATETIME | NOT NULL |

- 규칙: 주요 행위 기록(FR-027).

## 보존 정책 (FR-028)
- 영상 스냅샷·탐지·신고 데이터에 보존기간 컬럼/정책 적용, 만료분 정기 파기(관리자 설정).
