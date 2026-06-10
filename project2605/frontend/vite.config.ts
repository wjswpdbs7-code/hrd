import { defineConfig } from 'vite';
import vue from '@vitejs/plugin-vue';

// 요구사항: 프론트엔드 포트 9502, 도메인 p2.sumzip.com 으로 접근 가능
const BACKEND = process.env.BACKEND_ORIGIN ?? 'http://localhost:9522';

export default defineConfig({
  plugins: [vue()],
  server: {
    host: '0.0.0.0',
    port: 9502,
    strictPort: true,
    // p2.sumzip.com 호스트 헤더 허용 (리버스 프록시/직접 접근 모두)
    allowedHosts: ['p2.sumzip.com', 'localhost', '.sumzip.com'],
    proxy: {
      '/api': { target: BACKEND, changeOrigin: true },
      '/ws': { target: BACKEND, ws: true, changeOrigin: true },
    },
  },
  preview: {
    host: '0.0.0.0',
    port: 9502,
    strictPort: true,
    allowedHosts: ['p2.sumzip.com', 'localhost', '.sumzip.com'],
  },
});
