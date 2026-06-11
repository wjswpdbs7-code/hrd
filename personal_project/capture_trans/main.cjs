const { app, BrowserWindow, desktopCapturer, globalShortcut, ipcMain, clipboard, dialog, nativeImage, screen } = require('electron/main');
const path = require('node:path');
const fs = require('node:fs/promises');
const { normalizeTesseractPayload } = require('./src/shared/ocrNormalize.cjs');
const { mergeOcrPayloads } = require('./src/shared/ocrMerge.cjs');

app.commandLine.appendSwitch('disable-features', 'CalculateNativeWinOcclusion');

const rootDir = __dirname;
let mainWindow;
let selectorWindow;
let tesseractModulePromise;
let ocrWorker;
let ocrWorkerLanguages;

function createMainWindow() {
  mainWindow = new BrowserWindow({
    width: 1080,
    height: 720,
    minWidth: 860,
    minHeight: 560,
    backgroundColor: '#08090a',
    title: '',
    autoHideMenuBar: true,
    show: true,
    webPreferences: {
      preload: path.join(rootDir, 'src/main/preload.cjs'),
      contextIsolation: true,
      nodeIntegration: false
    }
  });
  mainWindow.loadFile(path.join(rootDir, 'src/renderer/index.html'));
}

function defaultSettings() {
  return {
    googleTranslationApiKey: '',
    defaultTargetLanguage: 'ko',
    defaultSourceLanguage: 'auto',
    ocrLanguages: 'eng+kor',
    enableTranslationApi: true,
    maxCharsPerRun: 5000,
    maxCharsPerDay: 30000,
    maxCharsPerMonth: 300000,
    monthlyBudgetKrw: 10000
  };
}

function settingsPath() {
  return path.join(app.getPath('userData'), 'settings.json');
}

async function loadBundledSettings() {
  try {
    return JSON.parse(await fs.readFile(path.join(rootDir, 'config/settings.json'), 'utf8'));
  } catch {
    return {};
  }
}

async function loadSettings() {
  const userSettingsPath = settingsPath();
  const fallback = { ...defaultSettings(), ...(await loadBundledSettings()) };
  try {
    const saved = JSON.parse(await fs.readFile(userSettingsPath, 'utf8'));
    const migrated = { ...fallback, ...saved };
    let changed = false;
    if (!String(saved.googleTranslationApiKey || '').trim() && String(fallback.googleTranslationApiKey || '').trim()) {
      migrated.googleTranslationApiKey = fallback.googleTranslationApiKey;
      changed = true;
    }
    if (!Object.prototype.hasOwnProperty.call(saved, 'monthlyBudgetKrw')) {
      migrated.enableTranslationApi = true;
      migrated.monthlyBudgetKrw = 10000;
      migrated.maxCharsPerMonth = Math.min(Number(migrated.maxCharsPerMonth || 300000), 300000);
      changed = true;
    }
    if (changed) await fs.writeFile(userSettingsPath, JSON.stringify(migrated, null, 2));
    return migrated;
  } catch {
    await fs.mkdir(path.dirname(userSettingsPath), { recursive: true });
    await fs.writeFile(userSettingsPath, JSON.stringify(fallback, null, 2));
    return fallback;
  }
}

async function saveSettings(settings) {
  const userSettingsPath = settingsPath();
  await fs.mkdir(path.dirname(userSettingsPath), { recursive: true });
  await fs.writeFile(userSettingsPath, JSON.stringify(settings, null, 2));
  return settings;
}

async function getPrimaryScreenshot() {
  const display = screen.getPrimaryDisplay();
  const { width, height } = display.size;
  const sources = await desktopCapturer.getSources({ types: ['screen'], thumbnailSize: { width, height } });
  const source = sources[0];
  if (!source) throw new Error('No screen source found.');
  return { dataUrl: source.thumbnail.toDataURL(), width, height, scaleFactor: display.scaleFactor };
}

async function openSelector() {
  const shouldRestoreMain = mainWindow && !mainWindow.isDestroyed() && mainWindow.isVisible();
  if (shouldRestoreMain) {
    mainWindow.hide();
    await sleep(180);
  }

  const restoreMainWindow = () => {
    if (shouldRestoreMain && mainWindow && !mainWindow.isDestroyed()) {
      mainWindow.show();
      mainWindow.focus();
    }
  };

  try {
    const screenshot = await getPrimaryScreenshot();
    if (selectorWindow && !selectorWindow.isDestroyed()) selectorWindow.close();
    selectorWindow = new BrowserWindow({
      fullscreen: true,
      frame: false,
      transparent: false,
      alwaysOnTop: true,
      skipTaskbar: true,
      backgroundColor: '#08090a',
      webPreferences: {
        preload: path.join(rootDir, 'src/main/preload.cjs'),
        contextIsolation: true,
        nodeIntegration: false
      }
    });
    await selectorWindow.loadFile(path.join(rootDir, 'src/renderer/selector.html'));
    selectorWindow.webContents.send('selector:screenshot', screenshot);
    return await new Promise((resolve) => {
      let settled = false;
      const finish = (result) => {
        if (settled) return;
        settled = true;
        if (selectorWindow && !selectorWindow.isDestroyed()) selectorWindow.close();
        restoreMainWindow();
        resolve(result);
      };
      ipcMain.once('selector:done', (_event, result) => finish(result));
      selectorWindow.on('closed', () => finish(null));
    });
  } catch (error) {
    restoreMainWindow();
    throw error;
  }
}

function sleep(ms) {
  return new Promise((resolve) => setTimeout(resolve, ms));
}

function dataUrlToImage(dataUrl) {
  return nativeImage.createFromDataURL(dataUrl);
}

async function recognizeWithLayout(imageDataUrl, languages) {
  const worker = await getOcrWorker(languages);
  return worker.recognize(imageDataUrl, {}, { text: true, blocks: true });
}

async function getOcrWorker(languages) {
  if (ocrWorker && ocrWorkerLanguages === languages) return ocrWorker;
  await terminateOcrWorker();
  const { createWorker } = await getTesseractModule();
  ocrWorker = await createWorker(languages);
  ocrWorkerLanguages = languages;
  return ocrWorker;
}

async function getTesseractModule() {
  if (!tesseractModulePromise) tesseractModulePromise = import('tesseract.js');
  return tesseractModulePromise;
}

async function terminateOcrWorker() {
  if (!ocrWorker) return;
  const worker = ocrWorker;
  ocrWorker = null;
  ocrWorkerLanguages = null;
  await worker.terminate().catch(() => {});
}

app.whenReady().then(() => {
  createMainWindow();
  globalShortcut.register('CommandOrControl+Shift+T', () => mainWindow?.webContents.send('capture:shortcut'));
  app.on('activate', () => BrowserWindow.getAllWindows().length === 0 && createMainWindow());
});

app.on('will-quit', () => {
  globalShortcut.unregisterAll();
  terminateOcrWorker();
});
app.on('window-all-closed', () => { if (process.platform !== 'darwin') app.quit(); });

ipcMain.handle('settings:load', loadSettings);
ipcMain.handle('settings:save', (_event, settings) => saveSettings(settings));
ipcMain.handle('capture:select-region', openSelector);
ipcMain.handle('ocr:recognize', async (_event, { imageDataUrl, ocrImageDataUrls = [], languages }) => {
  const images = [imageDataUrl, ...ocrImageDataUrls].filter(Boolean);
  const payloads = [];
  for (const image of images) {
    const result = await recognizeWithLayout(image, languages || 'eng+kor');
    payloads.push(normalizeTesseractPayload(result));
  }
  return mergeOcrPayloads(payloads);
});
ipcMain.handle('clipboard:write-image', (_event, dataUrl) => clipboard.writeImage(dataUrlToImage(dataUrl)));
ipcMain.handle('clipboard:write-text', (_event, text) => clipboard.writeText(text || ''));
ipcMain.handle('file:save-image', async (_event, dataUrl) => {
  const { canceled, filePath } = await dialog.showSaveDialog(mainWindow, {
    title: '번역 캡처 이미지 저장',
    defaultPath: `capture-trans-${Date.now()}.png`,
    filters: [{ name: 'PNG Image', extensions: ['png'] }]
  });
  if (canceled || !filePath) return null;
  const base64 = dataUrl.replace(/^data:image\/png;base64,/, '');
  await fs.writeFile(filePath, Buffer.from(base64, 'base64'));
  return filePath;
});
