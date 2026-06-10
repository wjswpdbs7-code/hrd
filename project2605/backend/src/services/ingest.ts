import { pool } from '../db/pool';
import { config } from '../config';
import { notify } from './notification';
import { HazardType, RiskLevel } from '../models/types';

export interface IngestInput {
  cctv_id: number;
  hazard_type: HazardType;
  risk_level: RiskLevel;
  confidence: number;
  latitude?: number;
  longitude?: number;
  snapshot_url: string; // 비식별 처리된 이미지 (R-3)
  detected_at: string;
}

// 동일 위치(±) · 동일 유형의 진행중 사건 탐색 → 그룹화 (FR-021)
async function findOrCreateIncident(input: IngestInput): Promise<number> {
  const [rows] = await pool.query<any[]>(
    `SELECT id FROM incident
      WHERE hazard_type = ? AND ended_at IS NULL
        AND ABS(IFNULL(latitude,0) - ?) < 0.0005
        AND ABS(IFNULL(longitude,0) - ?) < 0.0005
      ORDER BY started_at DESC LIMIT 1`,
    [input.hazard_type, input.latitude ?? 0, input.longitude ?? 0]
  );
  if (rows.length) return rows[0].id;
  const [r] = await pool.query<any>(
    `INSERT INTO incident (hazard_type, representative_risk, latitude, longitude, started_at)
     VALUES (?,?,?,?,?)`,
    [input.hazard_type, input.risk_level, input.latitude ?? null, input.longitude ?? null, input.detected_at]
  );
  return r.insertId;
}

// AI 워커 탐지 수신: 임계치 미만 → pending, 중복 → incident 묶음 (FR-004~008)
export async function ingestDetection(input: IngestInput) {
  const incidentId = await findOrCreateIncident(input);
  const belowThreshold = input.confidence < config.confidenceThreshold;

  const [r] = await pool.query<any>(
    `INSERT INTO detection
      (cctv_id, incident_id, hazard_type, risk_level, confidence, latitude, longitude,
       snapshot_url, detected_at, review_status)
     VALUES (?,?,?,?,?,?,?,?,?, 'pending')`,
    [
      input.cctv_id,
      incidentId,
      input.hazard_type,
      input.risk_level,
      input.confidence,
      input.latitude ?? null,
      input.longitude ?? null,
      input.snapshot_url,
      input.detected_at,
    ]
  );
  const detectionId = r.insertId as number;

  // 임계치 이상 & 고/중 위험 → 운영자에게 실시간 알림 (임계치 미만은 검토대기로만 분류)
  if (!belowThreshold) {
    await notify({
      targetUserId: null, // 운영자 전체 (단순화: 브로드캐스트)
      type: 'detection_alert',
      refType: 'detection',
      refId: detectionId,
      message: `[${input.risk_level}] ${input.hazard_type} 탐지 (신뢰도 ${input.confidence})`,
    });
  }

  return { detectionId, incidentId, pendingReason: belowThreshold ? 'below_threshold' : null };
}
