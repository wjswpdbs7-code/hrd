#!/usr/bin/env bash
# 로컬 정상화 실행 스크립트 (Docker 미사용 환경)
# - Homebrew MariaDB(/opt/homebrew) 를 격리 데이터디렉터리 + 포트 3307 로 기동
# - backend(9522), frontend(9502), ai-worker 를 백그라운드로 기동
# - 외부 리버스 프록시가 p2.sumzip.com:80 → 이 머신:9502 로 포워딩 → 도메인 접근
#
# 사용:  bash deploy/run-local.sh start | stop | status
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
export PATH="/opt/homebrew/bin:$PATH"
DDIR="$HOME/road-db"
DB_PORT=3307

start_db() {
  if mysqladmin --socket="$DDIR/my.sock" ping >/dev/null 2>&1; then echo "[db] already up"; return; fi
  [ -d "$DDIR/mysql" ] || mariadb-install-db --datadir="$DDIR" --auth-root-authentication-method=normal >/dev/null 2>&1
  mariadbd --datadir="$DDIR" --port=$DB_PORT --socket="$DDIR/my.sock" --bind-address=127.0.0.1 \
    --pid-file="$DDIR/mysqld.pid" > "$DDIR/mysqld.log" 2>&1 &
  for i in $(seq 1 30); do mysqladmin --socket="$DDIR/my.sock" ping >/dev/null 2>&1 && break; sleep 1; done
  mysql --socket="$DDIR/my.sock" -u root >/dev/null 2>&1 <<SQL || true
ALTER USER 'root'@'localhost' IDENTIFIED BY 'secret';
CREATE USER IF NOT EXISTS 'root'@'127.0.0.1' IDENTIFIED BY 'secret';
GRANT ALL PRIVILEGES ON *.* TO 'root'@'127.0.0.1' WITH GRANT OPTION;
CREATE DATABASE IF NOT EXISTS road_safety CHARACTER SET utf8mb4;
FLUSH PRIVILEGES;
SQL
  echo "[db] MariaDB up on 127.0.0.1:$DB_PORT"
}

case "${1:-start}" in
  start)
    start_db
    ( cd "$ROOT/backend" && npm run db:migrate >/dev/null 2>&1 && npm run db:seed >/dev/null 2>&1 || true )
    ( cd "$ROOT/backend"  && npm run dev  > "$DDIR/backend.log"  2>&1 & echo $! > "$DDIR/backend.pid" )
    ( cd "$ROOT/frontend" && npm run dev  > "$DDIR/frontend.log" 2>&1 & echo $! > "$DDIR/frontend.pid" )
    ( cd "$ROOT/ai-worker" && WORKER_BACKEND_URL="http://localhost:9522/api/v1" INGEST_API_KEY="worker-shared-secret" \
        npm start > "$DDIR/worker.log" 2>&1 & echo $! > "$DDIR/worker.pid" )
    sleep 6
    echo "[ok] backend :9522  frontend :9502  worker running"
    echo "     http://localhost:9502  ·  http://p2.sumzip.com (외부 프록시 경유)"
    ;;
  stop)
    for p in worker frontend backend; do [ -f "$DDIR/$p.pid" ] && kill "$(cat "$DDIR/$p.pid")" 2>/dev/null && echo "[stop] $p"; done
    pkill -f "ts-node-dev" 2>/dev/null || true; pkill -f "vite" 2>/dev/null || true
    mysqladmin --socket="$DDIR/my.sock" -u root -psecret shutdown 2>/dev/null && echo "[stop] db" || true
    ;;
  status)
    curl -s -m 5 -o /dev/null -w "backend  :9522 → %{http_code}\n" http://localhost:9522/api/v1/health || true
    curl -s -m 5 -o /dev/null -w "frontend :9502 → %{http_code}\n" http://localhost:9502/ || true
    curl -s -m 5 -o /dev/null -w "domain   :80   → %{http_code}\n" http://p2.sumzip.com/ || true
    ;;
esac
