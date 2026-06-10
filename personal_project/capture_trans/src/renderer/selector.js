const canvas = document.querySelector('#screen');
const box = document.querySelector('#box');
const ctx = canvas.getContext('2d', { alpha: false });
let image = null;
let start = null;
let current = null;
let dragging = false;
let finished = false;
let raf = 0;

window.captureTrans.onSelectorScreenshot(async (data) => {
  image = await loadImage(data.dataUrl);
  resize();
});
window.addEventListener('resize', resize);
window.addEventListener('keydown', (event) => { if (event.key === 'Escape') finish(null); });
window.addEventListener('pointerup', finishSelection);
window.addEventListener('pointercancel', () => finish(null));
canvas.addEventListener('pointerdown', startSelection);
canvas.addEventListener('pointermove', moveSelection);

function resize() {
  canvas.width = window.innerWidth;
  canvas.height = window.innerHeight;
  drawScreen();
}
function drawScreen() {
  if (!image) return;
  ctx.clearRect(0, 0, canvas.width, canvas.height);
  ctx.drawImage(image, 0, 0, canvas.width, canvas.height);
}
function startSelection(event) {
  if (!image || finished) return;
  event.preventDefault();
  dragging = true;
  start = point(event);
  current = start;
  try { canvas.setPointerCapture(event.pointerId); } catch {}
  scheduleBoxDraw();
}
function moveSelection(event) {
  if (!dragging || !start || finished) return;
  event.preventDefault();
  current = point(event);
  scheduleBoxDraw();
}
function scheduleBoxDraw() {
  if (raf) return;
  raf = requestAnimationFrame(() => { raf = 0; drawBox(); });
}
function point(event) { return { x: event.clientX, y: event.clientY }; }
function getRect() {
  const x = Math.min(start.x, current.x), y = Math.min(start.y, current.y);
  return { x, y, width: Math.abs(current.x - start.x), height: Math.abs(current.y - start.y) };
}
function drawBox() {
  if (!start || !current) return;
  const rect = getRect();
  box.style.display = 'block';
  box.style.transform = `translate(${rect.x}px, ${rect.y}px)`;
  box.style.width = `${rect.width}px`;
  box.style.height = `${rect.height}px`;
}
function finishSelection(event) {
  if (!dragging || !start || !current || finished) return;
  if (event) { event.preventDefault(); current = point(event); }
  dragging = false;
  const rect = getRect();
  if (rect.width < 10 || rect.height < 10) return finish(null);
  const scaleX = image.naturalWidth / window.innerWidth;
  const scaleY = image.naturalHeight / window.innerHeight;
  const sx = Math.round(rect.x * scaleX);
  const sy = Math.round(rect.y * scaleY);
  const sw = Math.max(1, Math.round(rect.width * scaleX));
  const sh = Math.max(1, Math.round(rect.height * scaleY));
  const crop = document.createElement('canvas');
  crop.width = sw;
  crop.height = sh;
  crop.getContext('2d', { alpha: false }).drawImage(image, sx, sy, sw, sh, 0, 0, sw, sh);
  finish({ imageDataUrl: crop.toDataURL('image/png'), rect, sourceSize: { width: image.naturalWidth, height: image.naturalHeight } });
}
function finish(result) {
  if (finished) return;
  finished = true;
  window.captureTrans.selectorDone(result);
}
function loadImage(src) { return new Promise((resolve, reject) => { const img = new Image(); img.onload = () => resolve(img); img.onerror = reject; img.src = src; }); }
