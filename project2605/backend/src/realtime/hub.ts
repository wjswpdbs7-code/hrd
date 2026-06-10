import { WebSocketServer, WebSocket } from 'ws';
import { Server } from 'http';

// 대시보드 내 실시간 알림 허브 (R-1)
// 간단화를 위해 전 연결 브로드캐스트 + type 필드로 클라이언트가 필터링.
let wss: WebSocketServer | null = null;

export function initRealtime(server: Server) {
  wss = new WebSocketServer({ server, path: '/ws' });
  wss.on('connection', (ws) => {
    ws.send(JSON.stringify({ type: 'connected', ts: Date.now() }));
  });
  console.log('[realtime] WebSocket 서버 시작 (path=/ws)');
}

export function broadcast(event: { type: string; [k: string]: unknown }) {
  if (!wss) return;
  const payload = JSON.stringify(event);
  wss.clients.forEach((c) => {
    if (c.readyState === WebSocket.OPEN) c.send(payload);
  });
}
