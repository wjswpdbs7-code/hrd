#!/usr/bin/env python3
import argparse
import re
import sys
import time
from pathlib import Path

from playwright.sync_api import sync_playwright, TimeoutError as PlaywrightTimeoutError

BASE = Path('/home/korea_hrd_1_12/hrd/naver_blog_automation')
PROFILE_DIR = Path('/home/korea_hrd_1_12/.hermes/naver-blog-browser')
SCREENSHOT_DIR = BASE / 'screenshots'
ENV_FILE = Path('/mnt/c/Users/korea_hrd_1_12/Desktop/헤르메스env.txt')

SCREENSHOT_DIR.mkdir(parents=True, exist_ok=True)
PROFILE_DIR.mkdir(parents=True, exist_ok=True)


def read_naver_credentials():
    text = ENV_FILE.read_text(encoding='utf-8-sig', errors='ignore')
    # Expected block:
    # 네이버\n\n아이디\n...\n\n비번\n...
    user_match = re.search(r'아이디\s*\r?\n\s*([^\r\n]+)', text)
    pass_match = re.search(r'비번\s*\r?\n\s*([^\r\n]+)', text)
    if not user_match or not pass_match:
        raise RuntimeError('네이버 아이디/비번을 env 파일에서 찾지 못했습니다.')
    return user_match.group(1).strip(), pass_match.group(1).strip()


def safe_shot(page, name):
    path = SCREENSHOT_DIR / f'{name}.png'
    try:
        page.screenshot(path=str(path), full_page=True)
        print(f'[screenshot] {path}')
    except Exception as e:
        print(f'[screenshot failed] {name}: {e}')


def iter_frames(page):
    return [page.main_frame] + [f for f in page.frames if f is not page.main_frame]


def click_first(page, selectors, timeout=2500):
    for frame in iter_frames(page):
        for sel in selectors:
            try:
                loc = frame.locator(sel).first
                loc.wait_for(state='visible', timeout=timeout)
                loc.click(timeout=timeout)
                print(f'[clicked] frame={frame.url[:50]} selector={sel}')
                return True
            except Exception:
                continue
    return False


def fill_first(page, selectors, value, timeout=2500):
    for frame in iter_frames(page):
        for sel in selectors:
            try:
                loc = frame.locator(sel).first
                loc.wait_for(state='visible', timeout=timeout)
                loc.fill(value, timeout=timeout)
                print(f'[filled] frame={frame.url[:50]} selector={sel}')
                return True
            except Exception:
                continue
    return False


def press_text_into_editor(page, text):
    # Naver SmartEditor body usually lives inside the PostWriteForm iframe.
    # It is not always marked contenteditable, so click the visible paragraph/module
    # and send real keyboard input.
    candidates = [
        ".se-section-text .se-text-paragraph",
        ".se-section-text",
        ".se-component.se-text",
        "p.se-text-paragraph",
        "div[contenteditable='true']",
        "[contenteditable='true']",
        "textarea",
    ]
    for frame in iter_frames(page):
        for sel in candidates:
            try:
                loc = frame.locator(sel).first
                loc.wait_for(state='visible', timeout=2500)
                loc.click(timeout=2500)
                page.keyboard.insert_text(text[:12000])
                print(f'[editor text inserted] frame={frame.url[:60]} selector={sel}')
                return True
            except Exception:
                continue
    # Fallback: click the approximate body area from screenshot and type.
    try:
        page.mouse.click(420, 365)
        page.keyboard.insert_text(text[:12000])
        print('[editor text inserted] fallback mouse coordinate')
        return True
    except Exception:
        return False


def upload_image_via_photo_button(page, image_path):
    image_path = Path(image_path)
    if not image_path.exists():
        return False

    # First try file chooser from the visible photo button inside iframe.
    for frame in iter_frames(page):
        for sel in [
            "button.se-image-toolbar-button",
            "button:has-text('사진')",
            "button[aria-label*='사진']",
            ".se-insert-menu-button-image",
        ]:
            try:
                loc = frame.locator(sel).first
                loc.wait_for(state='visible', timeout=2000)
                with page.expect_file_chooser(timeout=5000) as fc_info:
                    loc.click(timeout=2000)
                chooser = fc_info.value
                chooser.set_files(str(image_path))
                print(f'[image uploaded] file chooser selector={sel}')
                page.wait_for_timeout(4000)
                return True
            except Exception:
                continue

    # Fallback: existing/hidden file input.
    for frame in iter_frames(page):
        try:
            inputs = frame.locator("input[type='file']")
            count = inputs.count()
            if count:
                inputs.nth(count - 1).set_input_files(str(image_path))
                print('[image uploaded] input[type=file]')
                page.wait_for_timeout(4000)
                return True
        except Exception:
            pass
    return False


def ensure_login(page, user_id, password):
    page.goto('https://nid.naver.com/nidlogin.login', wait_until='domcontentloaded')
    page.wait_for_timeout(1500)

    if 'nidlogin.login' not in page.url:
        print('[login] already logged in or redirected')
        return True

    safe_shot(page, '01_login_page')

    # Fill using JS plus input events because Naver sometimes detects simple automation typing.
    try:
        page.evaluate(
            """([uid, pw]) => {
                const id = document.querySelector('#id');
                const pwd = document.querySelector('#pw');
                for (const [el, val] of [[id, uid], [pwd, pw]]) {
                    if (!el) continue;
                    el.focus();
                    el.value = val;
                    el.dispatchEvent(new Event('input', {bubbles:true}));
                    el.dispatchEvent(new Event('change', {bubbles:true}));
                }
            }""",
            [user_id, password],
        )
        page.wait_for_timeout(500)
        page.locator('#log\.login, button[type="submit"], input[type="submit"]').first.click(timeout=5000)
    except Exception:
        fill_first(page, ['#id', 'input[name="id"]'], user_id)
        fill_first(page, ['#pw', 'input[name="pw"]'], password)
        click_first(page, ['#log\.login', 'button[type="submit"]', 'input[type="submit"]'])

    page.wait_for_timeout(5000)
    safe_shot(page, '02_after_login_attempt')

    # If login page still visible, likely captcha/2FA/security issue.
    if 'nidlogin.login' in page.url or page.locator('#id').count() > 0:
        print('[login blocked] 로그인 페이지에 머물러 있습니다. 캡차/보안인증/자동화 차단 가능성이 있습니다.')
        return False
    print('[login] success or moved away from login page')
    return True


def open_blog_writer(page):
    urls = [
        'https://blog.naver.com/GoBlogWrite.naver',
        'https://blog.naver.com/PostWriteForm.naver',
    ]
    for url in urls:
        try:
            page.goto(url, wait_until='domcontentloaded', timeout=30000)
            page.wait_for_timeout(5000)
            safe_shot(page, '03_writer_page')
            if 'Write' in page.url or 'blog.naver.com' in page.url:
                print(f'[writer] opened {page.url}')
                return True
        except Exception as e:
            print(f'[writer open failed] {url}: {e}')
    return False


def dismiss_popups(page):
    popup_selectors = [
        "button:has-text('닫기')",
        "button:has-text('확인')",
        "button:has-text('취소')",
        "button.se-popup-button-cancel",
        ".se-popup-button-cancel",
        "[aria-label='닫기']",
    ]
    for _ in range(4):
        clicked = click_first(page, popup_selectors, timeout=1000)
        if not clicked:
            break
        page.wait_for_timeout(500)


def write_post(page, title, body, image_path=None):
    dismiss_popups(page)
    safe_shot(page, '04_before_write')

    title_ok = fill_first(page, [
        "textarea[placeholder*='제목']",
        "textarea.se-title-text",
        "[contenteditable='true'][data-placeholder*='제목']",
        ".se-title-text",
        "input[placeholder*='제목']",
    ], title, timeout=2500)

    if not title_ok:
        # Try title contenteditable with text click/typing
        for frame in [page.main_frame] + page.frames:
            for sel in ["[data-placeholder*='제목']", ".se-title-text", "textarea"]:
                try:
                    loc = frame.locator(sel).first
                    loc.wait_for(state='visible', timeout=1500)
                    loc.click()
                    loc.press_sequentially(title, delay=0)
                    title_ok = True
                    print(f'[title inserted] {sel}')
                    break
                except Exception:
                    continue
            if title_ok:
                break

    body_ok = press_text_into_editor(page, body)

    image_ok = False
    if image_path and Path(image_path).exists():
        image_ok = upload_image_via_photo_button(page, image_path)

    safe_shot(page, '05_after_write')
    print(f'[write status] title={title_ok} body={body_ok} image={image_ok}')
    return title_ok and body_ok


def save_draft(page):
    dismiss_popups(page)
    # Try save/draft buttons. Do NOT force publish automatically.
    selectors = [
        "button:has-text('임시저장')",
        "a:has-text('임시저장')",
        "button:has-text('저장')",
        "a:has-text('저장')",
    ]
    ok = click_first(page, selectors, timeout=2500)
    page.wait_for_timeout(3000)
    safe_shot(page, '06_after_save_draft')
    print(f'[draft save] {ok}')
    return ok


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--title', required=True)
    ap.add_argument('--markdown', required=True)
    ap.add_argument('--image')
    ap.add_argument('--mode', choices=['draft', 'publish'], default='draft')
    ap.add_argument('--headless', action='store_true')
    args = ap.parse_args()

    user_id, password = read_naver_credentials()
    body = Path(args.markdown).read_text(encoding='utf-8')

    with sync_playwright() as p:
        context = p.chromium.launch_persistent_context(
            user_data_dir=str(PROFILE_DIR),
            headless=args.headless,
            viewport={'width': 1365, 'height': 900},
            args=[
                '--disable-blink-features=AutomationControlled',
                '--no-sandbox',
                '--disable-dev-shm-usage',
            ],
        )
        page = context.pages[0] if context.pages else context.new_page()
        page.add_init_script("Object.defineProperty(navigator, 'webdriver', {get: () => undefined})")

        if not ensure_login(page, user_id, password):
            context.close()
            return 2

        if not open_blog_writer(page):
            context.close()
            return 3

        ok = write_post(page, args.title, body, args.image)
        if not ok:
            context.close()
            return 4

        if args.mode == 'draft':
            save_draft(page)
        else:
            print('[publish skipped] 안전 정책상 자동 공개 발행은 현재 스크립트에서 직접 실행하지 않습니다. 임시저장 후 확인하세요.')

        context.close()
        return 0


if __name__ == '__main__':
    sys.exit(main())
