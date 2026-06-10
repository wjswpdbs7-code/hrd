import { Router } from 'express';
import { pool } from '../db/pool';
import { requireAuth } from '../middleware/auth';
import { HttpError } from '../middleware/error';
import * as stats from '../services/stats';

// reports + notifications + stats 라우트 묶음
const router = Router();
const asyncH = (fn: (req: import("express").Request, res: import("express").Response, next: import("express").NextFunction) => unknown) => (req: import("express").Request, res: import("express").Response, next: import("express").NextFunction) => Promise.resolve(fn(req, res, next)).catch(next);

// ---- Reports (FR-015) ----
router.get('/reports', requireAuth, asyncH(async (_req, res) => {
  const [rows] = await pool.query(`SELECT * FROM report ORDER BY id DESC`);
  res.json(rows);
}));
router.get('/reports/:id', requireAuth, asyncH(async (req, res) => {
  const [rows] = await pool.query<any[]>(`SELECT * FROM report WHERE id = ?`, [Number(req.params.id)]);
  if (!rows.length) throw new HttpError(404, 'report_not_found');
  res.json(rows[0]);
}));

// ---- Notifications (FR-013) ----
router.get('/notifications', requireAuth, asyncH(async (req, res) => {
  const u = req.session.user!;
  const [rows] = await pool.query(
    `SELECT * FROM notification WHERE target_user_id = ? OR target_user_id IS NULL
      ORDER BY sent_at DESC LIMIT 100`, [u.id]);
  res.json(rows);
}));
router.post('/notifications/:id/read', requireAuth, asyncH(async (req, res) => {
  await pool.query(`UPDATE notification SET status='read' WHERE id = ?`, [Number(req.params.id)]);
  res.status(204).end();
}));

// ---- Stats (FR-022/023) ----
router.get('/stats/summary', requireAuth, asyncH(async (req, res) => {
  res.json(await stats.summary({
    from: req.query.from as string, to: req.query.to as string,
    regionId: req.query.region_id ? Number(req.query.region_id) : undefined,
  }));
}));
router.get('/stats/export', requireAuth, asyncH(async (_req, res) => {
  const csv = await stats.exportCsv();
  res.setHeader('Content-Type', 'text/csv; charset=utf-8');
  res.setHeader('Content-Disposition', 'attachment; filename="detections.csv"');
  res.send(csv);
}));

export default router;
