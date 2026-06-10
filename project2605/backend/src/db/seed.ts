import bcrypt from 'bcryptjs';
import { pool } from './pool';

// 기본 Region/Department + 4개 역할 계정 + 샘플 CCTV 시드
async function run() {
  const conn = await pool.getConnection();
  try {
    await conn.query(`INSERT IGNORE INTO region (id, name) VALUES (1,'강남구'),(2,'서초구')`);
    await conn.query(
      `INSERT IGNORE INTO department (id, name, region_id) VALUES
        (1,'강남도로관리과',1),(2,'서초도로관리과',2)`
    );

    const pw = await bcrypt.hash('password123', 10);
    await conn.query(
      `INSERT IGNORE INTO app_user (id,email,password_hash,name,role,department_id,region_id) VALUES
        (1,'admin@road.local',:pw,'관리자','admin',NULL,NULL),
        (2,'operator@road.local',:pw,'관제운영자','operator',NULL,1),
        (3,'officer@road.local',:pw,'현장담당자','field_officer',1,1),
        (4,'manager@road.local',:pw,'부서책임자','manager',1,1)`,
      { pw }
    );

    await conn.query(
      `INSERT IGNORE INTO cctv (id,name,source_type,stream_url,latitude,longitude,region_id,status) VALUES
        (1,'강남대로 CCTV-01','live_stream','rtsp://demo/stream1',37.4979,127.0276,1,'normal'),
        (2,'서초IC CCTV-02','live_stream','rtsp://demo/stream2',37.4836,127.0327,2,'normal')`
    );
    console.log('시드 데이터 삽입 완료 (기본 비밀번호: password123)');
  } finally {
    conn.release();
    await pool.end();
  }
}

run().catch((e) => {
  console.error('시드 실패:', e.message);
  process.exit(1);
});
