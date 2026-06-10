<script setup lang="ts">
import { onMounted, ref } from 'vue';
import { api } from '../services/api';
import { useAuth } from '../stores/auth';

const auth = useAuth();
const isAdmin = auth.user?.role === 'admin';
const cctvs = ref<any[]>([]);
const form = ref({ name: '', source_type: 'live_stream', stream_url: '', latitude: '', longitude: '', region_id: 1 });

async function load() { cctvs.value = (await api.get('/cctvs')).data; }
onMounted(load);

async function add() {
  await api.post('/cctvs', {
    ...form.value,
    latitude: Number(form.value.latitude) || null,
    longitude: Number(form.value.longitude) || null,
  });
  form.value.name = '';
  await load();
}
</script>

<template>
  <h2>CCTV 관리</h2>
  <div v-if="isAdmin" class="card addform">
    <input v-model="form.name" placeholder="명칭" />
    <select v-model="form.source_type"><option value="live_stream">라이브</option><option value="recorded_upload">녹화</option></select>
    <input v-model="form.stream_url" placeholder="스트림 URL" />
    <input v-model="form.latitude" placeholder="위도" />
    <input v-model="form.longitude" placeholder="경도" />
    <input v-model.number="form.region_id" placeholder="구역ID" style="width:80px" />
    <button class="btn" @click="add">등록</button>
  </div>

  <div class="card">
    <table>
      <thead><tr><th>ID</th><th>명칭</th><th>입력</th><th>상태</th><th>활성</th></tr></thead>
      <tbody>
        <tr v-for="c in cctvs" :key="c.id">
          <td>{{ c.id }}</td><td>{{ c.name }}</td><td>{{ c.source_type }}</td>
          <td>{{ c.status }}</td><td>{{ c.is_active ? '✓' : '–' }}</td>
        </tr>
      </tbody>
    </table>
  </div>
</template>

<style scoped>
.addform { display: flex; gap: 8px; margin-bottom: 16px; flex-wrap: wrap; }
</style>
