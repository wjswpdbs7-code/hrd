import test from 'node:test';
import assert from 'node:assert/strict';
import { computeOverlayFill, normalizeOcrBoxForImage, planOverlayBoxes } from '../src/shared/overlayModel.mjs';

test('computeOverlayFill chooses light text on dark backgrounds and dark text on light backgrounds', () => {
  assert.equal(computeOverlayFill([12, 12, 20]).text, '#f7f8f8');
  assert.equal(computeOverlayFill([245, 245, 245]).text, '#08090a');
});

test('normalizeOcrBoxForImage scales OCR box into captured image coordinates', () => {
  const box = normalizeOcrBoxForImage({ x: 20, y: 10, width: 100, height: 40 }, { ocrWidth: 400, ocrHeight: 200, imageWidth: 800, imageHeight: 600 });
  assert.deepEqual(box, { x: 40, y: 30, width: 200, height: 120 });
});

test('planOverlayBoxes limits vertical expansion before the next related box', () => {
  const boxes = planOverlayBoxes([
    { x: 5, y: 10, width: 700, height: 28 },
    { x: 5, y: 42, width: 300, height: 12 }
  ], 800, 200, { padding: 4, gutter: 3 });
  assert.ok(boxes[0].y + boxes[0].height <= boxes[1].y - 3);
});
