#!/usr/bin/env python3
from pathlib import Path
import importlib.util
from playwright.sync_api import sync_playwright
BASE = Path('/home/korea_hrd_1_12/hrd/naver_blog_automation')
PROFILE_DIR = Path('/home/korea_hrd_1_12/.hermes/naver-blog-browser')
spec = importlib.util.spec_from_file_location('auto', str(BASE/'naver_blog_auto.py'))
auto = importlib.util.module_from_spec(spec)
spec.loader.exec_module(auto)
user_id, password = auto.read_naver_credentials()
with sync_playwright() as p:
    ctx = p.chromium.launch_persistent_context(str(PROFILE_DIR), headless=False, viewport={'width':1365,'height':900}, args=['--disable-blink-features=AutomationControlled','--no-sandbox'])
    page = ctx.pages[0] if ctx.pages else ctx.new_page()
    page.add_init_script("Object.defineProperty(navigator, 'webdriver', {get: () => undefined})")
    if not auto.ensure_login(page, user_id, password):
        print('LOGIN_FAILED'); ctx.close(); raise SystemExit(2)
    page.goto('https://blog.naver.com/GoBlogWrite.naver', wait_until='domcontentloaded')
    page.wait_for_timeout(6000)
    auto.dismiss_popups(page)
    print('PAGE URL', page.url)
    print('FRAMES', len(page.frames))
    js = r'''
    () => Array.from(document.querySelectorAll('textarea,input,[contenteditable=true],.se-component,.se-section,.se-module,.se_editable,.se-placeholder,.se-text-paragraph,.se-title-text,.se-text,button,a')).slice(0,120).map((el,i)=>({
      i,
      tag: el.tagName,
      cls: String(el.className),
      id: el.id,
      role: el.getAttribute('role'),
      aria: el.getAttribute('aria-label'),
      title: el.getAttribute('title'),
      placeholder: el.getAttribute('placeholder') || el.getAttribute('data-placeholder'),
      contenteditable: el.getAttribute('contenteditable'),
      text: (el.innerText || el.value || el.getAttribute('aria-label') || el.getAttribute('title') || '').slice(0,100),
      rect: (()=>{const r=el.getBoundingClientRect(); return {x:Math.round(r.x), y:Math.round(r.y), w:Math.round(r.width), h:Math.round(r.height)}})()
    }))
    '''
    for idx, frame in enumerate(page.frames):
        print('\n=== FRAME', idx, frame.url, '===')
        try:
            items = frame.evaluate(js)
            for item in items:
                print(item)
        except Exception as e:
            print('EVAL_FAILED', e)
    page.screenshot(path=str(BASE/'screenshots/dom_dump_frames.png'), full_page=True)
    ctx.close()
