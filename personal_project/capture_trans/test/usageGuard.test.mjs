import test from 'node:test';
import assert from 'node:assert/strict';
import { checkTranslationUsage, countBillableCharacters, recordTranslationUsage } from '../src/shared/usageGuard.mjs';

test('countBillableCharacters counts unicode code points', () => {
  assert.equal(countBillableCharacters(['abc', '가나다', '🙂']), 7);
});

test('checkTranslationUsage blocks API calls by default', () => {
  const result = checkTranslationUsage({ texts: ['hello'], settings: {}, usage: {} });
  assert.equal(result.ok, false);
  assert.match(result.reason, /꺼져/);
});

test('checkTranslationUsage blocks a request over the per-run limit', () => {
  const result = checkTranslationUsage({ texts: ['123456'], settings: { enableTranslationApi: true, maxCharsPerRun: 5 }, usage: {} });
  assert.equal(result.ok, false);
  assert.match(result.reason, /1회/);
});

test('checkTranslationUsage blocks daily and monthly overages', () => {
  const usage = { dayKey: '2026-06-10', monthKey: '2026-06', dayChars: 9, monthChars: 90 };
  const now = new Date('2026-06-10T12:00:00Z');
  assert.equal(checkTranslationUsage({ texts: ['12'], settings: { enableTranslationApi: true, maxCharsPerDay: 10 }, usage, now }).ok, false);
  assert.equal(checkTranslationUsage({ texts: ['12345678901'], settings: { enableTranslationApi: true, maxCharsPerDay: 999, maxCharsPerMonth: 100 }, usage, now }).ok, false);
});

test('recordTranslationUsage resets expired day bucket and accumulates month', () => {
  const usage = { dayKey: '2026-06-09', monthKey: '2026-06', dayChars: 500, monthChars: 700 };
  const out = recordTranslationUsage(usage, 25, new Date('2026-06-10T00:00:00Z'));
  assert.equal(out.dayChars, 25);
  assert.equal(out.monthChars, 725);
});
