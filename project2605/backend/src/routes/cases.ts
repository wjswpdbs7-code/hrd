import { Router } from 'express';
import { pool } from '../db/pool';
import { requireAuth, requireRole } from '../middleware/auth';
import { HttpError } from '../middleware/error';
import { audit } from '../services/audit';
import { notify } from '../services/notification';

const router = Router();
const asyncH = (fn: (req: import("express").Request, res: import("express").Response, next: import("express").NextFunction) => unknown) => (req: import("express").Request, res: import("express").Response, next: import("express").NextFunction) => Promise.resolve(fn(req, res, next)).catch(next);

// 처리건 목록 (배정/구역 스코프) — FR-018/025
router.get('/', requireAuth, asyncH(async (req, res) => {
  const u = req.session.user!;
  const where: string[] = [];
  const args: any[] = [];
  if (req.query.status) { where.push('sc.status = ?'); args.push(req.query.status); }
  // 데이터 스코프: 현장담당자는 본인 배정 또는 소속 부서 건만
  if (u.role === 'field_officer') { where.push('(sc.assignee_id = ? OR sc.department_id = ?)'); args.push(u.id, u.department_id); }
  else if (u.role === 'manager') { where.push('sc.department_id = ?'); args.push(u.department_id); }
  const w = where.length ? `WHERE ${where.join(' AND ')}` : '';
  const [rows] = await pool.query(`SELECT sc.* FROM support_case sc ${w} ORDER BY sc.id DESC`, args);
  res.json(rows);
}));

// 처리 상태 변경/완료 보고 (field_officer) — FR-018/019
router.patch('/:id/status', requireAuth, requireRole('field_officer', 'manager', 'admin'), asyncH(async (req, res) => {
  const id = Number(req.params.id);
  const { status, result_note } = req.body ?? {};
  if (!['in_progress', 'completed', 'rejected'].includes(status)) throw new HttpError(400, 'invalid_status');
  const completedAt = status === 'completed' ? 'NOW()' : 'completed_at';
  const procSec = status === 'completed'
    ? 'TIMESTAMPDIFF(SECOND, assigned_at, NOW())' : 'processing_seconds';
  await pool.query(
    `UPDATE support_case SET status=?, result_note=COALESCE(?, result_note),
       completed_at=${completedAt}, processing_seconds=${procSec} WHERE id=?`,
    [status, result_note ?? null, id]
  );
  await audit(req.session.user!.id, 'status_change', 'case', id);
  const [rows] = await pool.query<any[]>(`SELECT * FROM support_case WHERE id = ?`, [id]);
  if (!rows.length) throw new HttpError(404, 'case_not_found');
  res.json(rows[0]);
}));

// 담당자 재배정 (manager) — FR-016
router.patch('/:id/assign', requireAuth, requireRole('manager', 'admin'), asyncH(async (req, res) => {
  const id = Number(req.params.id);
  const assigneeId = Number(req.body?.assignee_id);
  await pool.query(`UPDATE support_case SET assignee_id=?, assigned_at=NOW() WHERE id=?`, [assigneeId, id]);
  await audit(req.session.user!.id, 'assign', 'case', id);
  await notify({ targetUserId: assigneeId, type: 'assignment', refType: 'case', refId: id, message: '신고건이 배정되었습니다.' });
  res.json({ id, assignee_id: assigneeId });
}));

export default router;
