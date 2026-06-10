import { Router } from 'express';
import bcrypt from 'bcryptjs';
import { pool } from '../db/pool';
import { requireAuth } from '../middleware/auth';
import { HttpError } from '../middleware/error';
import { audit } from '../services/audit';
import { SessionUser } from '../models/types';

const router = Router();

const asyncH = (fn: (req: import("express").Request, res: import("express").Response, next: import("express").NextFunction) => unknown) => (req: import("express").Request, res: import("express").Response, next: import("express").NextFunction) => Promise.resolve(fn(req, res, next)).catch(next);

router.post('/login', asyncH(async (req, res) => {
  const { email, password } = req.body ?? {};
  if (!email || !password) throw new HttpError(400, 'email_password_required');
  const [rows] = await pool.query<any[]>(`SELECT * FROM app_user WHERE email = ? AND is_active = 1`, [email]);
  const u = rows[0];
  if (!u || !(await bcrypt.compare(password, u.password_hash))) throw new HttpError(401, 'invalid_credentials');
  const sessionUser: SessionUser = {
    id: u.id, email: u.email, name: u.name, role: u.role,
    department_id: u.department_id, region_id: u.region_id,
  };
  req.session.user = sessionUser;
  await audit(u.id, 'login', 'user', u.id);
  res.json(sessionUser);
}));

router.post('/logout', (req, res) => {
  req.session.destroy(() => res.status(204).end());
});

router.get('/me', requireAuth, (req, res) => {
  res.json(req.session.user);
});

export default router;
