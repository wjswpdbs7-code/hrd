<script setup lang="ts">
import { onMounted, ref } from 'vue';
import { api } from '../services/api';
import { useAuth } from '../stores/auth';

const auth = useAuth();
const items = ref<any[]>([]);
const filters = ref({ hazard_type: '', risk_level: '', review_status: '' });

async function load() {
  const params: any = { page: 1 };
  Object.entries(filters.value).forEach(([k, v]) => { if (v) params[k] = v; });
  items.value = (await api.get('/detections', { params })).data.items;
}
onMounted(load);

const canReview = ['operator', 'admin'].includes(auth.user?.role ?? '');

async function approve(id: number) { await api.post(`/detections/${id}/approve`); await load(); }
async function reject(id: number) {
  const reason = prompt('반려 사유를 입력하세요'); if (!reason) return;
  await api.post(`/detections/${id}/reject`, { reason }); await load();
}
</script>

<template>
  <h2>탐지 이력</h2>
  <div class="filters card">
    <select v-model="filters.hazard_type"><option value="">유형 전체</option>
      <option value="pothole">포트홀</option><option value="obstacle">낙하물</option>
      <option value="waste_tire">폐타이어</option><option value="damaged_facility">파손시설</option></select>
    <select v-model="filters.risk_level"><option value="">위험도 전체</option>
      <option value="high">높음</option><option value="medium">보통</option><option value="low">낮음</option></select>
    <select v-model="filters.review_status"><option value="">상태 전체</option>
      <option value="pending">검토대기</option><option value="approved">승인</option><option value="rejected">반려</option></select>
    <button class="btn" @click="load">조회</button>
  </div>

  <div class="card">
    <table>
      <thead><tr><th>ID</th><th>유형</th><th>위험도</th><th>신뢰도</th><th>상태</th><th>탐지시각</th><th></th></tr></thead>
      <tbody>
        <tr v-for="d in items" :key="d.id">
          <td>{{ d.id }}</td><td>{{ d.hazard_type }}</td>
          <td><span class="badge" :class="d.risk_level">{{ d.risk_level }}</span></td>
          <td>{{ Number(d.confidence).toFixed(2) }}</td>
          <td>{{ d.review_status }}</td>
          <td>{{ new Date(d.detected_at).toLocaleString() }}</td>
          <td>
            <template v-if="canReview && d.review_status === 'pending'">
              <button class="btn" @click="approve(d.id)">승인</button>
              <button class="btn ghost" @click="reject(d.id)">반려</button>
            </template>
          </td>
        </tr>
        <tr v-if="!items.length"><td colspan="7" class="muted">탐지 결과가 없습니다.</td></tr>
      </tbody>
    </table>
  </div>
</template>

<style scoped>
.filters { display: flex; gap: 8px; margin-bottom: 16px; align-items: center; }
.muted { color: var(--muted); text-align: center; }
td .btn { margin-right: 4px; padding: 4px 10px; font-size: 13px; }
</style>
