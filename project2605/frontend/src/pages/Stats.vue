<script setup lang="ts">
import { onMounted, ref } from 'vue';
import { api } from '../services/api';

const s = ref<any>(null);
onMounted(async () => { s.value = (await api.get('/stats/summary')).data; });
function exportCsv() { window.open('/api/v1/stats/export', '_blank'); }
</script>

<template>
  <h2>통계 · 리포트</h2>
  <button class="btn" style="margin-bottom:16px" @click="exportCsv">CSV 내보내기</button>
  <div v-if="s" class="grid">
    <div class="card kpi"><span>총 탐지</span><b>{{ s.total_detections }}</b></div>
    <div class="card kpi"><span>처리율</span><b>{{ Math.round(s.completion_rate*100) }}%</b></div>
    <div class="card kpi"><span>평균 처리시간</span><b>{{ Math.round(s.avg_processing_seconds) }}s</b></div>
    <div class="card kpi"><span>오탐지율</span><b>{{ Math.round(s.false_positive_rate*100) }}%</b></div>
  </div>
  <div v-if="s" class="card" style="margin-top:16px">
    <h3>유형별 탐지</h3>
    <table><tr v-for="(v,k) in s.by_hazard_type" :key="k"><td>{{ k }}</td><td>{{ v }}</td></tr></table>
  </div>
</template>

<style scoped>
.grid { display: grid; grid-template-columns: repeat(4,1fr); gap: 16px; }
.kpi { display: flex; flex-direction: column; gap: 4px; } .kpi span { color: var(--muted); font-size: 13px; } .kpi b { font-size: 24px; }
h3 { margin-top: 0; }
</style>
