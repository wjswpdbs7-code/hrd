<script setup lang="ts">
import { onMounted, ref } from 'vue';
import { api } from '../services/api';

const cases = ref<any[]>([]);
async function load() { cases.value = (await api.get('/cases')).data; }
onMounted(load);

async function setStatus(id: number, status: string) {
  let note: string | null = null;
  if (status === 'completed') { note = prompt('처리 결과를 입력하세요') ?? ''; }
  await api.patch(`/cases/${id}/status`, { status, result_note: note });
  await load();
}
</script>

<template>
  <h2>처리건 관리</h2>
  <div class="card">
    <table>
      <thead><tr><th>ID</th><th>신고서</th><th>부서</th><th>상태</th><th>처리시간(s)</th><th></th></tr></thead>
      <tbody>
        <tr v-for="c in cases" :key="c.id">
          <td>{{ c.id }}</td><td>#{{ c.report_id }}</td><td>{{ c.department_id ?? '–' }}</td>
          <td>{{ c.status }}</td><td>{{ c.processing_seconds ?? '–' }}</td>
          <td>
            <button v-if="c.status==='received'" class="btn" @click="setStatus(c.id,'in_progress')">처리시작</button>
            <button v-if="c.status==='in_progress'" class="btn" @click="setStatus(c.id,'completed')">완료</button>
          </td>
        </tr>
        <tr v-if="!cases.length"><td colspan="6" class="muted">배정된 처리건이 없습니다.</td></tr>
      </tbody>
    </table>
  </div>
</template>

<style scoped>.muted{color:var(--muted);text-align:center;} td .btn{padding:4px 10px;font-size:13px;}</style>
