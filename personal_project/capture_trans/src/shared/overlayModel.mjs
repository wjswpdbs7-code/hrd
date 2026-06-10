export function computeOverlayFill(rgb) {
  const [r, g, b] = rgb;
  const luminance = (0.2126 * r + 0.7152 * g + 0.0722 * b) / 255;
  const bg = `rgb(${r}, ${g}, ${b})`;
  if (luminance < 0.5) {
    return { background: bg, text: '#f7f8f8', border: 'rgba(255,255,255,0.14)' };
  }
  return { background: bg, text: '#08090a', border: 'rgba(0,0,0,0.10)' };
}

export function normalizeOcrBoxForImage(box, sizes) {
  const scaleX = sizes.imageWidth / sizes.ocrWidth;
  const scaleY = sizes.imageHeight / sizes.ocrHeight;
  return {
    x: Math.round(box.x * scaleX),
    y: Math.round(box.y * scaleY),
    width: Math.round(box.width * scaleX),
    height: Math.round(box.height * scaleY)
  };
}

export function planOverlayBoxes(boxes, canvasWidth, canvasHeight, options = {}) {
  const padding = options.padding ?? 2;
  const gutter = options.gutter ?? 3;
  const sorted = boxes
    .map((box, index) => ({ ...expandBox(box, canvasWidth, canvasHeight, padding), sourceIndex: index }))
    .sort((a, b) => a.y - b.y || a.x - b.x);

  return sorted.map((box, index) => {
    const next = sorted[index + 1];
    const maxBottom = next && verticallyRelated(box, next) ? Math.max(box.y + 1, next.y - gutter) : canvasHeight;
    const desiredBottom = Math.min(canvasHeight, box.y + Math.max(box.height, box.height + padding));
    const bottom = Math.min(desiredBottom, maxBottom);
    return {
      ...box,
      height: Math.max(1, bottom - box.y),
      availableGap: next ? Math.max(0, next.y - (box.y + box.height)) : Infinity
    };
  }).sort((a, b) => a.sourceIndex - b.sourceIndex);
}

export function expandBox(box, maxWidth, maxHeight, padding) {
  const x = Math.max(0, Math.round(box.x - padding));
  const y = Math.max(0, Math.round(box.y - padding));
  const right = Math.min(maxWidth, Math.round(box.x + box.width + padding));
  const bottom = Math.min(maxHeight, Math.round(box.y + box.height + padding));
  return { x, y, width: Math.max(1, right - x), height: Math.max(1, bottom - y) };
}

function verticallyRelated(a, b) {
  const horizontalOverlap = Math.min(a.x + a.width, b.x + b.width) - Math.max(a.x, b.x);
  const overlapRatio = horizontalOverlap / Math.max(1, Math.min(a.width, b.width));
  return overlapRatio > 0.15 || Math.abs(a.x - b.x) < 48;
}

export function averageRegionColor(ctx, box) {
  const x = Math.max(0, Math.floor(box.x));
  const y = Math.max(0, Math.floor(box.y));
  const width = Math.max(1, Math.min(ctx.canvas.width - x, Math.floor(box.width)));
  const height = Math.max(1, Math.min(ctx.canvas.height - y, Math.floor(box.height)));
  const sample = ctx.getImageData(x, y, width, height).data;
  const colors = [];
  const stride = Math.max(4, Math.floor(sample.length / 1000) * 4);
  for (let i = 0; i < sample.length; i += stride) colors.push([sample[i], sample[i + 1], sample[i + 2]]);
  if (colors.length === 0) return [255, 255, 255];
  colors.sort((a, b) => luminance(a) - luminance(b));
  const mid = colors[Math.floor(colors.length / 2)];
  return [mid[0], mid[1], mid[2]];
}

function luminance([r, g, b]) {
  return 0.2126 * r + 0.7152 * g + 0.0722 * b;
}
