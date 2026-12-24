from playwright.sync_api import sync_playwright
from pathlib import Path
import shutil
with sync_playwright() as p:
 b=p.chromium.launch(args=['--no-sandbox']);page=b.new_page(offline=True);errors=[];page.on('pageerror',lambda e: (print(e.stack,flush=True),errors.append(str(e))));page.goto(Path('Racing.html').resolve().as_uri());page.wait_for_timeout(800);page.keyboard.down('w');page.wait_for_function("()=>parseInt(document.querySelector('b').innerText,10)>0",timeout=12000);page.keyboard.up('w');v=page.locator('b').first.inner_text();print(v,errors);assert int(v.split()[0])>0;page.keyboard.press('p');page.wait_for_timeout(200);assert page.locator('dialog').is_visible();page.click('#resumeBtn');page.click('#quality');page.wait_for_timeout(300);assert not errors,errors
