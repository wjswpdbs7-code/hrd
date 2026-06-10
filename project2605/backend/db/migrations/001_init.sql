-- 스마트 도로 안전 관리 서비스 - 초기 스키마 (MariaDB)
-- data-model.md 기준

CREATE TABLE IF NOT EXISTS region (
  id BIGINT PRIMARY KEY AUTO_INCREMENT,
  name VARCHAR(100) NOT NULL UNIQUE,
  boundary TEXT NULL,
  created_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
  updated_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS department (
  id BIGINT PRIMARY KEY AUTO_INCREMENT,
  name VARCHAR(100) NOT NULL,
  region_id BIGINT NULL,
  created_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
  updated_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  CONSTRAINT fk_dept_region FOREIGN KEY (region_id) REFERENCES region(id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS app_user (
  id BIGINT PRIMARY KEY AUTO_INCREMENT,
  email VARCHAR(255) NOT NULL UNIQUE,
  password_hash VARCHAR(255) NOT NULL,
  name VARCHAR(100) NOT NULL,
  role ENUM('admin','operator','field_officer','manager') NOT NULL,
  department_id BIGINT NULL,
  region_id BIGINT NULL,
  is_active BOOLEAN NOT NULL DEFAULT TRUE,
  created_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
  updated_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  CONSTRAINT fk_user_dept FOREIGN KEY (department_id) REFERENCES department(id),
  CONSTRAINT fk_user_region FOREIGN KEY (region_id) REFERENCES region(id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS cctv (
  id BIGINT PRIMARY KEY AUTO_INCREMENT,
  name VARCHAR(150) NOT NULL,
  source_type ENUM('live_stream','recorded_upload') NOT NULL,
  stream_url VARCHAR(500) NULL,
  latitude DECIMAL(10,7) NULL,
  longitude DECIMAL(10,7) NULL,
  region_id BIGINT NULL,
  status ENUM('normal','disconnected','degraded') NOT NULL DEFAULT 'normal',
  is_active BOOLEAN NOT NULL DEFAULT TRUE,
  created_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
  updated_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  CONSTRAINT fk_cctv_region FOREIGN KEY (region_id) REFERENCES region(id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS incident (
  id BIGINT PRIMARY KEY AUTO_INCREMENT,
  hazard_type ENUM('pothole','obstacle','waste_tire','damaged_facility') NOT NULL,
  representative_risk ENUM('high','medium','low') NOT NULL,
  latitude DECIMAL(10,7) NULL,
  longitude DECIMAL(10,7) NULL,
  started_at DATETIME NOT NULL,
  ended_at DATETIME NULL,
  created_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
  updated_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS detection (
  id BIGINT PRIMARY KEY AUTO_INCREMENT,
  cctv_id BIGINT NULL,
  incident_id BIGINT NULL,
  hazard_type ENUM('pothole','obstacle','waste_tire','damaged_facility') NOT NULL,
  risk_level ENUM('high','medium','low') NOT NULL,
  confidence DECIMAL(5,4) NOT NULL,
  latitude DECIMAL(10,7) NULL,
  longitude DECIMAL(10,7) NULL,
  snapshot_url VARCHAR(500) NULL,
  detected_at DATETIME NOT NULL,
  review_status ENUM('pending','approved','rejected') NOT NULL DEFAULT 'pending',
  reject_reason VARCHAR(255) NULL,
  reviewed_by BIGINT NULL,
  retention_until DATETIME NULL,
  created_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
  updated_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  CONSTRAINT fk_det_cctv FOREIGN KEY (cctv_id) REFERENCES cctv(id),
  CONSTRAINT fk_det_incident FOREIGN KEY (incident_id) REFERENCES incident(id),
  CONSTRAINT fk_det_user FOREIGN KEY (reviewed_by) REFERENCES app_user(id),
  INDEX idx_det_detected_at (detected_at),
  INDEX idx_det_status (review_status)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS report (
  id BIGINT PRIMARY KEY AUTO_INCREMENT,
  detection_id BIGINT NOT NULL,
  incident_id BIGINT NULL,
  hazard_type ENUM('pothole','obstacle','waste_tire','damaged_facility') NOT NULL,
  risk_level ENUM('high','medium','low') NOT NULL,
  latitude DECIMAL(10,7) NULL,
  longitude DECIMAL(10,7) NULL,
  snapshot_url VARCHAR(500) NULL,
  occurred_at DATETIME NOT NULL,
  department_id BIGINT NULL,
  delivery_status ENUM('pending','delivered','failed') NOT NULL DEFAULT 'pending',
  retry_count INT NOT NULL DEFAULT 0,
  retention_until DATETIME NULL,
  created_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
  updated_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  CONSTRAINT fk_report_det FOREIGN KEY (detection_id) REFERENCES detection(id),
  CONSTRAINT fk_report_dept FOREIGN KEY (department_id) REFERENCES department(id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS support_case (
  id BIGINT PRIMARY KEY AUTO_INCREMENT,
  report_id BIGINT NOT NULL UNIQUE,
  department_id BIGINT NULL,
  assignee_id BIGINT NULL,
  status ENUM('received','in_progress','completed','rejected') NOT NULL DEFAULT 'received',
  result_note TEXT NULL,
  assigned_at DATETIME NULL,
  completed_at DATETIME NULL,
  processing_seconds INT NULL,
  created_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
  updated_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  CONSTRAINT fk_case_report FOREIGN KEY (report_id) REFERENCES report(id),
  CONSTRAINT fk_case_dept FOREIGN KEY (department_id) REFERENCES department(id),
  CONSTRAINT fk_case_user FOREIGN KEY (assignee_id) REFERENCES app_user(id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS notification (
  id BIGINT PRIMARY KEY AUTO_INCREMENT,
  target_user_id BIGINT NULL,
  type ENUM('detection_alert','assignment','escalation','delivery_failed') NOT NULL,
  ref_type VARCHAR(50) NULL,
  ref_id BIGINT NULL,
  message VARCHAR(500) NULL,
  status ENUM('unread','read') NOT NULL DEFAULT 'unread',
  sent_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
  retry_count INT NOT NULL DEFAULT 0,
  CONSTRAINT fk_noti_user FOREIGN KEY (target_user_id) REFERENCES app_user(id),
  INDEX idx_noti_target (target_user_id, status)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS audit_log (
  id BIGINT PRIMARY KEY AUTO_INCREMENT,
  actor_id BIGINT NULL,
  action VARCHAR(100) NOT NULL,
  target_type VARCHAR(50) NULL,
  target_id BIGINT NULL,
  occurred_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
  CONSTRAINT fk_audit_user FOREIGN KEY (actor_id) REFERENCES app_user(id),
  INDEX idx_audit_occurred (occurred_at)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
