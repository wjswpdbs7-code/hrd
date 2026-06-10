import { pool } from '../db/pool';

// 구역·기간·유형별 통계 (FR-022)
export async function summary(params: { from?: string; to?: string; regionId?: number }) {
  const where: string[] = [];
  const args: any[] = [];
  if (params.from) { where.push('d.detected_at >= ?'); args.push(params.from); }
  if (params.to) { where.push('d.detected_at <= ?'); args.push(params.to); }
  if (params.regionId) { where.push('c.region_id = ?'); args.push(params.regionId); }
  const w = where.length ? `WHERE ${where.join(' AND ')}` : '';

  const [tot] = await pool.query<any[]>(
    `SELECT COUNT(*) AS total,
            SUM(d.review_status='rejected') AS rejected,
            SUM(d.review_status='approved') AS approved
       FROM detection d LEFT JOIN cctv c ON c.id = d.cctv_id ${w}`,
    args
  );
  const [byType] = await pool.query<any[]>(
    `SELECT d.hazard_type, COUNT(*) AS cnt
       FROM detection d LEFT JOIN cctv c ON c.id = d.cctv_id ${w}
      GROUP BY d.hazard_type`,
    args
  );
  const [cases] = await pool.query<any[]>(
    `SELECT AVG(processing_seconds) AS avg_sec,
            SUM(status='completed') AS completed, COUNT(*) AS cnt
       FROM support_case`
  );

  const total = Number(tot[0].total || 0);
  const rejected = Number(tot[0].rejected || 0);
  const caseCnt = Number(cases[0].cnt || 0);
  const completed = Number(cases[0].completed || 0);

  return {
    total_detections: total,
    completion_rate: caseCnt ? completed / caseCnt : 0,
    avg_processing_seconds: Number(cases[0].avg_sec || 0),
    false_positive_rate: total ? rejected / total : 0,
    by_hazard_type: Object.fromEntries(byType.map((r) => [r.hazard_type, Number(r.cnt)])),
  };
}

export async function exportCsv(): Promise<string> {
  const [rows] = await pool.query<any[]>(
    `SELECT id, hazard_type, risk_level, confidence, review_status, detected_at
       FROM detection ORDER BY detected_at DESC LIMIT 10000`
  );
  const header = 'id,hazard_type,risk_level,confidence,review_status,detected_at';
  const lines = rows.map(
    (r) => `${r.id},${r.hazard_type},${r.risk_level},${r.confidence},${r.review_status},${new Date(r.detected_at).toISOString()}`
  );
  return [header, ...lines].join('\n');
}
