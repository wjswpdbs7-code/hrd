import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import path from 'node:path';

const root = path.resolve(import.meta.dirname, '..');
const read = (relativePath) => fs.readFileSync(path.join(root, relativePath), 'utf8');

test('startup UI avoids network-blocking fonts and title-style chrome', () => {
  const html = read('src/renderer/index.html');
  assert.doesNotMatch(html, /fonts\.googleapis\.com|fonts\.gstatic\.com/);
  assert.doesNotMatch(html, /<h1\b|<h2\b|class="brand"|Capture Trans<\/strong>/);
  assert.match(html, /<title><\/title>/);
  assert.match(html, /data-tab="settings"/);
  assert.match(html, /data-panel="settings"/);
  assert.match(html, /data-tab="results"/);
  assert.match(html, /data-tab="texts"/);
});

test('renderer binds controls before async settings load and capture does not wait for disk save', () => {
  const app = read('src/renderer/app.js');
  assert.match(app, /function init\(\)\s*{[\s\S]*bindEvents\(\);[\s\S]*requestAnimationFrame\(loadSettingsInBackground\)/);
  assert.match(app, /function loadSettingsInBackground\(\)/);
  const captureWorkflow = app.match(/async function runCaptureWorkflow\(\) \{[\s\S]*?\n\}/)?.[0] || '';
  assert.match(captureWorkflow, /refreshSettingsFromForm\(\)/);
  assert.match(captureWorkflow, /selectRegion\(\)/);
  assert.doesNotMatch(captureWorkflow, /await saveSettings\(\)/);
});

test('main window opens as a lightweight utility without visible app title or menu bar', () => {
  const main = read('main.cjs');
  assert.match(main, /title:\s*''/);
  assert.match(main, /autoHideMenuBar:\s*true/);
  assert.match(main, /disable-features['"],\s*['"]CalculateNativeWinOcclusion/);
});
