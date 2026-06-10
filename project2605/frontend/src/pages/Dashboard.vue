<script setup lang="ts">
import { onMounted, ref } from 'vue';
import { api } from '../services/api';

const cctvs = ref<any[]>([]);
const recent = ref<any[]>([]);
const summary = ref<any>(null);

onMounted(async () => {
  cctvs.value = (await api.get('/cctvs')).data;
  recent.value = (await api.get('/detections', { params: { page: 1 } })).data.items;
  summary.value = (await api.get('/stats/summary')).data;
});
</script>

<template>
  <h2>대시보드</h2>
  <div class="grid">
    <div class="card kpi"><span>총 탐지</span><b>{{ summary?.total_detections ?? '–' }}</b></div>
    <div class="card kpi"><span>처리율</span><b>{{ summary ? Math.round(summary.completion_rate*100)+'%' : '–' }}</b></div>
    <div class="card kpi"><span>오탐지율</span><b>{{ summary ? Math.round(summary.false_positive_rate*100)+'%' : '–' }}</b></div>
    <div class="card kpi"><span>CCTV</span><b>{{ cctvs.length }}</b></div>
  </div>

  <div class="cols">
    <div class="card">
      <h3>CCTV 분석 상태</h3>
      <table>
        <tr v-for="c in cctvs" :key="c.id">
          <td>{{ c.name }}</td>
          <td><span class="dot" :class="c.status"></span>{{ c.status }}</td>
        </tr>
      </table>
    </div>
    <div class="card">
      <h3>최근 탐지</h3>
      <table>
        <tr v-for="d in recent.slice(0,8)" :key="d.id">
          <td>{{ d.hazard_type }}</td>
          <td><span class="badge" :class="d.risk_level">{{ d.risk_level }}</span></td>
          <td>{{ d.review_status }}</td>
        </tr>
      </table>
    </div>
  </div>
</template>

<style scoped>
.grid { display: grid; grid-template-columns: repeat(4,1fr); gap: 16px; margin-bottom: 16px; }
.kpi { display: flex; flex-direction: column; gap: 4px; }
.kpi span { color: var(--muted); font-size: 13px; } .kpi b { font-size: 26px; }
.cols { display: grid; grid-template-columns: 1fr 1fr; gap: 16px; }
h3 { margin-top: 0; }
.dot { display: inline-block; width: 8px; height: 8px; border-radius: 50%; margin-right: 6px; background: var(--low); }
.dot.disconnected { background: var(--high); } .dot.degraded { background: var(--medium); }
</style>
