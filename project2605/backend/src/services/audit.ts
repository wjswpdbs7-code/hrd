import { pool } from '../db/pool';

// 주요 행위 감사 로그 기록 — FR-027
export async function audit(
  actorId: number | null,
  action: string,
  targetType: string,
  targetId: number | null
): Promise<void> {
  try {
    await pool.query(
      `INSERT INTO audit_log (actor_id, action, target_type, target_id) VALUES (?,?,?,?)`,
      [actorId, action, targetType, targetId]
    );
  } catch (e) {
    // 감사 로그 실패가 주 로직을 막지 않도록
    console.error('[audit] 기록 실패', (e as Error).message);
  }
}
