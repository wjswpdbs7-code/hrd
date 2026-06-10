import axios from 'axios';

// dev: Vite proxy 가 /api → backend:9522 로 전달. 운영: nginx 가 동일 경로 전달.
export const api = axios.create({
  baseURL: import.meta.env.VITE_API_BASE ?? '/api/v1',
  withCredentials: true,
});

// 실시간 알림 WebSocket (동일 오리진 → 프록시 통해 backend /ws)
export function openRealtime(onEvent: (ev: any) => void): WebSocket {
  const proto = location.protocol === 'https:' ? 'wss' : 'ws';
  const ws = new WebSocket(`${proto}://${location.host}/ws`);
  ws.onmessage = (m) => {
    try { onEvent(JSON.parse(m.data)); } catch { /* ignore */ }
  };
  return ws;
}
