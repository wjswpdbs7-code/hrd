<script setup lang="ts">
import { onMounted, ref } from 'vue';
import { useRoute, useRouter } from 'vue-router';
import { useAuth } from './stores/auth';
import { openRealtime } from './services/api';

const auth = useAuth();
const route = useRoute();
const router = useRouter();
const toast = ref<string | null>(null);

const nav = [
  { to: '/dashboard', label: '대시보드' },
  { to: '/detections', label: '탐지 이력' },
  { to: '/cctvs', label: 'CCTV' },
  { to: '/cases', label: '처리건' },
  { to: '/stats', label: '통계' },
];

onMounted(() => {
  // 실시간 알림 수신 (FR-013)
  openRealtime((ev) => {
    if (ev.type === 'detection_alert' || ev.type === 'assignment' || ev.type === 'escalation') {
      toast.value = ev.message ?? '새 알림';
      setTimeout(() => (toast.value = null), 5000);
    }
  });
});

async function logout() {
  await auth.logout();
  router.push('/login');
}
</script>

<template>
  <div v-if="route.meta.public"><router-view /></div>
  <div v-else class="layout">
    <aside class="side">
      <div class="brand">🛣️ 도로안전</div>
      <nav>
        <router-link v-for="n in nav" :key="n.to" :to="n.to"
          :class="{ active: route.path === n.to }">{{ n.label }}</router-link>
      </nav>
    </aside>
    <main class="main">
      <header class="top">
        <span>{{ auth.user?.name }} ({{ auth.user?.role }})</span>
        <button class="btn ghost" @click="logout">로그아웃</button>
      </header>
      <section class="content"><router-view /></section>
    </main>
    <transition name="fade">
      <div v-if="toast" class="toast">🔔 {{ toast }}</div>
    </transition>
  </div>
</template>

<style scoped>
.layout { display: flex; min-height: 100vh; }
.side { width: 200px; background: var(--surface); border-right: 1px solid var(--border); padding: 16px; }
.brand { font-weight: 800; font-size: 18px; margin-bottom: 24px; }
nav { display: flex; flex-direction: column; gap: 4px; }
nav a { padding: 10px 12px; border-radius: 8px; color: var(--muted); font-weight: 600; }
nav a.active { background: var(--primary-weak); color: var(--primary); }
.main { flex: 1; display: flex; flex-direction: column; }
.top { display: flex; justify-content: flex-end; align-items: center; gap: 12px; padding: 12px 24px; border-bottom: 1px solid var(--border); background: var(--surface); }
.content { padding: 24px; }
.toast { position: fixed; right: 24px; bottom: 24px; background: var(--text); color: #fff; padding: 12px 18px; border-radius: 10px; box-shadow: var(--shadow); }
.fade-enter-active, .fade-leave-active { transition: opacity .3s; }
.fade-enter-from, .fade-leave-to { opacity: 0; }
</style>
