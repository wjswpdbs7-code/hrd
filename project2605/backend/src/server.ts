import http from 'http';
import { createApp } from './app';
import { config } from './config';
import { initRealtime } from './realtime/hub';
import { pingDb } from './db/pool';

async function main() {
  const app = createApp();
  const server = http.createServer(app);
  initRealtime(server);

  // 0.0.0.0 바인딩 → 컨테이너/리버스 프록시(p2.sumzip.com)에서 접근 가능
  server.listen(config.backendPort, '0.0.0.0', async () => {
    const db = await pingDb();
    console.log('────────────────────────────────────────');
    console.log(` Backend API listening`);
    console.log(`   port    : ${config.backendPort}`);
    console.log(`   domain  : ${config.domain} (via nginx /api → :${config.backendPort})`);
    console.log(`   health  : http://localhost:${config.backendPort}/api/v1/health`);
    console.log(`   db      : ${db ? 'connected' : 'NOT connected (run npm run db:migrate)'}`);
    console.log('────────────────────────────────────────');
  });
}

main().catch((e) => {
  console.error('서버 시작 실패:', e);
  process.exit(1);
});
