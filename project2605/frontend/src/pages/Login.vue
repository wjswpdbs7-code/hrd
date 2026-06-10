<script setup lang="ts">
import { ref } from 'vue';
import { useRouter } from 'vue-router';
import { useAuth } from '../stores/auth';

const auth = useAuth();
const router = useRouter();
const email = ref('operator@road.local');
const password = ref('password123');
const error = ref('');

async function submit() {
  error.value = '';
  try { await auth.login(email.value, password.value); router.push('/dashboard'); }
  catch { error.value = '로그인 실패 — 이메일/비밀번호를 확인하세요.'; }
}
</script>

<template>
  <div class="wrap">
    <div class="card box">
      <h1>스마트 도로 안전 관리</h1>
      <p class="muted">관리자/운영자 로그인</p>
      <input v-model="email" placeholder="이메일" />
      <input v-model="password" type="password" placeholder="비밀번호" @keyup.enter="submit" />
      <button class="btn" @click="submit">로그인</button>
      <p v-if="error" class="err">{{ error }}</p>
      <p class="hint">데모 계정: admin / operator / officer / manager @road.local · 비밀번호 password123</p>
    </div>
  </div>
</template>

<style scoped>
.wrap { min-height: 100vh; display: grid; place-items: center; }
.box { width: 360px; display: flex; flex-direction: column; gap: 12px; }
h1 { margin: 0; font-size: 20px; }
.muted { color: var(--muted); margin: 0 0 8px; }
.err { color: var(--high); font-size: 13px; }
.hint { color: var(--muted); font-size: 12px; }
</style>
