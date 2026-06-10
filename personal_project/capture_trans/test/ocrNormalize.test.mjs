import test from 'node:test';
import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
const require = createRequire(import.meta.url);
const { normalizeTesseractPayload, normalizeTesseractWords } = require('../src/shared/ocrNormalize.cjs');

test('normalizeTesseractWords returns empty array when words is undefined', () => {
  assert.deepEqual(normalizeTesseractWords({ text: 'no boxes' }), []);
});

test('normalizeTesseractWords falls back to nested line words', () => {
  const words = normalizeTesseractWords({
    lines: [{ words: [{ text: 'Hello', confidence: 92, bbox: { x0: 1, y0: 2, x1: 30, y1: 12 } }] }]
  });
  assert.deepEqual(words, [{ text: 'Hello', confidence: 92, bbox: { x0: 1, y0: 2, x1: 30, y1: 12 } }]);
});

test('normalizeTesseractWords falls back to line text boxes when words are missing', () => {
  const words = normalizeTesseractWords({
    lines: [{ text: 'Cloud Translation API', confidence: 88, bbox: { x0: 10, y0: 40, x1: 210, y1: 65 } }]
  });
  assert.deepEqual(words, [{ text: 'Cloud Translation API', confidence: 88, bbox: { x0: 10, y0: 40, x1: 210, y1: 65 } }]);
});

test('normalizeTesseractWords falls back to paragraph boxes from blocks', () => {
  const words = normalizeTesseractWords({
    blocks: [{ paragraphs: [{ text: 'Service endpoint', bbox: { x0: 20, y0: 100, x1: 160, y1: 124 } }] }]
  });
  assert.deepEqual(words, [{ text: 'Service endpoint', confidence: 100, bbox: { x0: 20, y0: 100, x1: 160, y1: 124 } }]);
});

test('normalizeTesseractPayload never calls map on undefined words', () => {
  const payload = normalizeTesseractPayload({ data: { text: 'Plain OCR text' } });
  assert.equal(payload.text, 'Plain OCR text');
  assert.deepEqual(payload.words, []);
});
