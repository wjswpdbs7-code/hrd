import test from 'node:test';
import assert from 'node:assert/strict';
import { wrapText, fitTextToBox } from '../src/shared/textLayout.mjs';

test('wrapText keeps lines within max width when possible', () => {
  const measure = (text, size = 16) => text.length * size * 0.5;
  const lines = wrapText('Windows capture translation overlay', 80, measure, 16);
  assert.ok(lines.length > 1);
  for (const line of lines) assert.ok(measure(line, 16) <= 80);
});

test('fitTextToBox lowers font size until translated text fits the box height', () => {
  const measure = (text, size) => text.length * size * 0.55;
  const fitted = fitTextToBox('A fairly long translated sentence for a narrow OCR box', { width: 120, height: 48 }, measure, { maxSize: 18, minSize: 8 });
  assert.ok(fitted.fontSize <= 18);
  assert.ok(fitted.fontSize >= 8);
  assert.ok(fitted.lines.length * fitted.fontSize * 1.25 <= 48);
});
