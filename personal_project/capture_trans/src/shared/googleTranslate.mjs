export function buildTranslateRequest(texts, target, apiKey, source = '') {
  if (!apiKey) throw new Error('Google Cloud Translation API key is required.');
  if (!target) throw new Error('Target language is required.');
  const body = { q: texts, target, format: 'text' };
  if (source) body.source = source;
  return {
    url: `https://translation.googleapis.com/language/translate/v2?key=${encodeURIComponent(apiKey)}`,
    options: {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify(body)
    }
  };
}

export function parseTranslateResponse(payload) {
  const translations = payload?.data?.translations;
  if (!Array.isArray(translations)) throw new Error('Invalid Google Translation response.');
  return translations.map((item) => decodeHtmlEntities(item.translatedText || ''));
}

export async function translateTexts(texts, target, apiKey, source = '') {
  const clean = texts.map((text) => String(text || '').trim());
  if (clean.length === 0) return [];
  const protectedItems = clean.map(protectTranslationTokens);
  const req = buildTranslateRequest(protectedItems.map((item) => item.text), target, apiKey, source);
  const res = await fetch(req.url, req.options);
  const payload = await res.json().catch(() => ({}));
  if (!res.ok) {
    const message = payload?.error?.message || `Google Translation failed: HTTP ${res.status}`;
    throw new Error(message);
  }
  return parseTranslateResponse(payload).map((text, index) => restoreTranslationTokens(text, protectedItems[index].tokens));
}

export function protectTranslationTokens(text) {
  const tokens = [];
  const protectedText = String(text || '').replace(/(https?:\/\/[^\s)\]>]+|\b[\w.-]+\.(?:com|org|net|io|dev|app|kr|co\.kr)(?:\/[^\s)\]>]*)?|\/[^\s)\]>]+|\{[^}]+\})/g, (match) => {
    const placeholder = `CTTOKEN${tokens.length}X`;
    tokens.push({ placeholder, value: match });
    return placeholder;
  });
  return { text: protectedText, tokens };
}

export function restoreTranslationTokens(text, tokens = []) {
  let restored = String(text || '');
  for (const { placeholder, value } of tokens) {
    const loose = new RegExp(placeholder.split('').map(escapeRegExp).join('\\s*'), 'g');
    restored = restored.replace(loose, value);
  }
  return restored;
}

function decodeHtmlEntities(value) {
  return String(value)
    .replace(/&quot;/g, '"')
    .replace(/&#39;/g, "'")
    .replace(/&amp;/g, '&')
    .replace(/&lt;/g, '<')
    .replace(/&gt;/g, '>');
}

function escapeRegExp(value) {
  return String(value).replace(/[.*+?^${}()|[\]\\]/g, '\\$&');
}
