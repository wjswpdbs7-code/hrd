export const DEFAULT_USAGE_LIMITS = Object.freeze({
  enableTranslationApi: false,
  maxCharsPerRun: 5000,
  maxCharsPerDay: 30000,
  maxCharsPerMonth: 300000
});

export function countBillableCharacters(texts) {
  return texts.reduce((sum, text) => sum + Array.from(String(text || '')).length, 0);
}

export function normalizeUsageSettings(settings = {}) {
  return {
    enableTranslationApi: Boolean(settings.enableTranslationApi),
    maxCharsPerRun: positiveNumber(settings.maxCharsPerRun, DEFAULT_USAGE_LIMITS.maxCharsPerRun),
    maxCharsPerDay: positiveNumber(settings.maxCharsPerDay, DEFAULT_USAGE_LIMITS.maxCharsPerDay),
    maxCharsPerMonth: positiveNumber(settings.maxCharsPerMonth, DEFAULT_USAGE_LIMITS.maxCharsPerMonth)
  };
}

export function getUsageBucketKey(date = new Date()) {
  const yyyy = date.getFullYear();
  const mm = String(date.getMonth() + 1).padStart(2, '0');
  const dd = String(date.getDate()).padStart(2, '0');
  return { dayKey: `${yyyy}-${mm}-${dd}`, monthKey: `${yyyy}-${mm}` };
}

export function createEmptyUsage(now = new Date()) {
  const { dayKey, monthKey } = getUsageBucketKey(now);
  return { dayKey, monthKey, dayChars: 0, monthChars: 0 };
}

export function resetExpiredUsage(usage = {}, now = new Date()) {
  const current = createEmptyUsage(now);
  return {
    dayKey: current.dayKey,
    monthKey: current.monthKey,
    dayChars: usage.dayKey === current.dayKey ? Number(usage.dayChars || 0) : 0,
    monthChars: usage.monthKey === current.monthKey ? Number(usage.monthChars || 0) : 0
  };
}

export function checkTranslationUsage({ texts, settings, usage, now = new Date() }) {
  const limits = normalizeUsageSettings(settings);
  const safeUsage = resetExpiredUsage(usage, now);
  const requestedChars = countBillableCharacters(texts);

  if (!limits.enableTranslationApi) {
    return { ok: false, requestedChars, usage: safeUsage, reason: 'Cloud Translation API 사용이 꺼져 있습니다. 결제 위험을 줄이려면 Google Cloud 예산/할당량 설정 후 체크박스를 켜세요.' };
  }
  if (requestedChars > limits.maxCharsPerRun) {
    return { ok: false, requestedChars, usage: safeUsage, reason: `1회 번역 글자 수 제한(${limits.maxCharsPerRun})을 초과했습니다: ${requestedChars}` };
  }
  if (safeUsage.dayChars + requestedChars > limits.maxCharsPerDay) {
    return { ok: false, requestedChars, usage: safeUsage, reason: `일일 번역 글자 수 제한(${limits.maxCharsPerDay})을 초과합니다. 오늘 사용: ${safeUsage.dayChars}, 요청: ${requestedChars}` };
  }
  if (safeUsage.monthChars + requestedChars > limits.maxCharsPerMonth) {
    return { ok: false, requestedChars, usage: safeUsage, reason: `월간 번역 글자 수 제한(${limits.maxCharsPerMonth})을 초과합니다. 이번 달 사용: ${safeUsage.monthChars}, 요청: ${requestedChars}` };
  }
  return { ok: true, requestedChars, usage: safeUsage, reason: '' };
}

export function recordTranslationUsage(usage, requestedChars, now = new Date()) {
  const safeUsage = resetExpiredUsage(usage, now);
  return {
    ...safeUsage,
    dayChars: safeUsage.dayChars + requestedChars,
    monthChars: safeUsage.monthChars + requestedChars
  };
}

function positiveNumber(value, fallback) {
  const number = Number(value);
  return Number.isFinite(number) && number > 0 ? Math.floor(number) : fallback;
}
