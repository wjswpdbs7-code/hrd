import { pool } from '../db/pool';
import { HttpError } from '../middleware/error';
import { audit } from './audit';
import { notify } from './notification';

// 위치(구역) → 담당 부서 자동 배정 (R-8, FR-016)
async function resolveDepartment(detectionId: number): Promise<number | null> {
  const [rows] = await pool.query<any[]>(
    `SELECT d.cctv_id, c.region_id
       FROM detection d LEFT JOIN cctv c ON c.id = d.cctv_id
      WHERE d.id = ?`,
    [detectionId]
  );
  const regionId = rows[0]?.region_id ?? null;
  if (!regionId) return null;
  const [deps] = await pool.query<any[]>(
    `SELECT id FROM department WHERE region_id = ? ORDER BY id LIMIT 1`,
    [regionId]
  );
  return deps[0]?.id ?? null;
}

// 탐지 승인 → 신고서 자동 생성 + 처리건 생성 + 부서 통지 (FR-014/015/016)
export async function approveDetection(detectionId: number, reviewerId: number) {
  const [rows] = await pool.query<any[]>(`SELECT * FROM detection WHERE id = ?`, [detectionId]);
  const det = rows[0];
  if (!det) throw new HttpError(404, 'detection_not_found');
  if (det.review_status !== 'pending') throw new HttpError(409, 'already_reviewed');

  await pool.query(
    `UPDATE detection SET review_status='approved', reviewed_by=? WHERE id=?`,
    [reviewerId, detectionId]
  );

  const departmentId = await resolveDepartment(detectionId);

  const [rep] = await pool.query<any>(
    `INSERT INTO report
       (detection_id, incident_id, hazard_type, risk_level, latitude, longitude,
        snapshot_url, occurred_at, department_id, delivery_status)
     VALUES (?,?,?,?,?,?,?,?,?, ?)`,
    [
      detectionId, det.incident_id, det.hazard_type, det.risk_level, det.latitude,
      det.longitude, det.snapshot_url, det.detected_at, departmentId,
      departmentId ? 'delivered' : 'failed',
    ]
  );
  const reportId = rep.insertId as number;

  const [cs] = await pool.query<any>(
    `INSERT INTO support_case (report_id, department_id, status, assigned_at)
     VALUES (?,?, 'received', NOW())`,
    [reportId, departmentId]
  );
  const caseId = cs.insertId as number;

  await audit(reviewerId, 'approve', 'detection', detectionId);
  await audit(reviewerId, 'report_create', 'report', reportId);

  if (departmentId) {
    // 부서 담당자(책임자/현장담당)에게 배정 통지
    const [users] = await pool.query<any[]>(
      `SELECT id FROM app_user WHERE department_id = ? AND is_active = 1`,
      [departmentId]
    );
    for (const u of users) {
      await notify({
        targetUserId: u.id,
        type: 'assignment',
        refType: 'case',
        refId: caseId,
        message: `새 신고건 배정: ${det.hazard_type} (${det.risk_level})`,
      });
    }
    await audit(reviewerId, 'deliver', 'report', reportId);
  } else {
    // 배정 부서 미발견 → 전달 실패 기록 (FR-017)
    await pool.query(`UPDATE report SET retry_count = retry_count + 1 WHERE id = ?`, [reportId]);
    await notify({
      targetUserId: null,
      type: 'delivery_failed',
      refType: 'report',
      refId: reportId,
      message: '신고서 부서 배정 실패 — 재시도 필요',
    });
  }

  return { detectionId, reportId, caseId, departmentId };
}

// 탐지 오탐지 반려 (사유 필수) (FR-014)
export async function rejectDetection(detectionId: number, reviewerId: number, reason: string) {
  if (!reason?.trim()) throw new HttpError(400, 'reason_required');
  const [rows] = await pool.query<any[]>(`SELECT review_status FROM detection WHERE id = ?`, [detectionId]);
  if (!rows.length) throw new HttpError(404, 'detection_not_found');
  if (rows[0].review_status !== 'pending') throw new HttpError(409, 'already_reviewed');

  await pool.query(
    `UPDATE detection SET review_status='rejected', reject_reason=?, reviewed_by=? WHERE id=?`,
    [reason, reviewerId, detectionId]
  );
  await audit(reviewerId, 'reject', 'detection', detectionId);
  return { detectionId, status: 'rejected' };
}
