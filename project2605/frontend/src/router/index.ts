import { createRouter, createWebHistory } from 'vue-router';
import { useAuth } from '../stores/auth';

const routes = [
  { path: '/login', component: () => import('../pages/Login.vue'), meta: { public: true } },
  { path: '/', redirect: '/dashboard' },
  { path: '/dashboard', component: () => import('../pages/Dashboard.vue') },
  { path: '/detections', component: () => import('../pages/Detections.vue') },
  { path: '/cctvs', component: () => import('../pages/Cctvs.vue') },
  { path: '/cases', component: () => import('../pages/Cases.vue') },
  { path: '/stats', component: () => import('../pages/Stats.vue') },
];

export const router = createRouter({ history: createWebHistory(), routes });

// 라우트 가드 (FR-024)
router.beforeEach(async (to) => {
  const auth = useAuth();
  if (!auth.ready) await auth.fetchMe();
  if (!to.meta.public && !auth.isAuthed) return '/login';
  if (to.path === '/login' && auth.isAuthed) return '/dashboard';
});
