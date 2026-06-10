import { Router } from 'express';
import multer from 'multer';
import { pool } from '../db/pool';
import { requireAuth, requireRole } from '../middleware/auth';
import { HttpError } from '../middleware/error';

const router = Router();
const asyncH = (fn: (req: import("express").Request, res: import("express").Response, next: import("express").NextFunction) => unknown) => (req: import("express").Request, res: import("express").Response, next: import("express").NextFunction) => Promise.resolve(fn(req, res, next)).catch(next);
const upload = multer({ storage: multer.memoryStorage(), limits: { fileSize: 200 * 1024 * 1024 } });
const ALLOWED = ['video/mp4', 'video/avi', 'video/quicktime', 'video/x-msvideo'];

// CCTV 목록 (상태 포함) — FR-002/009
router.get('/', requireAuth, asyncH(async (_req, res) => {
  const [rows] = await pool.query(`SELECT * FROM cctv ORDER BY id`);
  res.json(rows);
}));

// CCTV 등록 (admin) — FR-001
router.post('/', requireAuth, requireRole('admin'), asyncH(async (req, res) => {
  const { name, source_type, stream_url, latitude, longitude, region_id } = req.body ?? {};
  if (!name || !source_type || !region_id) throw new HttpError(400, 'missing_required_fields');
  const [r] = await pool.query<any>(
    `INSERT INTO cctv (name, source_type, stream_url, latitude, longitude, region_id)
     VALUES (?,?,?,?,?,?)`,
    [name, source_type, stream_url ?? null, latitude ?? null, longitude ?? null, region_id]
  );
  const [rows] = await pool.query(`SELECT * FROM cctv WHERE id = ?`, [r.insertId]);
  res.status(201).json((rows as any[])[0]);
}));

// CCTV 수정/비활성화 (admin)
router.patch('/:id', requireAuth, requireRole('admin'), asyncH(async (req, res) => {
  const id = Number(req.params.id);
  const { name, stream_url, latitude, longitude, region_id, is_active } = req.body ?? {};
  await pool.query(
    `UPDATE cctv SET
       name = COALESCE(?, name), stream_url = COALESCE(?, stream_url),
       latitude = COALESCE(?, latitude), longitude = COALESCE(?, longitude),
       region_id = COALESCE(?, region_id), is_active = COALESCE(?, is_active)
     WHERE id = ?`,
    [name ?? null, stream_url ?? null, latitude ?? null, longitude ?? null, region_id ?? null,
     typeof is_active === 'boolean' ? is_active : null, id]
  );
  const [rows] = await pool.query(`SELECT * FROM cctv WHERE id = ?`, [id]);
  if (!(rows as any[]).length) throw new HttpError(404, 'cctv_not_found');
  res.json((rows as any[])[0]);
}));

// 녹화 영상 업로드(배치 분석 요청) — FR-004, R-6
router.post('/recordings', requireAuth, upload.single('file'), asyncH(async (req, res) => {
  if (!req.file) throw new HttpError(400, 'file_required');
  if (!ALLOWED.includes(req.file.mimetype)) {
    return res.status(415).json({ error: 'unsupported_or_corrupt_format' });
  }
  // 실제로는 큐에 적재되어 워커가 배치 분석. 여기서는 접수만.
  res.status(202).json({
    status: 'queued',
    cctv_id: Number(req.body.cctv_id) || null,
    filename: req.file.originalname,
    size: req.file.size,
  });
}));

export default router;
