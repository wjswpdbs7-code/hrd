import { translateTexts } from '../shared/googleTranslate.mjs';
import { chooseOverlayTextBoxes } from '../shared/ocrMapping.mjs';
import { averageRegionColor, computeOverlayFill, normalizeOcrBoxForImage, planOverlayBoxes } from '../shared/overlayModel.mjs';
import { fitTextToBox } from '../shared/textLayout.mjs';
import { checkTranslationUsage, recordTranslationUsage, resetExpiredUsage } from '../shared/usageGuard.mjs';

const USAGE_KEY = 'capture-trans.translationUsage';
const UI_FONT_STACK = "Arial, 'Malgun Gothic', 'Noto Sans CJK KR', 'Noto Sans KR', 'Segoe UI', system-ui, sans-serif";
const DEFAULT_SETTINGS = {
  googleTranslationApiKey: '',
  defaultTargetLanguage: 'ko',
  defaultSourceLanguage: 'auto',
  ocrLanguages: 'eng+kor',
  enableTranslationApi: true,
  maxCharsPerRun: 5000,
  maxCharsPerDay: 30000,
  maxCharsPerMonth: 300000
};
const els = {
  captureBtn: document.querySelector('#captureBtn'),
  tabs: [...document.querySelectorAll('.tab')],
  panels: [...document.querySelectorAll('.tab-panel')],
  targetLanguage: document.querySelector('#targetLanguage'),
  sourceLanguage: document.querySelector('#sourceLanguage'),
  ocrLanguages: document.querySelector('#ocrLanguages'),
  enableTranslationApi: document.querySelector('#enableTranslationApi'),
  maxCharsPerRun: document.querySelector('#maxCharsPerRun'),
  maxCharsPerDay: document.querySelector('#maxCharsPerDay'),
  maxCharsPerMonth: document.querySelector('#maxCharsPerMonth'),
  usageMeter: document.querySelector('#usageMeter'),
  apiKey: document.querySelector('#apiKey'),
  saveSettingsBtn: document.querySelector('#saveSettingsBtn'),
  status: document.querySelector('#status'),
  originalCanvas: document.querySelector('#originalCanvas'),
  translatedCanvas: document.querySelector('#translatedCanvas'),
  empty: document.querySelector('#emptyState'),
  translatedEmpty: document.querySelector('.translated-empty'),
  copyOriginalImageBtn: document.querySelector('#copyOriginalImageBtn'),
  saveOriginalImageBtn: document.querySelector('#saveOriginalImageBtn'),
  copyTranslatedImageBtn: document.querySelector('#copyTranslatedImageBtn'),
  saveTranslatedImageBtn: document.querySelector('#saveTranslatedImageBtn'),
  copyOriginalBtn: document.querySelector('#copyOriginalBtn'),
  copyTranslatedBtn: document.querySelector('#copyTranslatedBtn'),
  originalText: document.querySelector('#originalText'),
  translatedText: document.querySelector('#translatedText')
};

let state = { settings: { ...DEFAULT_SETTINGS }, usage: loadUsage(), originalImageDataUrl: '', translatedImageDataUrl: '', originalText: '', translatedText: '' };

init();

function init() {
  applySettingsToForm(state.settings);
  state.usage = resetExpiredUsage(state.usage);
  saveUsage();
  updateUsageMeter();
  bindEvents();
  setStatus('준비됨');
  window.requestAnimationFrame(loadSettingsInBackground);
}

async function loadSettingsInBackground() {
  try {
    state.settings = { ...DEFAULT_SETTINGS, ...(await window.captureTrans.loadSettings()) };
    applySettingsToForm(state.settings);
    updateUsageMeter();
  } catch (error) {
    console.error(error);
    setStatus('설정 로드 실패: 기본값으로 시작합니다.');
  }
}

function applySettingsToForm(settings) {
  els.targetLanguage.value = settings.defaultTargetLanguage || 'ko';
  els.sourceLanguage.value = settings.defaultSourceLanguage || 'auto';
  els.ocrLanguages.value = settings.ocrLanguages || 'eng+kor';
  els.enableTranslationApi.checked = Boolean(settings.enableTranslationApi);
  els.maxCharsPerRun.value = settings.maxCharsPerRun || 5000;
  els.maxCharsPerDay.value = settings.maxCharsPerDay || 30000;
  els.maxCharsPerMonth.value = settings.maxCharsPerMonth || 300000;
  els.apiKey.value = settings.googleTranslationApiKey || '';
}

function bindEvents() {
  els.captureBtn.addEventListener('click', runCaptureWorkflow);
  els.tabs.forEach((tab) => tab.addEventListener('click', () => activateTab(tab.dataset.tab)));
  els.saveSettingsBtn.addEventListener('click', saveSettings);
  els.copyOriginalImageBtn.addEventListener('click', () => copyImage(state.originalImageDataUrl, '원본 이미지를 클립보드에 복사했습니다.'));
  els.saveOriginalImageBtn.addEventListener('click', () => saveImage(state.originalImageDataUrl, '원본 PNG로 저장했습니다.'));
  els.copyTranslatedImageBtn.addEventListener('click', () => copyImage(state.translatedImageDataUrl, '번역 이미지를 클립보드에 복사했습니다.'));
  els.saveTranslatedImageBtn.addEventListener('click', () => saveImage(state.translatedImageDataUrl, '번역 PNG로 저장했습니다.'));
  els.copyOriginalBtn.addEventListener('click', () => window.captureTrans.copyText(state.originalText).then(() => setStatus('원본 텍스트를 복사했습니다.')));
  els.copyTranslatedBtn.addEventListener('click', () => window.captureTrans.copyText(state.translatedText).then(() => setStatus('번역 텍스트를 복사했습니다.')));
  window.captureTrans.onShortcut(runCaptureWorkflow);
}

async function copyImage(dataUrl, message) {
  if (!dataUrl) return;
  await window.captureTrans.copyImage(dataUrl);
  setStatus(message);
}

async function saveImage(dataUrl, message) {
  if (!dataUrl) return;
  setStatus((await window.captureTrans.saveImage(dataUrl)) ? message : '저장이 취소되었습니다.');
}

async function saveSettings() {
  state.settings = await window.captureTrans.saveSettings(readSettingsFromForm());
  updateUsageMeter();
  setStatus('설정을 저장했습니다.');
}

function activateTab(name) {
  els.tabs.forEach((tab) => tab.classList.toggle('active', tab.dataset.tab === name));
  els.panels.forEach((panel) => panel.classList.toggle('active', panel.dataset.panel === name));
}

function refreshSettingsFromForm() {
  state.settings = { ...state.settings, ...readSettingsFromForm() };
  updateUsageMeter();
}

function readSettingsFromForm() {
  return {
    googleTranslationApiKey: els.apiKey.value.trim(),
    defaultTargetLanguage: els.targetLanguage.value,
    defaultSourceLanguage: els.sourceLanguage.value,
    ocrLanguages: els.ocrLanguages.value.trim() || 'eng+kor',
    enableTranslationApi: els.enableTranslationApi.checked,
    maxCharsPerRun: Number(els.maxCharsPerRun.value || 5000),
    maxCharsPerDay: Number(els.maxCharsPerDay.value || 30000),
    maxCharsPerMonth: Number(els.maxCharsPerMonth.value || 300000)
  };
}

async function runCaptureWorkflow() {
  try {
    refreshSettingsFromForm();
    activateTab('results');
    setBusy(true, '영역을 선택하세요. 앱 창은 잠시 숨겨집니다.');
    const capture = await window.captureTrans.selectRegion();
    if (!capture?.imageDataUrl) { setBusy(false, '캡처가 취소되었습니다.'); return; }
    state.originalImageDataUrl = capture.imageDataUrl;
    await drawImageToCanvas(els.originalCanvas, state.originalImageDataUrl);
    setOriginalPreviewReady();

    setStatus('OCR용 고대비 이미지를 생성하는 중...');
    const ocrImageDataUrls = await createOcrImageVariants(capture.imageDataUrl);
    setStatus('OCR로 텍스트를 추출하는 중...');
    const ocr = await window.captureTrans.recognize({ imageDataUrl: capture.imageDataUrl, ocrImageDataUrls, languages: state.settings.ocrLanguages });
    let boxes = chooseOverlayTextBoxes(ocr);
    state.originalText = boxes.map((b) => b.text).join('\n');
    els.originalText.value = state.originalText || ocr.text || '';
    if (boxes.length === 0) throw new Error('텍스트 영역을 찾지 못했습니다. 더 선명한 영역을 선택해 주세요.');

    const sourceTexts = boxes.map((b) => b.text);
    const usageCheck = checkTranslationUsage({ texts: sourceTexts, settings: state.settings, usage: state.usage });
    if (!usageCheck.ok) throw new Error(usageCheck.reason);
    if (!state.settings.googleTranslationApiKey) throw new Error('API 키가 비어 있습니다. 키를 입력한 뒤 설정을 저장하세요.');

    setStatus(`Google Cloud Translation으로 번역하는 중... 요청 ${usageCheck.requestedChars}자`);
    const source = state.settings.defaultSourceLanguage === 'auto' ? '' : state.settings.defaultSourceLanguage;
    const translated = await translateTexts(sourceTexts, state.settings.defaultTargetLanguage, state.settings.googleTranslationApiKey, source);
    state.usage = recordTranslationUsage(state.usage, usageCheck.requestedChars);
    saveUsage();
    updateUsageMeter();
    state.translatedText = translated.join('\n');
    els.translatedText.value = state.translatedText;

    setStatus('원본 텍스트 영역을 지우고 번역 이미지를 렌더링하는 중...');
    state.translatedImageDataUrl = await renderTranslatedImage(capture.imageDataUrl, boxes, translated);
    setTranslatedPreviewReady();
    setBusy(false, '완료: 원본/번역 이미지를 각각 복사하거나 저장할 수 있습니다.');
  } catch (error) {
    console.error(error);
    setBusy(false, `오류: ${error.message}`);
  }
}

async function renderTranslatedImage(imageDataUrl, boxes, translated) {
  const image = await loadImage(imageDataUrl);
  const canvas = els.translatedCanvas;
  canvas.width = image.naturalWidth;
  canvas.height = image.naturalHeight;
  const ctx = canvas.getContext('2d');
  ctx.drawImage(image, 0, 0);
  ctx.textBaseline = 'top';
  const sizes = { ocrWidth: image.naturalWidth, ocrHeight: image.naturalHeight, imageWidth: image.naturalWidth, imageHeight: image.naturalHeight };

  const normalizedBoxes = boxes.map((box) => normalizeOcrBoxForImage(box, sizes));
  const layoutBoxes = planOverlayBoxes(normalizedBoxes, canvas.width, canvas.height, { padding: 2, gutter: 4 });

  layoutBoxes.forEach((targetBox, index) => {
    const fill = computeOverlayFill(averageRegionColor(ctx, targetBox));
    const text = translated[index] || '';
    ctx.fillStyle = fill.background;
    ctx.fillRect(targetBox.x, targetBox.y, targetBox.width, targetBox.height);
    ctx.strokeStyle = fill.border;
    ctx.strokeRect(targetBox.x + 0.5, targetBox.y + 0.5, Math.max(0, targetBox.width - 1), Math.max(0, targetBox.height - 1));

    const isLineBox = targetBox.height <= 34;
    const canUseTwoLines = targetBox.availableGap > targetBox.height * 0.65 || targetBox.height > 22;
    const maxLines = isLineBox ? (canUseTwoLines ? 2 : 1) : 5;
    const maxSize = Math.max(7, Math.min(24, targetBox.height * (isLineBox ? 0.86 : 0.68)));
    const fitted = fitTextToBox(text, targetBox, (value, size) => {
      ctx.font = `500 ${size}px ${UI_FONT_STACK}`;
      return ctx.measureText(value).width;
    }, { maxSize, minSize: 5, lineHeight: 1.03, horizontalPadding: 2, verticalPadding: 1, maxLines });
    ctx.save();
    ctx.beginPath();
    ctx.rect(targetBox.x, targetBox.y, targetBox.width, targetBox.height);
    ctx.clip();
    ctx.font = `500 ${fitted.fontSize}px ${UI_FONT_STACK}`;
    ctx.fillStyle = fill.text;
    fitted.lines.forEach((line, lineIndex) => ctx.fillText(line, targetBox.x + fitted.horizontalPadding, targetBox.y + fitted.verticalPadding + lineIndex * fitted.fontSize * fitted.lineHeight));
    ctx.restore();
  });
  return canvas.toDataURL('image/png');
}

async function createOcrImageVariants(imageDataUrl) {
  const image = await loadImage(imageDataUrl);
  const canvas = document.createElement('canvas');
  canvas.width = image.naturalWidth;
  canvas.height = image.naturalHeight;
  const ctx = canvas.getContext('2d');
  ctx.drawImage(image, 0, 0);
  const imageData = ctx.getImageData(0, 0, canvas.width, canvas.height);
  const background = estimateDominantColor(imageData.data, canvas.width, canvas.height);
  const mask = ctx.createImageData(canvas.width, canvas.height);
  for (let i = 0; i < imageData.data.length; i += 4) {
    const r = imageData.data[i];
    const g = imageData.data[i + 1];
    const b = imageData.data[i + 2];
    const distance = Math.hypot(r - background[0], g - background[1], b - background[2]);
    const luminance = 0.2126 * r + 0.7152 * g + 0.0722 * b;
    const isTextCandidate = distance > 10 || luminance > 55;
    const value = isTextCandidate ? 0 : 255;
    mask.data[i] = value;
    mask.data[i + 1] = value;
    mask.data[i + 2] = value;
    mask.data[i + 3] = 255;
  }
  ctx.putImageData(mask, 0, 0);
  const variants = [canvas.toDataURL('image/png')];
  const brightBand = createBrightBandOnlyImage(image);
  if (brightBand) variants.push(brightBand);
  return variants;
}

function createBrightBandOnlyImage(image) {
  const source = document.createElement('canvas');
  source.width = image.naturalWidth;
  source.height = image.naturalHeight;
  const sourceCtx = source.getContext('2d');
  sourceCtx.drawImage(image, 0, 0);
  const imageData = sourceCtx.getImageData(0, 0, source.width, source.height);
  const brightRows = findBrightTextRows(imageData.data, source.width, source.height);
  if (brightRows.length === 0) return '';

  const out = document.createElement('canvas');
  out.width = source.width;
  out.height = source.height;
  const outCtx = out.getContext('2d');
  outCtx.fillStyle = '#ffffff';
  outCtx.fillRect(0, 0, out.width, out.height);
  for (const { y0, y1 } of brightRows) {
    outCtx.drawImage(source, 0, y0, source.width, y1 - y0, 0, y0, source.width, y1 - y0);
  }
  return out.toDataURL('image/png');
}

function findBrightTextRows(data, width, height) {
  const rows = [];
  const ranges = [];
  for (let y = 0; y < height; y += 1) {
    let bright = 0;
    for (let x = 0; x < width; x += 4) {
      const index = (y * width + x) * 4;
      const r = data[index];
      const g = data[index + 1];
      const b = data[index + 2];
      const luminance = 0.2126 * r + 0.7152 * g + 0.0722 * b;
      if (luminance > 180) bright += 1;
    }
    if (bright > width / 10) rows.push(y);
  }
  if (rows.length === 0) return ranges;
  let start = rows[0];
  let previous = rows[0];
  for (const row of rows.slice(1)) {
    if (row - previous > 2) {
      pushBrightRange(ranges, start, previous, height);
      start = row;
    }
    previous = row;
  }
  pushBrightRange(ranges, start, previous, height);
  return ranges;
}

function pushBrightRange(ranges, start, end, height) {
  if (end - start < 8) return;
  ranges.push({ y0: Math.max(0, start - 4), y1: Math.min(height, end + 5) });
}

function estimateDominantColor(data, width, height) {
  const buckets = new Map();
  const step = Math.max(1, Math.floor(Math.sqrt((width * height) / 2500)));
  for (let y = 0; y < height; y += step) {
    for (let x = 0; x < width; x += step) {
      const index = (y * width + x) * 4;
      const r = data[index];
      const g = data[index + 1];
      const b = data[index + 2];
      const key = `${r >> 4},${g >> 4},${b >> 4}`;
      buckets.set(key, (buckets.get(key) || 0) + 1);
    }
  }
  const [key] = [...buckets.entries()].sort((a, b) => b[1] - a[1])[0] || ['2,2,2'];
  return key.split(',').map((value) => Number(value) * 16 + 8);
}

async function drawImageToCanvas(canvas, dataUrl) {
  const image = await loadImage(dataUrl);
  canvas.width = image.naturalWidth;
  canvas.height = image.naturalHeight;
  canvas.getContext('2d').drawImage(image, 0, 0);
}

function loadUsage() { try { return JSON.parse(localStorage.getItem(USAGE_KEY) || '{}'); } catch { return {}; } }
function saveUsage() { localStorage.setItem(USAGE_KEY, JSON.stringify(state.usage)); }
function updateUsageMeter() {
  const usage = resetExpiredUsage(state.usage);
  els.usageMeter.textContent = `사용량: 오늘 ${usage.dayChars}/${state.settings.maxCharsPerDay || 30000}자 · 이번 달 ${usage.monthChars}/${state.settings.maxCharsPerMonth || 300000}자`;
}
function setOriginalPreviewReady() {
  els.empty.style.display = 'none';
  els.originalCanvas.style.display = 'block';
  for (const button of [els.copyOriginalImageBtn, els.saveOriginalImageBtn, els.copyOriginalBtn]) button.disabled = false;
}
function setTranslatedPreviewReady() {
  els.translatedEmpty.style.display = 'none';
  els.translatedCanvas.style.display = 'block';
  for (const button of [els.copyTranslatedImageBtn, els.saveTranslatedImageBtn, els.copyTranslatedBtn]) button.disabled = false;
}
function setBusy(isBusy, message) { els.captureBtn.disabled = isBusy; setStatus(message); }
function setStatus(message) { els.status.textContent = message; }
function loadImage(src) { return new Promise((resolve, reject) => { const img = new Image(); img.onload = () => resolve(img); img.onerror = reject; img.src = src; }); }
async function getImageSize(src) { const img = await loadImage(src); return { width: img.naturalWidth, height: img.naturalHeight }; }
