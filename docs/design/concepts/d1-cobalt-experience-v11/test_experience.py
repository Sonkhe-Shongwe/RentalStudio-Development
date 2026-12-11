"""Exercise the prototype in real browser sessions. No native or database claims."""
import os,shutil,hashlib,json,subprocess
from pathlib import Path
from playwright.sync_api import sync_playwright
import build
out=build.out
report={'source':subprocess.check_output(['git','rev-parse','HEAD'],text=True).strip(),'scenarios':[],'prototype_sha256':hashlib.sha256(build.path.read_bytes()).hexdigest()}
with sync_playwright() as p:
    browser=p.chromium.launch(executable_path=shutil.which('google-chrome') or shutil.which('chromium'),args=['--no-sandbox','--disable-gpu'])
    report['browser']=browser.version
    for w,h in [(1500,860),(1280,720),(1024,660)]:
        page=browser.new_page(viewport={'width':w,'height':h},reduced_motion='reduce' if w==1024 else 'no-preference')
        errors=[]
        page.on('pageerror',lambda e:errors.append(str(e)))
        page.route('http**/*',lambda route:route.abort())
        page.goto(build.path.as_uri())
        def capture(name):
            page.wait_for_timeout(250)
            assert page.evaluate('document.documentElement.scrollWidth <= innerWidth'),name
            assert page.evaluate('Array.from(document.images).filter(i=>i.hasAttribute(\"src\")).every(i=>i.complete&&i.naturalWidth>0)'),name
            assert page.evaluate('document.querySelector("main").scrollWidth <= document.querySelector("main").clientWidth+1'),name
            assert page.evaluate('Array.from(document.querySelectorAll("button,input,select")).filter(e=>e.getBoundingClientRect().width>0).every(e=>{const r=e.getBoundingClientRect();return r.left>=-1&&r.right<=innerWidth+1})'),name
            path=out/f'{name}-{w}.png'
            page.screenshot(path=str(path),animations='disabled')
            report['scenarios'].append(dict(name=name,width=w,height=h,sha256=hashlib.sha256(path.read_bytes()).hexdigest()))
        assert page.get_by_role('heading',name='Fleet overview').is_visible()
        assert page.locator('.brand-word').inner_text()=='RENTinMOTION'
        assert page.locator('.ambient').get_attribute('aria-hidden')=='true'
        assert page.evaluate("getComputedStyle(document.querySelector('.ambient')).pointerEvents")=='none'
        assert page.evaluate("document.querySelector('.brand-zone').scrollWidth <= document.querySelector('.brand-zone').clientWidth+1")
        capture('overview')
        page.get_by_role('button',name='View original reference').click()
        assert page.get_by_role('dialog').is_visible()
        assert page.locator('#reference-image').get_attribute('src')==page.evaluate('originals.C002')
        page.keyboard.press('Escape')
        assert not page.get_by_role('dialog').is_visible()
        assert page.evaluate('document.activeElement.dataset.reference')=='C002'
        page.get_by_role('button',name='Collapse sidebar').click()
        assert page.get_by_role('button',name='Expand sidebar').get_attribute('aria-expanded')=='false'
        page.wait_for_timeout(260)
        assert not page.locator('.brand-text').is_visible()
        capture('collapsed')
        page.get_by_role('button',name='Expand sidebar').click()
        page.get_by_role('button',name='Vehicles',exact=True).click()
        assert page.evaluate('document.activeElement.tagName')=='H1'
        capture('gallery')
        page.get_by_role('button',name='View original reference').click()
        assert page.get_by_role('dialog').is_visible()
        assert page.locator('#reference-image').get_attribute('src')==page.evaluate('originals.C001')
        capture('original-reference')
        page.get_by_role('button',name='Close reference').click()
        assert page.evaluate('document.activeElement.dataset.reference')=='C001'
        page.locator('[data-car=C001]').focus()
        page.keyboard.press('ArrowRight')
        assert page.locator('[data-car=C002]').get_attribute('aria-pressed')=='true'
        assert page.evaluate('document.activeElement.dataset.car')=='C002'
        page.keyboard.press('Home')
        assert page.locator('[data-car=C001]').get_attribute('aria-pressed')=='true'
        page.locator('[data-car=C002]').click()
        assert page.get_by_role('button',name='Review booking').is_disabled()
        page.get_by_label('Availability filter').select_option('available')
        assert page.locator('[data-car]').count()==5
        page.get_by_label('Sort vehicles').select_option('rate')
        assert page.locator('[data-car]').first.get_attribute('data-car')=='C005'
        page.get_by_label('Sort vehicles').select_option('id')
        page.get_by_label('Search vehicles').fill('not found')
        assert page.get_by_text('No matching vehicles.').is_visible()
        page.get_by_label('Search vehicles').fill('C001')
        assert page.locator('[data-car]').count()==1
        page.get_by_role('button',name='Table view').click()
        assert page.locator('[data-car=C001]').is_visible()
        page.get_by_role('button',name='Gallery view').click()
        page.get_by_role('button',name='Review booking').click()
        capture('booking')
        page.get_by_label('Duration (days)').fill('0')
        assert page.get_by_role('button',name='Review quote').is_disabled()
        page.get_by_label('Duration (days)').fill('3')
        assert '1,350.00' in page.locator('#quote').inner_text()
        page.get_by_role('button',name='Review quote').click()
        capture('review')
        page.get_by_role('button',name='View original reference').click()
        page.keyboard.press('Escape')
        assert page.get_by_role('heading',name='Review the quote').is_visible()
        assert not page.get_by_role('dialog').is_visible()
        page.get_by_role('button',name='Edit details').click()
        assert page.get_by_label('Duration (days)').input_value()=='3'
        page.get_by_role('button',name='Review quote').click()
        page.get_by_role('button',name='Simulate confirmation').click()
        assert page.get_by_text('No rental ID issued, no database write',exact=False).is_visible()
        capture('demo-outcome')
        page.get_by_role('button',name='Return to overview').click()
        assert page.get_by_text('130',exact=True).is_visible()
        page.get_by_role('button',name='+ New rental').click()
        page.keyboard.press('Escape')
        assert page.get_by_role('heading',name='Fleet overview').is_visible()
        if w==1024:
            assert page.evaluate('getComputedStyle(document.querySelector(".view")).animationName')=='none'
        # Exercise actual resize without recreating the page; restore original width.
        page.set_viewport_size({'width':1024 if w!=1024 else 1500,'height':660 if w!=1024 else 860})
        page.wait_for_timeout(260)
        assert page.evaluate('document.querySelector("main").scrollWidth <= document.querySelector("main").clientWidth+1')
        page.set_viewport_size({'width':w,'height':h})
        assert not errors,errors
        page.close()
    browser.close()
(out/'report.json').write_text(json.dumps(report,indent=2)+'\n')
print('EXPERIENCE_REPORT '+json.dumps(report,separators=(',',':')),flush=True)
