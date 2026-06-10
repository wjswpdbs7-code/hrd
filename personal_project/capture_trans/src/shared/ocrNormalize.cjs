function normalizeTesseractWords(data = {}) {
  const directWords = normalizeTextNodes(firstArray(data.words) || []);
  if (directWords.length > 0) return directWords;

  const nestedWords = normalizeTextNodes(collectNestedWords(data.blocks) || collectNestedWords(data.paragraphs) || collectNestedWords(data.lines) || []);
  if (nestedWords.length > 0) return nestedWords;

  const lineBoxes = normalizeTextNodes(collectTextBoxes(data.lines));
  if (lineBoxes.length > 0) return lineBoxes;

  const directParagraphBoxes = collectTextBoxes(data.paragraphs);
  const paragraphBoxes = normalizeTextNodes(directParagraphBoxes.length ? directParagraphBoxes : collectTextBoxesFromNested(data.blocks, 'paragraphs'));
  if (paragraphBoxes.length > 0) return paragraphBoxes;

  return normalizeTextNodes(collectTextBoxes(data.blocks));
}

function normalizeTesseractPayload(result = {}) {
  const data = result.data || result;
  return {
    text: data.text || '',
    words: normalizeTesseractWords(data),
    lines: normalizeTextNodes(collectAllTextBoxes(data, 'lines')),
    paragraphs: normalizeTextNodes(collectAllTextBoxes(data, 'paragraphs')),
    width: data?.blocks?.[0]?.bbox?.x1 || null,
    height: data?.blocks?.[0]?.bbox?.y1 || null
  };
}

function normalizeTextNodes(nodes) {
  return nodes
    .filter((node) => node && String(node.text || '').trim())
    .map((node) => ({
      text: String(node.text || '').replace(/\s+/g, ' ').trim(),
      confidence: Number.isFinite(Number(node.confidence)) ? Number(node.confidence) : 100,
      bbox: normalizeBbox(node.bbox)
    }))
    .filter((node) => node.bbox && node.bbox.x1 > node.bbox.x0 && node.bbox.y1 > node.bbox.y0);
}

function firstArray(value) {
  return Array.isArray(value) ? value : null;
}

function collectNestedWords(nodes) {
  if (!Array.isArray(nodes)) return null;
  const words = [];
  for (const node of nodes) collectNodeWords(node, words);
  return words.length ? words : null;
}

function collectNodeWords(node, output) {
  if (!node || typeof node !== 'object') return;
  if (Array.isArray(node.words) && node.words.length) output.push(...node.words);
  for (const key of ['blocks', 'paragraphs', 'lines']) {
    if (Array.isArray(node[key])) {
      for (const child of node[key]) collectNodeWords(child, output);
    }
  }
}

function collectTextBoxes(nodes) {
  if (!Array.isArray(nodes)) return [];
  return nodes.filter((node) => node && node.bbox && String(node.text || '').trim());
}

function collectTextBoxesFromNested(nodes, childKey) {
  if (!Array.isArray(nodes)) return [];
  const output = [];
  for (const node of nodes) {
    if (Array.isArray(node?.[childKey])) output.push(...collectTextBoxes(node[childKey]));
  }
  return output;
}

function collectAllTextBoxes(data, key) {
  const output = [];
  output.push(...collectTextBoxes(data?.[key]));
  collectAllTextBoxesFromNodeArray(data?.blocks, key, output);
  if (key !== 'paragraphs') collectAllTextBoxesFromNodeArray(data?.paragraphs, key, output);
  return dedupeBoxes(output);
}

function collectAllTextBoxesFromNodeArray(nodes, key, output) {
  if (!Array.isArray(nodes)) return;
  for (const node of nodes) {
    if (!node || typeof node !== 'object') continue;
    if (Array.isArray(node[key])) output.push(...collectTextBoxes(node[key]));
    for (const childKey of ['blocks', 'paragraphs', 'lines']) {
      if (childKey !== key && Array.isArray(node[childKey])) collectAllTextBoxesFromNodeArray(node[childKey], key, output);
    }
  }
}

function dedupeBoxes(nodes) {
  const seen = new Set();
  const unique = [];
  for (const node of nodes) {
    const bbox = normalizeBbox(node.bbox);
    if (!bbox) continue;
    const id = `${node.text}|${bbox.x0}|${bbox.y0}|${bbox.x1}|${bbox.y1}`;
    if (seen.has(id)) continue;
    seen.add(id);
    unique.push(node);
  }
  return unique;
}

function normalizeBbox(bbox) {
  if (!bbox || typeof bbox !== 'object') return null;
  if (Number.isFinite(Number(bbox.x0)) && Number.isFinite(Number(bbox.y0)) && Number.isFinite(Number(bbox.x1)) && Number.isFinite(Number(bbox.y1))) {
    return { x0: Number(bbox.x0), y0: Number(bbox.y0), x1: Number(bbox.x1), y1: Number(bbox.y1) };
  }
  if (Number.isFinite(Number(bbox.x)) && Number.isFinite(Number(bbox.y)) && Number.isFinite(Number(bbox.width)) && Number.isFinite(Number(bbox.height))) {
    return { x0: Number(bbox.x), y0: Number(bbox.y), x1: Number(bbox.x) + Number(bbox.width), y1: Number(bbox.y) + Number(bbox.height) };
  }
  return null;
}

module.exports = { normalizeTesseractPayload, normalizeTesseractWords };
