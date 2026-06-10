import bcrypt from 'bcryptjs';
import { pool } from './pool';

// 풍부한 데모 시드 — 대시보드/통계/지도/처리건을 채운다.
// 재현성을 위해 고정 시드 LCG 난수 사용.
let _s = 20260530;
const rnd = () => ((_s = (_s * 1103515245 + 12345) & 0x7fffffff) / 0x7fffffff);
const pick = <T>(a: T[]): T => a[Math.floor(rnd() * a.length)];
const between = (a: number, b: number) => a + rnd() * (b - a);

const HAZARDS = ['pothole', 'obstacle', 'waste_tire', 'damaged_facility'] as const;
const RISKS = ['high', 'medium', 'low'] as const;

function fmt(d: Date): string {
  return d.toISOString().slice(0, 19).replace('T', ' ');
}

async function run() {
  const conn = await pool.getConnection();
  try {
    console.log('데모 시드 시작 — 기존 트랜잭션 데이터 정리 후 재생성');

    // FK 순서대로 정리 (기준 데이터 region/department/user 는 유지)
    await conn.query('SET FOREIGN_KEY_CHECKS=0');
    for (const t of ['support_case', 'report', 'notification', 'detection', 'incident', 'audit_log']) {
      await conn.query(`DELETE FROM ${t}`);
    }
    await conn.query('SET FOREIGN_KEY_CHECKS=1');

    // ── 기준 데이터: 구역/부서/사용자/CCTV (멱등) ─────────────────
    await conn.query(`INSERT IGNORE INTO region (id,name) VALUES (1,'강남구'),(2,'서초구'),(3,'송파구')`);
    await conn.query(
      `INSERT IGNORE INTO department (id,name,region_id) VALUES
        (1,'강남도로관리과',1),(2,'서초도로관리과',2),(3,'송파도로관리과',3)`
    );
    const pw = await bcrypt.hash('password123', 10);
    await conn.query(
      `INSERT IGNORE INTO app_user (id,email,password_hash,name,role,department_id,region_id) VALUES
        (1,'admin@road.local',:pw,'관리자','admin',NULL,NULL),
        (2,'operator@road.local',:pw,'관제운영자','operator',NULL,1),
        (3,'officer@road.local',:pw,'강남현장담당','field_officer',1,1),
        (4,'manager@road.local',:pw,'강남부서책임','manager',1,1),
        (5,'officer2@road.local',:pw,'서초현장담당','field_officer',2,2),
        (6,'officer3@road.local',:pw,'송파현장담당','field_officer',3,3)`,
      { pw }
    );
    // CCTV: 구역별 좌표 + 다양한 상태
    const cctvSpec: Array<[number, string, number, number, number, string]> = [
      [1, '강남대로 CCTV-01', 1, 37.4979, 127.0276, 'normal'],
      [2, '서초IC CCTV-02', 2, 37.4836, 127.0327, 'normal'],
      [3, '테헤란로 CCTV-03', 1, 37.5045, 127.0489, 'normal'],
      [4, '반포대로 CCTV-04', 2, 37.5036, 127.0098, 'degraded'],
      [5, '올림픽로 CCTV-05', 3, 37.5145, 127.1059, 'normal'],
      [6, '송파대로 CCTV-06', 3, 37.5002, 127.1145, 'disconnected'],
      [7, '학동로 CCTV-07', 1, 37.5142, 127.0312, 'normal'],
      [8, '강남역 CCTV-08', 1, 37.4979, 127.0276, 'normal'],
    ];
    for (const [id, name, region, lat, lng, status] of cctvSpec) {
      await conn.query(
        `INSERT INTO cctv (id,name,source_type,stream_url,latitude,longitude,region_id,status,is_active)
         VALUES (?,?, 'live_stream', ?, ?, ?, ?, ?, 1)
         ON DUPLICATE KEY UPDATE name=VALUES(name), status=VALUES(status), region_id=VALUES(region_id),
           latitude=VALUES(latitude), longitude=VALUES(longitude)`,
        [id, name, `rtsp://demo/stream${id}`, lat, lng, region, status]
      );
    }
    const regionDept: Record<number, number> = { 1: 1, 2: 2, 3: 3 };
    const cctvRegion: Record<number, [number, number, number]> = {};
    for (const [id, , region, lat, lng] of cctvSpec) cctvRegion[id] = [region, lat, lng];
    const officerByDept: Record<number, number> = { 1: 3, 2: 5, 3: 6 };

    // ── 탐지 70건 (최근 30일) + 사건/신고서/처리건/알림 ───────────
    const now = Date.now();
    const DAY = 86400000;
    let nDet = 0, nReport = 0, nCase = 0, nNoti = 0, nIncident = 0;
    const incidentCache: Record<string, number> = {};

    for (let i = 0; i < 70; i++) {
      const cctvId = pick([1, 2, 3, 4, 5, 6, 7, 8]);
      const [region, baseLat, baseLng] = cctvRegion[cctvId];
      const hazard = pick(HAZARDS as unknown as string[]);
      const risk = pick(RISKS as unknown as string[]);
      const confidence = Number(between(0.42, 0.99).toFixed(3));
      const lat = Number((baseLat + between(-0.0008, 0.0008)).toFixed(7));
      const lng = Number((baseLng + between(-0.0008, 0.0008)).toFixed(7));
      const detectedAt = new Date(now - between(0, 30) * DAY);

      // 사건 그룹화 (구역+유형 묶음, 일부 공유)
      const ikey = `${region}:${hazard}:${Math.floor(i / 6)}`;
      let incidentId = incidentCache[ikey];
      if (!incidentId) {
        const [ir] = await conn.query<any>(
          `INSERT INTO incident (hazard_type,representative_risk,latitude,longitude,started_at)
           VALUES (?,?,?,?,?)`,
          [hazard, risk, lat, lng, fmt(detectedAt)]
        );
        incidentId = ir.insertId;
        incidentCache[ikey] = incidentId;
        nIncident++;
      }

      // 검토 상태 분포: pending 25%, approved 55%, rejected 20%
      const r = rnd();
      const reviewStatus = r < 0.25 ? 'pending' : r < 0.80 ? 'approved' : 'rejected';
      const rejectReason = reviewStatus === 'rejected' ? pick(['그림자 오인', '노면 얼룩', '차량 그림자', '낙엽']) : null;
      const reviewedBy = reviewStatus === 'pending' ? null : 2;

      const [dr] = await conn.query<any>(
        `INSERT INTO detection
          (cctv_id,incident_id,hazard_type,risk_level,confidence,latitude,longitude,
           snapshot_url,detected_at,review_status,reject_reason,reviewed_by)
         VALUES (?,?,?,?,?,?,?,?,?,?,?,?)`,
        [cctvId, incidentId, hazard, risk, confidence, lat, lng,
         `/snapshots/demo-${i}-masked.jpg`, fmt(detectedAt), reviewStatus, rejectReason, reviewedBy]
      );
      const detectionId = dr.insertId;
      nDet++;

      // 고위험 탐지 알림
      if (risk === 'high' && reviewStatus !== 'rejected') {
        await conn.query(
          `INSERT INTO notification (target_user_id,type,ref_type,ref_id,message,status,sent_at)
           VALUES (NULL,'detection_alert','detection',?,?, ?, ?)`,
          [detectionId, `[high] ${hazard} 탐지 (신뢰도 ${confidence})`, rnd() < 0.5 ? 'read' : 'unread', fmt(detectedAt)]
        );
        nNoti++;
      }

      // 승인 → 신고서 + 처리건
      if (reviewStatus === 'approved') {
        const deptId = regionDept[region];
        const [rep] = await conn.query<any>(
          `INSERT INTO report
            (detection_id,incident_id,hazard_type,risk_level,latitude,longitude,
             snapshot_url,occurred_at,department_id,delivery_status,retry_count)
           VALUES (?,?,?,?,?,?,?,?,?, 'delivered', 0)`,
          [detectionId, incidentId, hazard, risk, lat, lng, `/snapshots/demo-${i}-masked.jpg`, fmt(detectedAt), deptId]
        );
        const reportId = rep.insertId;
        nReport++;

        // 처리건 상태 분포: completed 55%, in_progress 25%, received 20%
        const cr = rnd();
        const assignedAt = new Date(detectedAt.getTime() + between(0.1, 4) * 3600000);
        const officer = officerByDept[deptId];
        let status = 'received', completedAt: string | null = null, procSec: number | null = null, note: string | null = null;
        if (cr < 0.55) {
          status = 'completed';
          const dur = Math.floor(between(1800, 172800)); // 0.5h~48h
          procSec = dur;
          completedAt = fmt(new Date(assignedAt.getTime() + dur * 1000));
          note = pick(['포트홀 보수 완료', '낙하물 제거 완료', '시설물 교체 완료', '현장 정리 완료']);
        } else if (cr < 0.80) {
          status = 'in_progress';
        }
        await conn.query(
          `INSERT INTO support_case
            (report_id,department_id,assignee_id,status,result_note,assigned_at,completed_at,processing_seconds)
           VALUES (?,?,?,?,?,?,?,?)`,
          [reportId, deptId, officer, status, note, fmt(assignedAt), completedAt, procSec]
        );
        const caseId = (await conn.query<any>(`SELECT LAST_INSERT_ID() AS id`))[0][0].id;
        nCase++;

        // 배정 알림
        await conn.query(
          `INSERT INTO notification (target_user_id,type,ref_type,ref_id,message,status,sent_at)
           VALUES (?,'assignment','case',?,?, ?, ?)`,
          [officer, caseId, `새 신고건 배정: ${hazard} (${risk})`, rnd() < 0.6 ? 'read' : 'unread', fmt(assignedAt)]
        );
        nNoti++;

        // 감사 로그
        await conn.query(`INSERT INTO audit_log (actor_id,action,target_type,target_id,occurred_at) VALUES
          (2,'approve','detection',?,?),(2,'report_create','report',?,?)`,
          [detectionId, fmt(detectedAt), reportId, fmt(detectedAt)]);
      } else if (reviewStatus === 'rejected') {
        await conn.query(`INSERT INTO audit_log (actor_id,action,target_type,target_id,occurred_at) VALUES (2,'reject','detection',?,?)`,
          [detectionId, fmt(detectedAt)]);
      }
    }

    // 미처리 방치 건에 대한 에스컬레이션 알림 1~2건
    await conn.query(
      `INSERT INTO notification (target_user_id,type,ref_type,ref_id,message,status,sent_at)
       SELECT 4,'escalation','case',id,'장시간 미처리 — 에스컬레이션','unread', NOW()
         FROM support_case WHERE status='received' LIMIT 2`
    );

    console.log(`데모 시드 완료:
  CCTV ${cctvSpec.length}대 · 사건 ${nIncident} · 탐지 ${nDet} · 신고서 ${nReport} · 처리건 ${nCase} · 알림 ${nNoti}+`);
    console.log('  계정: admin/operator/officer/officer2/officer3/manager @road.local · pw=password123');
  } finally {
    conn.release();
    await pool.end();
  }
}

run().catch((e) => {
  console.error('데모 시드 실패:', e.message);
  process.exit(1);
});
