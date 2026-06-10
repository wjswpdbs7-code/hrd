import dotenv from 'dotenv';
import path from 'path';

// 루트(.env) 우선 로드 후, backend 로컬 .env 가 있으면 덮어씀
dotenv.config({ path: path.resolve(__dirname, '../../../.env') });
dotenv.config();

function num(name: string, fallback: number): number {
  const v = process.env[name];
  return v ? Number(v) : fallback;
}

export const config = {
  domain: process.env.DOMAIN ?? 'p2.sumzip.com',
  backendPort: num('BACKEND_PORT', 9522),
  frontendPort: num('FRONTEND_PORT', 9502),
  corsOrigins: (process.env.CORS_ORIGIN ??
    'http://p2.sumzip.com,https://p2.sumzip.com,http://localhost:9502')
    .split(',')
    .map((s) => s.trim())
    .filter(Boolean),
  sessionSecret: process.env.SESSION_SECRET ?? 'change-me-in-production',
  ingestApiKey: process.env.INGEST_API_KEY ?? 'worker-shared-secret',
  confidenceThreshold: Number(process.env.CONFIDENCE_THRESHOLD ?? '0.6'),
  db: {
    host: process.env.DB_HOST ?? '127.0.0.1',
    port: num('DB_PORT', 3306),
    user: process.env.DB_USER ?? 'root',
    password: process.env.DB_PASSWORD ?? 'secret',
    database: process.env.DB_NAME ?? 'road_safety',
  },
};

export type AppConfig = typeof config;
