"""Focused D2 regression on the selected v1.8-derived design."""
from playwright.sync_api import sync_playwright
from pathlib import Path
import hashlib,json,shutil,os
HERE=Path(__file__).resolve().parent
if os.environ.get('D2_TEST_HTML'):
 path=Path(os.environ['D2_TEST_HTML'])
 out=Path(os.environ.get('VISUAL_OUT',str(HERE/'output')))
else:
 import build
 path=build.path
 out=build.out
out.mkdir(parents=True,exist_ok=True)
report={'checks':[],'captures':[],'html_sha256':hashlib.sha256(path.read_bytes()).hexdigest()}
with sync_playwright() as p:
 b=p.chromium.launch(executable_path=shutil.which('google-chrome') or shutil.which('chromium'),args=['--no-sandbox','--disable-gpu']);report['browser']=b.version
 for w,h in [(1500,860),(1280,720),(1024,660)]:
  for motion in ['reduce','no-preference']:
   page=b.new_page(viewport={'width':w,'height':h},reduced_motion=motion);errors=[];page.on('pageerror',lambda e:errors.append(str(e)));page.route('http**/*',lambda r:r.abort());page.set_content(path.read_text(encoding='utf-8'),wait_until='load')
   def click(n):page.get_by_role('button',name=n,exact=True).click(timeout=5000)
   def check():
    page.wait_for_function('Array.from(document.images).filter(i=>i.hasAttribute("src")).every(i=>i.complete&&i.naturalWidth>0)');assert not errors,errors
    assert page.evaluate('document.querySelector("main").scrollWidth<=document.querySelector("main").clientWidth+1')
   def cap(n):
    check()
    if motion=='reduce':
     f=out/f'd2-{n}-{w}.png';page.screenshot(path=str(f),animations='disabled');report['captures'].append([f.name,hashlib.sha256(f.read_bytes()).hexdigest()])
   assert page.evaluate('vehicles.length===131 && Object.keys(batch06Credits).length===70 && vehicles.every(v=>refAvailable(v))')
   assert page.evaluate('getComputedStyle(document.documentElement).getPropertyValue("--motion-panel").trim()')=='240ms'
   duration=page.locator('.sidebar').evaluate('(e)=>getComputedStyle(e).transitionDuration');assert duration==('0s' if motion=='reduce' else '0.24s'),duration
   cap('overview');click('Collapse sidebar');page.wait_for_timeout(280);assert page.locator('#collapse').get_attribute('aria-expanded')=='false';check();click('Expand sidebar');page.wait_for_timeout(280);assert page.locator('#collapse').get_attribute('aria-expanded')=='true'
   click('Vehicles');cap('gallery');click('Table view');cap('table');click('Gallery view');page.get_by_label('Search vehicles').fill('M001');page.locator('[data-car=M001]').click();cap('motorcycle');click('View original reference');check();assert page.locator('.reference-note a').count()==2;page.keyboard.press('Escape');assert not page.get_by_role('dialog').is_visible()
   click('Rentals');cap('rentals');click('Booking');cap('booking');click('SQLite Lab');cap('lab')
   report['checks'].append({'width':w,'motion':motion,'result':'pass','sidebar_duration':duration});page.close()
 b.close()
(out/'d2-report.json').write_text(json.dumps(report,indent=2)+'\n')
print('D2_REPORT '+json.dumps(report,separators=(',',':')),flush=True)
