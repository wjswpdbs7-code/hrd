export function wrapText(text, maxWidth, measure, fontSize) {
  const words = String(text || '').split(/\s+/).filter(Boolean);
  if (words.length === 0) return [''];
  const lines = [];
  let current = '';
  for (const rawWord of words) {
    const pieces = breakLongWord(rawWord, maxWidth, measure, fontSize);
    for (const word of pieces) {
      const trial = current ? `${current} ${word}` : word;
      if (measure(trial, fontSize) <= maxWidth || !current) {
        current = trial;
        continue;
      }
      lines.push(current);
      current = word;
    }
  }
  if (current) lines.push(current);
  return lines;
}

function breakLongWord(word, maxWidth, measure, fontSize) {
  if (measure(word, fontSize) <= maxWidth) return [word];
  const pieces = [];
  let current = '';
  for (const char of word) {
    const trial = current + char;
    if (current && measure(trial, fontSize) > maxWidth) {
      pieces.push(current);
      current = char;
    } else {
      current = trial;
    }
  }
  if (current) pieces.push(current);
  return pieces;
}

export function fitTextToBox(text, box, measure, options = {}) {
  const maxSize = options.maxSize ?? 18;
  const minSize = options.minSize ?? 8;
  const lineHeight = options.lineHeight ?? 1.15;
  const horizontalPadding = options.horizontalPadding ?? 3;
  const verticalPadding = options.verticalPadding ?? 1;
  const maxLines = options.maxLines ?? Infinity;
  const usableWidth = Math.max(8, box.width - horizontalPadding * 2);
  const usableHeight = Math.max(6, box.height - verticalPadding * 2);

  for (let size = maxSize; size >= minSize; size -= 1) {
    const lines = wrapText(text, usableWidth, measure, size);
    if (lines.length <= maxLines && lines.length * size * lineHeight <= usableHeight) {
      return { fontSize: size, lines, lineHeight, horizontalPadding, verticalPadding, truncated: false };
    }
  }

  const rawLines = wrapText(text, usableWidth, measure, minSize).slice(0, maxLines);
  const lines = rawLines.length ? rawLines : [''];
  if (Number.isFinite(maxLines) && rawLines.length >= maxLines) {
    lines[lines.length - 1] = ellipsize(lines[lines.length - 1], usableWidth, measure, minSize);
  }
  return { fontSize: minSize, lines, lineHeight, horizontalPadding, verticalPadding, truncated: true };
}

function ellipsize(text, maxWidth, measure, fontSize) {
  let value = String(text || '');
  if (measure(value, fontSize) <= maxWidth) return value;
  while (value.length > 1 && measure(`${value}…`, fontSize) > maxWidth) value = value.slice(0, -1);
  return `${value}…`;
}
