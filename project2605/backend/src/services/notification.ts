import { pool } from '../db/pool';
import { broadcast } from '../realtime/hub';

type NotiType = 'detection_alert' | 'assignment' | 'escalation' | 'delivery_failed';

// 알림 생성 + 실시간 푸시 — FR-013
export async function notify(params: {
  targetUserId: number | null;
  type: NotiType;
  refType: string;
  refId: number;
  message: string;
}): Promise<number> {
  const [r] = await pool.query<any>(
    `INSERT INTO notification (target_user_id, type, ref_type, ref_id, message)
     VALUES (?,?,?,?,?)`,
    [params.targetUserId, params.type, params.refType, params.refId, params.message]
  );
  const id = r.insertId as number;
  broadcast({
    type: params.type,
    notificationId: id,
    refType: params.refType,
    refId: params.refId,
    message: params.message,
    targetUserId: params.targetUserId,
  });
  return id;
}
