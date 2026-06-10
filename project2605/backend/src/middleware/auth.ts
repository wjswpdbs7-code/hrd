import { Request, Response, NextFunction } from 'express';
import { config } from '../config';
import { HttpError } from './error';
import { Role } from '../models/types';

// 로그인(세션) 필수
export function requireAuth(req: Request, _res: Response, next: NextFunction) {
  if (!req.session?.user) throw new HttpError(401, 'unauthorized');
  next();
}

// 역할 기반 접근 제어 (RBAC) — FR-024
export function requireRole(...roles: Role[]) {
  return (req: Request, _res: Response, next: NextFunction) => {
    const u = req.session?.user;
    if (!u) throw new HttpError(401, 'unauthorized');
    if (!roles.includes(u.role)) throw new HttpError(403, 'forbidden');
    next();
  };
}

// AI 워커 → ingest 전용 서비스 인증 (API Key)
export function requireServiceKey(req: Request, _res: Response, next: NextFunction) {
  const key = req.header('x-api-key');
  if (key !== config.ingestApiKey) throw new HttpError(401, 'invalid_service_key');
  next();
}
