import test from 'node:test';
import assert from 'node:assert/strict';
import { groupWordsIntoTextBoxes, chooseOverlayTextBoxes, mergeContinuationLines } from '../src/shared/ocrMapping.mjs';

test('groupWordsIntoTextBoxes groups nearby OCR words on the same line', () => {
  const boxes = groupWordsIntoTextBoxes([
    { text: 'Hello', confidence: 93, bbox: { x0: 10, y0: 20, x1: 50, y1: 40 } },
    { text: 'world', confidence: 90, bbox: { x0: 58, y0: 21, x1: 105, y1: 40 } },
    { text: 'Next', confidence: 91, bbox: { x0: 11, y0: 65, x1: 45, y1: 84 } }
  ]);
  assert.equal(boxes.length, 2);
  assert.equal(boxes[0].text, 'Hello world');
  assert.deepEqual({ x: boxes[0].x, y: boxes[0].y, width: boxes[0].width, height: boxes[0].height }, { x: 10, y: 20, width: 95, height: 20 });
});

test('mergeContinuationLines joins line boxes until a real sentence ending appears', () => {
  const boxes = mergeContinuationLines([
    { text: 'Artificial intelligence is transforming', confidence: 90, x: 5, y: 10, width: 330, height: 20 },
    { text: 'modern software development.', confidence: 90, x: 5, y: 34, width: 260, height: 20 },
    { text: 'Next sentence starts here.', confidence: 90, x: 5, y: 70, width: 250, height: 20 }
  ]);
  assert.equal(boxes.length, 2);
  assert.equal(boxes[0].text, 'Artificial intelligence is transforming modern software development.');
  assert.equal(boxes[1].text, 'Next sentence starts here.');
});

test('mergeContinuationLines does not split version decimals as sentence endings', () => {
  const boxes = mergeContinuationLines([
    { text: 'Version 1.2.3', confidence: 90, x: 5, y: 10, width: 120, height: 18 },
    { text: 'released today.', confidence: 90, x: 5, y: 30, width: 130, height: 18 }
  ]);
  assert.equal(boxes.length, 1);
  assert.equal(boxes[0].text, 'Version 1.2.3 released today.');
});

test('chooseOverlayTextBoxes prefers OCR line boxes over word-gap grouping for better translation units', () => {
  const boxes = chooseOverlayTextBoxes({
    lines: [
      { text: 'Continuous learning keeps your mind active, sharp, and young.', confidence: 94, bbox: { x0: 6, y0: 70, x1: 680, y1: 96 } }
    ],
    words: [
      { text: 'Continuous', confidence: 94, bbox: { x0: 6, y0: 70, x1: 120, y1: 96 } },
      { text: 'learning', confidence: 94, bbox: { x0: 130, y0: 70, x1: 220, y1: 96 } }
    ]
  });
  assert.equal(boxes.length, 1);
  assert.equal(boxes[0].text, 'Continuous learning keeps your mind active, sharp, and young.');
});
