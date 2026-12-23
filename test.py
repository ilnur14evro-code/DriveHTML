from playwright.sync_api import sync_playwright
from pathlib import Path
import shutil
with sync_playwright() as p:
 b=p.chromium.launch(executable_path=shutil.which('chromium'),args=['--no-sandbox']);page=b.new_page(offline=True);errors=[];page.on('pageerror',lambda e: errors.append(str(e)));page.set_content(Path('Racing.html').read_text());page.keyboard.down('w');page.wait_for_timeout(1200);page.keyboard.up('w');v=page.locator('b').first.inner_text();print(v,errors);assert int(v.split()[0])>0;page.keyboard.press('p');page.wait_for_timeout(200);assert page.locator('dialog').is_visible();page.click('#resumeBtn');page.click('#quality');page.wait_for_timeout(300);assert not errors,errors
