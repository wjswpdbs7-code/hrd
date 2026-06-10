import { Router } from 'express';
import { pool } from '../db/pool';
import { requireAuth, requireRole } from '../middleware/auth';
import { HttpError } from '../middleware/error';
import { approveDetection, rejectDetection } from '../services/review';

const router = Router();
const asyncH = (fn: (req: import("express").Request, res: import("express").Response, next: import("express").NextFunction) => unknown) => (req: import("express").Request, res: import("express").Response, next: import("express").NextFunction) => Promise.resolve(fn(req, res, next)).catch(next);

// 탐지 이력 검색/필터/정렬/페이지 — FR-011
router.get('/', requireAuth, asyncH(async (req, res) => {
  const { from, to, region_id, hazard_type, risk_level, review_status } = req.query;
  const page = Math.max(1, Number(req.query.page) || 1);
  const size = 20;
  const where: string[] = [];
  const args: any[] = [];
  if (from) { where.push('d.detected_at >= ?'); args.push(from); }
  if (to) { where.push('d.detected_at <= ?'); args.push(to); }
  if (region_id) { where.push('c.region_id = ?'); args.push(Number(region_id)); }
  if (hazard_type) { where.push('d.hazard_type = ?'); args.push(hazard_type); }
  if (risk_level) { where.push('d.risk_level = ?'); args.push(risk_level); }
  if (review_status) { where.push('d.review_status = ?'); args.push(review_status); }
  const w = where.length ? `WHERE ${where.join(' AND ')}` : '';

  const [cnt] = await pool.query<any[]>(
    `SELECT COUNT(*) AS total FROM detection d LEFT JOIN cctv c ON c.id=d.cctv_id ${w}`, args);
  const [items] = await pool.query<any[]>(
    `SELECT d.* FROM detection d LEFT JOIN cctv c ON c.id=d.cctv_id ${w}
      ORDER BY d.detected_at DESC LIMIT ? OFFSET ?`,
    [...args, size, (page - 1) * size]);
  res.json({ items, page, total: Number(cnt[0].total) });
}));

// 탐지 상세 — FR-012
router.get('/:id', requireAuth, asyncH(async (req, res) => {
  const [rows] = await pool.query<any[]>(`SELECT * FROM detection WHERE id = ?`, [Number(req.params.id)]);
  if (!rows.length) throw new HttpError(404, 'detection_not_found');
  res.json(rows[0]);
}));

// 승인 → 신고서 자동 생성·부서 배정 (operator) — FR-014/015/016
router.post('/:id/approve', requireAuth, requireRole('operator', 'admin'), asyncH(async (req, res) => {
  const result = await approveDetection(Number(req.params.id), req.session.user!.id);
  const [rep] = await pool.query<any[]>(`SELECT * FROM report WHERE id = ?`, [result.reportId]);
  res.json(rep[0]);
}));

// 오탐지 반려(사유 필수) (operator) — FR-014
router.post('/:id/reject', requireAuth, requireRole('operator', 'admin'), asyncH(async (req, res) => {
  const result = await rejectDetection(Number(req.params.id), req.session.user!.id, req.body?.reason);
  res.json(result);
}));

export default router;
