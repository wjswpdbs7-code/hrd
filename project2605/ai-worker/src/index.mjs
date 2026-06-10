// AI 분석 워커 (스켈레톤)
// ─────────────────────────────────────────────────────────────
// 실제 구현 위치(TODO):
//   1) OpenCV 로 라이브 스트림/녹화 프레임 디코드·샘플링  (R-2, computer-vision-opencv 스킬)
//   2) YOLO 등 객체 탐지 → 위험요소 분류·위험도·신뢰도 산출
//   3) 번호판·얼굴 비식별(마스킹) 후 스냅샷 저장              (R-3, FR-026)
//   4) 아래 postDetection() 으로 backend /ingest/detections 전송
// 이 스켈레톤은 데모용으로 주기적으로 합성 탐지를 전송한다.

const BACKEND = process.env.WORKER_BACKEND_URL ?? 'http://localhost:9522/api/v1';
const API_KEY = process.env.INGEST_API_KEY ?? 'worker-shared-secret';
const HAZARDS = ['pothole', 'obstacle', 'waste_tire', 'damaged_facility'];
const RISKS = ['high', 'medium', 'low'];

function sample(arr) { return arr[Math.floor(Math.random() * arr.length)]; }

async function postDetection() {
  const body = {
    cctv_id: 1,
    hazard_type: sample(HAZARDS),
    risk_level: sample(RISKS),
    confidence: Number((0.5 + Math.random() * 0.5).toFixed(3)),
    latitude: 37.4979 + (Math.random() - 0.5) * 0.001,
    longitude: 127.0276 + (Math.random() - 0.5) * 0.001,
    snapshot_url: '/snapshots/demo-masked.jpg', // 비식별 처리된 이미지 경로
    detected_at: new Date().toISOString().slice(0, 19).replace('T', ' '),
  };
  try {
    const res = await fetch(`${BACKEND}/ingest/detections`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json', 'x-api-key': API_KEY },
      body: JSON.stringify(body),
    });
    console.log(`[worker] sent ${body.hazard_type}/${body.risk_level} → ${res.status}`);
  } catch (e) {
    console.error('[worker] ingest 전송 실패:', e.message);
  }
}

console.log(`[worker] 시작 — backend=${BACKEND}`);
setInterval(postDetection, 15000); // 15초마다 데모 탐지 전송
postDetection();
