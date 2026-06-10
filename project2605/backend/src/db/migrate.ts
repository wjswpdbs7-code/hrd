import fs from 'fs';
import path from 'path';
import mysql from 'mysql2/promise';
import { config } from '../config';

// DB 생성 후 마이그레이션 SQL 순차 실행
async function run() {
  const root = await mysql.createConnection({
    host: config.db.host,
    port: config.db.port,
    user: config.db.user,
    password: config.db.password,
    multipleStatements: true,
  });
  await root.query(
    `CREATE DATABASE IF NOT EXISTS \`${config.db.database}\` CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci`
  );
  await root.changeUser({ database: config.db.database });

  const dir = path.resolve(__dirname, '../../db/migrations');
  const files = fs.readdirSync(dir).filter((f) => f.endsWith('.sql')).sort();
  for (const f of files) {
    const sql = fs.readFileSync(path.join(dir, f), 'utf8');
    process.stdout.write(`  applying ${f} ... `);
    await root.query(sql);
    console.log('ok');
  }
  await root.end();
  console.log(`마이그레이션 완료: ${config.db.database}`);
}

run().catch((e) => {
  console.error('마이그레이션 실패:', e.message);
  process.exit(1);
});
