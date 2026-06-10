import test from 'node:test';
import assert from 'node:assert/strict';
import { buildTranslateRequest, parseTranslateResponse, protectTranslationTokens, restoreTranslationTokens } from '../src/shared/googleTranslate.mjs';

test('buildTranslateRequest targets Google Cloud Translation basic API', () => {
  const req = buildTranslateRequest(['hello', 'world'], 'ko', 'KEY', 'en');
  assert.equal(req.url, 'https://translation.googleapis.com/language/translate/v2?key=KEY');
  assert.equal(req.options.method, 'POST');
  assert.deepEqual(JSON.parse(req.options.body), { q: ['hello', 'world'], target: 'ko', format: 'text', source: 'en' });
});

test('parseTranslateResponse extracts translatedText values in order', () => {
  const out = parseTranslateResponse({ data: { translations: [{ translatedText: '안녕' }, { translatedText: '세계' }] } });
  assert.deepEqual(out, ['안녕', '세계']);
});

test('protectTranslationTokens preserves URLs and API paths for higher quality translation', () => {
  const protectedItem = protectTranslationTokens('Call https://translate.googleapis.com/$discovery/rest?version=v3 and POST /v3/{parent=projects/*}:translateText');
  assert.match(protectedItem.text, /CTTOKEN0X/);
  assert.match(protectedItem.text, /CTTOKEN1X/);
  const restored = restoreTranslationTokens(`호출 ${protectedItem.tokens[0].placeholder} 그리고 ${protectedItem.tokens[1].placeholder}`, protectedItem.tokens);
  assert.equal(restored, '호출 https://translate.googleapis.com/$discovery/rest?version=v3 그리고 /v3/{parent=projects/*}:translateText');
});
