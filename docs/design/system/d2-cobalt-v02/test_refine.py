from pathlib import Path
from playwright.sync_api import sync_playwright
import hashlib,json,os,shutil
HERE=Path(__file__).resolve().parent
if os.environ.get('D2_TEST_HTML'):
    path=Path(os.environ['D2_TEST_HTML']);out=HERE
else:
    import build
    path=build.path;out=build.out
report={'html_sha256':hashlib.sha256(path.read_bytes()).hexdigest(),'cases':[],'captures':[]}
with sync_playwright() as p:
    b=p.chromium.launch(executable_path=shutil.which('google-chrome') or shutil.which('chromium'),args=['--no-sandbox','--disable-gpu']);report['browser']=b.version
    for w,h in [(1500,860),(1280,720),(1024,660)]:
        page=b.new_page(viewport={'width':w,'height':h},reduced_motion='reduce');errs=[];page.on('pageerror',lambda e:errs.append(str(e)));page.route('http**/*',lambda r:r.abort());page.set_content(path.read_text(),wait_until='load')
        def click(n):page.get_by_role('button',name=n,exact=True).click()
        def cap(n):
            assert not errs,errs
            assert page.evaluate('document.querySelector("main").scrollWidth<=document.querySelector("main").clientWidth+1')
            f=out/f'd2-v02-{n}-{w}.png';page.screenshot(path=str(f),animations='disabled');report['captures'].append([f.name,hashlib.sha256(f.read_bytes()).hexdigest()])
        assert page.evaluate('vehicles.length===131&&Object.keys(batch06Credits).length===70')
        click('Vehicles');page.locator('[data-car=C001]').focus();page.keyboard.press('ArrowRight');assert page.locator('[data-car=C002]').get_attribute('aria-pressed')=='true';assert page.get_by_role('button',name='Review booking',exact=False).is_disabled();page.keyboard.press('Home');assert page.locator('[data-car=C001]').get_attribute('aria-pressed')=='true';cap('selected-gallery')
        click('Table view');assert page.locator('[data-car=C001]').get_attribute('aria-pressed')=='true';page.locator('[data-car=C001]').focus();cap('table-focus');click('Gallery view');page.get_by_label('Search vehicles').fill('M001');page.locator('[data-car=M001]').click();click('View original reference');assert page.locator('.reference-note a').count()==2;page.keyboard.press('Escape');assert page.evaluate('document.activeElement.dataset.reference')=='M001';cap('motorcycle')
        click('Booking');page.get_by_label('Duration (days)').fill('0');assert page.locator('#days').get_attribute('aria-invalid')=='true';assert page.locator('#duration-error').is_visible();assert page.get_by_role('button',name='Review quote ›').is_disabled();cap('invalid-duration');page.get_by_label('Duration (days)').fill('3');assert page.locator('#days').get_attribute('aria-invalid')=='false';assert not page.locator('#duration-error').is_visible();click('Review quote ›');assert page.evaluate('document.activeElement.textContent')=='Review the quote';assert page.locator('.step[aria-current=step]').count()==1;cap('quote-focus');click('Edit details');assert page.evaluate('document.activeElement.textContent')=='Booking details';assert page.locator('#days').input_value()=='3';click('Review quote ›');click('Rehearse failed write');assert page.locator('#closure-dialog').is_visible();cap('failed-write');page.keyboard.press('Escape');assert page.evaluate('document.activeElement.dataset.closure')=='failure';click('Preview receipt layout');assert page.get_by_text('Not issued',exact=True).is_visible();page.keyboard.press('Escape');click('Rentals');click('Review return');cap('return-review');page.keyboard.press('Escape');click('Overview');assert page.get_by_text('130',exact=True).is_visible();assert not errs,errs
        report['cases'].append({'width':w,'result':'pass','checks':['gallery keyboard and selection','disabled booking','table focus','reference focus return','duration validation','quote focus and edit preservation','failed write and receipt','return review','fixture invariant']});page.close()
    b.close()
(out/'d2-v02-report.json').write_text(json.dumps(report,indent=2)+'\n');print('D2_V02_REPORT '+json.dumps(report,separators=(',',':')),flush=True)
