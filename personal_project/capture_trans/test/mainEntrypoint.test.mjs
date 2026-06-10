import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import path from 'node:path';

const root = path.resolve(import.meta.dirname, '..');

test('Electron main entrypoint is at project root so Electron built-in module wins over npm package', () => {
  const pkg = JSON.parse(fs.readFileSync(path.join(root, 'package.json'), 'utf8'));
  assert.equal(pkg.main, 'main.cjs');
  const source = fs.readFileSync(path.join(root, pkg.main), 'utf8');
  assert.match(source, /require\('electron\/main'\)/);
  assert.match(source, /import\('tesseract\.js'\)/);
  assert.doesNotMatch(source, /require\('tesseract\.js'\)/);
  assert.match(source, /createWorker/);
  assert.match(source, /blocks:\s*true/);
  assert.match(source, /normalizeTesseractPayload\(result\)/);
  assert.match(source, /mainWindow\.hide\(\)/);
  assert.match(source, /mainWindow\.show\(\)/);
  assert.doesNotMatch(source, /result\.data\.words\.map/);
});

test('bundled settings include a usable Translation API key and enabled limited translation', () => {
  const settings = JSON.parse(fs.readFileSync(path.join(root, 'config/settings.json'), 'utf8'));
  assert.equal(settings.enableTranslationApi, true);
  assert.equal(typeof settings.googleTranslationApiKey, 'string');
  assert.ok(settings.googleTranslationApiKey.length > 30);
  assert.equal(settings.monthlyBudgetKrw, 10000);
});
