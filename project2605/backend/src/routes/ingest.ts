import { Router } from 'express';
import { requireServiceKey } from '../middleware/auth';
import { HttpError } from '../middleware/error';
import { ingestDetection, IngestInput } from '../services/ingest';

const router = Router();
const asyncH = (fn: (req: import("express").Request, res: import("express").Response, next: import("express").NextFunction) => unknown) => (req: import("express").Request, res: import("express").Response, next: import("express").NextFunction) => Promise.resolve(fn(req, res, next)).catch(next);

// AI 워커 → 탐지 결과 수신 (서비스 인증) — FR-004~008
router.post('/detections', requireServiceKey, asyncH(async (req, res) => {
  const b = req.body as IngestInput;
  const required = ['cctv_id', 'hazard_type', 'risk_level', 'confidence', 'snapshot_url', 'detected_at'];
  for (const f of required) {
    if (b[f as keyof IngestInput] === undefined || b[f as keyof IngestInput] === null) {
      throw new HttpError(400, `missing_field:${f}`);
    }
  }
  const result = await ingestDetection(b);
  res.status(201).json(result);
}));

export default router;
