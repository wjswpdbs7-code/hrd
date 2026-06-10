import test from 'node:test';
import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
const require = createRequire(import.meta.url);
const { mergeOcrPayloads } = require('../src/shared/ocrMerge.cjs');

test('mergeOcrPayloads supplements missing low-contrast lines from enhanced OCR pass', () => {
  const original = {
    text: '4. Many developers are now creating customized applications.',
    lines: [
      { text: '4. Many developers are now creating customized applications.', confidence: 95, bbox: { x0: 10, y0: 160, x1: 900, y1: 186 } }
    ],
    words: []
  };
  const enhanced = {
    text: '1. Technology is evolving faster today.\n4. Many developers are now creating customize] applications.',
    lines: [
      { text: '1. Technology is evolving faster today.', confidence: 72, bbox: { x0: 10, y0: 18, x1: 760, y1: 45 } },
      { text: '4. Many developers are now creating customize] applications.', confidence: 61, bbox: { x0: 10, y0: 160, x1: 900, y1: 186 } }
    ],
    words: []
  };
  const merged = mergeOcrPayloads([original, enhanced]);
  assert.equal(merged.lines.length, 2);
  assert.equal(merged.lines[0].text, '1. Technology is evolving faster today.');
  assert.equal(merged.lines[1].text, '4. Many developers are now creating customized applications.');
});

test('mergeOcrPayloads filters decorative separator noise from enhanced OCR pass', () => {
  const merged = mergeOcrPayloads([{ lines: [
    { text: '__________________________|', confidence: 20, bbox: { x0: 1, y0: 100, x1: 600, y1: 110 } },
    { text: '12. Cloud based translation services provide accurate results.', confidence: 70, bbox: { x0: 10, y0: 520, x1: 760, y1: 545 } }
  ], words: [] }]);
  assert.equal(merged.lines.length, 1);
  assert.equal(merged.lines[0].text, '12. Cloud based translation services provide accurate results.');
});
