export function groupWordsIntoTextBoxes(words, options = {}) {
  const minConfidence = options.minConfidence ?? 40;
  const yTolerance = options.yTolerance ?? 12;
  const maxGap = options.maxGap ?? 18;
  const sorted = words
    .filter((w) => w?.text && (w.confidence ?? 100) >= minConfidence && w.bbox)
    .map((w) => ({ text: String(w.text).trim(), confidence: w.confidence ?? 100, bbox: normalizeBbox(w.bbox) }))
    .filter((w) => w.text && w.bbox)
    .sort((a, b) => a.bbox.y0 - b.bbox.y0 || a.bbox.x0 - b.bbox.x0);

  const lines = [];
  for (const word of sorted) {
    const centerY = (word.bbox.y0 + word.bbox.y1) / 2;
    const height = word.bbox.y1 - word.bbox.y0;
    const tolerance = Math.max(yTolerance, height * 0.45);
    let line = lines.find((candidate) => Math.abs(candidate.centerY - centerY) <= tolerance);
    if (!line) {
      line = { centerY, words: [] };
      lines.push(line);
    }
    line.words.push(word);
    line.centerY = line.words.reduce((sum, item) => sum + (item.bbox.y0 + item.bbox.y1) / 2, 0) / line.words.length;
  }

  const boxes = [];
  for (const line of lines) {
    line.words.sort((a, b) => a.bbox.x0 - b.bbox.x0);
    let current = [];
    for (const word of line.words) {
      const prev = current[current.length - 1];
      const dynamicGap = prev ? Math.max(maxGap, (prev.bbox.y1 - prev.bbox.y0) * 1.2) : maxGap;
      if (!prev || word.bbox.x0 - prev.bbox.x1 <= dynamicGap) {
        current.push(word);
      } else {
        boxes.push(wordsToBox(current));
        current = [word];
      }
    }
    if (current.length) boxes.push(wordsToBox(current));
  }
  return boxes.sort((a, b) => a.y - b.y || a.x - b.x);
}

export function chooseOverlayTextBoxes(ocr, options = {}) {
  const lines = nodesToBoxes(ocr?.lines || []);
  if (lines.length > 0) return mergeContinuationLines(lines, options);

  const paragraphs = nodesToBoxes(ocr?.paragraphs || []);
  if (paragraphs.length > 0) return paragraphs;

  return groupWordsIntoTextBoxes(ocr?.words || [], options);
}

export function mergeContinuationLines(lines, options = {}) {
  const sorted = [...lines].sort((a, b) => a.y - b.y || a.x - b.x);
  const merged = [];
  for (const line of sorted) {
    const previous = merged[merged.length - 1];
    if (previous && shouldMergeLines(previous, line, options)) {
      mergeBoxInto(previous, line);
    } else {
      merged.push({ ...line });
    }
  }
  return merged;
}

function shouldMergeLines(previous, next, options) {
  if (hasSentenceEnding(previous.text)) return false;
  const verticalGap = next.y - (previous.y + previous.height);
  const averageHeight = (previous.height + next.height) / 2;
  const maxVerticalGap = options.maxContinuationGap ?? Math.max(10, averageHeight * 1.1);
  if (verticalGap < -averageHeight * 0.25 || verticalGap > maxVerticalGap) return false;

  const previousLeft = previous.x;
  const nextLeft = next.x;
  const leftDelta = Math.abs(previousLeft - nextLeft);
  const widthOverlap = Math.min(previous.x + previous.width, next.x + next.width) - Math.max(previous.x, next.x);
  const overlapRatio = widthOverlap / Math.max(1, Math.min(previous.width, next.width));
  return leftDelta <= Math.max(28, averageHeight * 3) || overlapRatio > 0.45;
}

function hasSentenceEnding(text) {
  const value = String(text || '').trim();
  if (!value) return false;
  if (/\b(?:Mr|Mrs|Ms|Dr|Prof|Sr|Jr|vs|etc|e\.g|i\.e)\.$/i.test(value)) return false;
  if (/\d+(?:\.\d+)+$/.test(value)) return false;
  return /[.!?。？！…]['")\]}»”’]*$/.test(value) || /(다|요|죠|까|니다|습니다)[.!?。？！]*['")\]}»”’]*$/.test(value);
}

function nodesToBoxes(nodes) {
  return nodes
    .filter((node) => node?.text && node.bbox)
    .map((node) => {
      const bbox = normalizeBbox(node.bbox);
      if (!bbox) return null;
      return {
        text: String(node.text).replace(/\s+/g, ' ').trim(),
        confidence: node.confidence ?? 100,
        x: bbox.x0,
        y: bbox.y0,
        width: bbox.x1 - bbox.x0,
        height: bbox.y1 - bbox.y0
      };
    })
    .filter((box) => box && box.text && box.width > 0 && box.height > 0)
    .sort((a, b) => a.y - b.y || a.x - b.x);
}

function normalizeBbox(bbox) {
  if (!bbox || typeof bbox !== 'object') return null;
  if ('x0' in bbox) return bbox;
  if ('x' in bbox) return { x0: bbox.x, y0: bbox.y, x1: bbox.x + bbox.width, y1: bbox.y + bbox.height };
  return null;
}

function wordsToBox(words) {
  const x0 = Math.min(...words.map((w) => w.bbox.x0));
  const y0 = Math.min(...words.map((w) => w.bbox.y0));
  const x1 = Math.max(...words.map((w) => w.bbox.x1));
  const y1 = Math.max(...words.map((w) => w.bbox.y1));
  return {
    text: words.map((w) => w.text).join(' '),
    confidence: Math.round(words.reduce((sum, w) => sum + w.confidence, 0) / words.length),
    x: x0,
    y: y0,
    width: x1 - x0,
    height: y1 - y0
  };
}

function mergeBoxInto(target, source) {
  const x0 = Math.min(target.x, source.x);
  const y0 = Math.min(target.y, source.y);
  const x1 = Math.max(target.x + target.width, source.x + source.width);
  const y1 = Math.max(target.y + target.height, source.y + source.height);
  target.text = `${target.text} ${source.text}`.replace(/\s+/g, ' ').trim();
  target.confidence = Math.round((target.confidence + source.confidence) / 2);
  target.x = x0;
  target.y = y0;
  target.width = x1 - x0;
  target.height = y1 - y0;
}
