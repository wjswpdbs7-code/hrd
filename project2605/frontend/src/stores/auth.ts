import { defineStore } from 'pinia';
import { api } from '../services/api';

interface User {
  id: number; email: string; name: string;
  role: string; department_id: number | null; region_id: number | null;
}

export const useAuth = defineStore('auth', {
  state: () => ({ user: null as User | null, ready: false }),
  getters: {
    isAuthed: (s) => !!s.user,
  },
  actions: {
    async fetchMe() {
      try { this.user = (await api.get('/auth/me')).data; }
      catch { this.user = null; }
      finally { this.ready = true; }
    },
    async login(email: string, password: string) {
      this.user = (await api.post('/auth/login', { email, password })).data;
    },
    async logout() {
      await api.post('/auth/logout');
      this.user = null;
    },
  },
});
