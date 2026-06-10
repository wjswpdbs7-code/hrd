function mergeOcrPayloads(payloads = []) {
  const valid = payloads.filter(Boolean);
  if (valid.length === 0) return { text: '', words: [], lines: [], paragraphs: [] };
  const base = { ...valid[0] };
  base.lines = mergeTextNodes(valid.flatMap((payload) => payload.lines || []));
  base.paragraphs = mergeTextNodes(valid.flatMap((payload) => payload.paragraphs || []));
  base.words = mergeTextNodes(valid.flatMap((payload) => payload.words || []), { overlapThreshold: 0.72 });
  base.text = buildText(base.lines.length ? base.lines : base.words) || valid.map((payload) => payload.text || '').filter(Boolean).join('\n');
  return base;
}

function mergeTextNodes(nodes, options = {}) {
  const overlapThreshold = options.overlapThreshold ?? 0.45;
  const sorted = nodes
    .filter((node) => isUsefulText(node?.text) && node.bbox)
    .map((node) => ({ ...node, bbox: normalizeBbox(node.bbox) }))
    .filter((node) => node.bbox)
    .sort((a, b) => a.bbox.y0 - b.bbox.y0 || a.bbox.x0 - b.bbox.x0);

  const merged = [];
  for (const node of sorted) {
    const existing = merged.find((candidate) => boxOverlapRatio(candidate.bbox, node.bbox) >= overlapThreshold || sameTextLine(candidate.bbox, node.bbox));
    if (!existing) {
      merged.push(node);
      continue;
    }
    if (scoreText(node.text) > scoreText(existing.text)) {
      existing.text = node.text;
      existing.confidence = node.confidence;
      existing.bbox = unionBbox(existing.bbox, node.bbox);
    }
  }
  return merged.sort((a, b) => a.bbox.y0 - b.bbox.y0 || a.bbox.x0 - b.bbox.x0);
}

function isUsefulText(text) {
  const value = String(text || '').trim();
  if (value.length < 2) return false;
  const alphaNumeric = (value.match(/[\p{L}\p{N}]/gu) || []).length;
  const visible = value.replace(/\s/g, '').length;
  if (visible === 0) return false;
  if (alphaNumeric / visible < 0.35) return false;
  if (/^[_|\-—=]+$/.test(value)) return false;
  return true;
}

function scoreText(text) {
  const value = String(text || '').trim();
  const alphaNumeric = (value.match(/[\p{L}\p{N}]/gu) || []).length;
  const punctuationPenalty = (value.match(/[~`@#$%^*_+=|\\<>]/g) || []).length;
  return alphaNumeric * 2 + value.length * 0.2 - punctuationPenalty * 1.5;
}

function sameTextLine(a, b) {
  const centerA = (a.y0 + a.y1) / 2;
  const centerB = (b.y0 + b.y1) / 2;
  const avgHeight = ((a.y1 - a.y0) + (b.y1 - b.y0)) / 2;
  const verticalClose = Math.abs(centerA - centerB) <= Math.max(5, avgHeight * 0.55);
  const horizontalOverlap = Math.min(a.x1, b.x1) - Math.max(a.x0, b.x0);
  const overlapRatio = horizontalOverlap / Math.max(1, Math.min(a.x1 - a.x0, b.x1 - b.x0));
  return verticalClose && overlapRatio > 0.25;
}

function boxOverlapRatio(a, b) {
  const xOverlap = Math.max(0, Math.min(a.x1, b.x1) - Math.max(a.x0, b.x0));
  const yOverlap = Math.max(0, Math.min(a.y1, b.y1) - Math.max(a.y0, b.y0));
  const overlap = xOverlap * yOverlap;
  const minArea = Math.min((a.x1 - a.x0) * (a.y1 - a.y0), (b.x1 - b.x0) * (b.y1 - b.y0));
  return minArea > 0 ? overlap / minArea : 0;
}

function unionBbox(a, b) {
  return { x0: Math.min(a.x0, b.x0), y0: Math.min(a.y0, b.y0), x1: Math.max(a.x1, b.x1), y1: Math.max(a.y1, b.y1) };
}

function normalizeBbox(bbox) {
  if (!bbox || typeof bbox !== 'object') return null;
  if (Number.isFinite(Number(bbox.x0)) && Number.isFinite(Number(bbox.y0)) && Number.isFinite(Number(bbox.x1)) && Number.isFinite(Number(bbox.y1))) {
    return { x0: Number(bbox.x0), y0: Number(bbox.y0), x1: Number(bbox.x1), y1: Number(bbox.y1) };
  }
  return null;
}

function buildText(nodes) {
  return nodes.map((node) => String(node.text || '').trim()).filter(Boolean).join('\n');
}

module.exports = { mergeOcrPayloads, mergeTextNodes };
