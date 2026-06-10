import express from 'express';
import session from 'express-session';
import cors from 'cors';
import { config } from './config';
import { pingDb } from './db/pool';
import { notFound, errorHandler } from './middleware/error';
import './models/types'; // express-session 타입 보강

import authRoutes from './routes/auth';
import cctvRoutes from './routes/cctvs';
import detectionRoutes from './routes/detections';
import ingestRoutes from './routes/ingest';
import caseRoutes from './routes/cases';
import miscRoutes from './routes/misc';

export function createApp() {
  const app = express();

  app.use(cors({ origin: config.corsOrigins, credentials: true }));
  app.use(express.json({ limit: '2mb' }));
  app.use(express.urlencoded({ extended: true }));
  app.use(
    session({
      secret: config.sessionSecret,
      resave: false,
      saveUninitialized: false,
      cookie: { httpOnly: true, sameSite: 'lax', maxAge: 1000 * 60 * 60 * 8 },
    })
  );

  // 요청 로깅
  app.use((req, _res, next) => {
    console.log(`${new Date().toISOString()} ${req.method} ${req.path}`);
    next();
  });

  // 헬스 체크 (DB 미연결이어도 200) — 포트/도메인 도달성 확인용
  app.get('/api/v1/health', async (_req, res) => {
    res.json({ status: 'ok', db: await pingDb(), domain: config.domain, port: config.backendPort });
  });

  app.use('/api/v1/auth', authRoutes);
  app.use('/api/v1/cctvs', cctvRoutes);
  app.use('/api/v1/detections', detectionRoutes);
  app.use('/api/v1/ingest', ingestRoutes);
  app.use('/api/v1/cases', caseRoutes);
  app.use('/api/v1', miscRoutes); // reports, notifications, stats

  app.use(notFound);
  app.use(errorHandler);
  return app;
}
