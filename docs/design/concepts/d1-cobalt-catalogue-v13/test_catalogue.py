"""Actual offline browser proof for the complete catalogue variants."""
import hashlib,json,shutil,subprocess
from playwright.sync_api import sync_playwright
import build
report={'source':subprocess.check_output(['git','rev-parse','HEAD'],text=True).strip(),'scenarios':[]}
with sync_playwright() as p:
    browser=p.chromium.launch(executable_path=shutil.which('google-chrome') or shutil.which('chromium'),args=['--no-sandbox','--disable-gpu'])
    report['browser']=browser.version
    for w,h in [(1500,860),(1280,720),(1024,660)]:
      for original in (False,True):
        page=browser.new_page(viewport={'width':w,'height':h},reduced_motion='reduce')
        errors=[];page.on('pageerror',lambda e:errors.append(str(e)));page.route('http**/*',lambda r:r.abort())
        page.goto((build.original_path if original else build.path).as_uri())
        def click(name):page.get_by_role('button',name=name,exact=True).click()
        def capture(name):
            assert not errors,errors
            assert page.evaluate('document.querySelector("main").scrollWidth<=document.querySelector("main").clientWidth+1'),name
            assert page.evaluate('Array.from(document.images).filter(i=>i.hasAttribute("src")).every(i=>i.complete&&i.naturalWidth>0)'),name
            path=build.out/f'catalogue-{name}-{w}-{int(original)}.png';page.screenshot(path=str(path),animations='disabled')
            report['scenarios'].append(dict(name=name,width=w,height=h,original_only=original,sha256=hashlib.sha256(path.read_bytes()).hexdigest()))
        assert page.evaluate('vehicles.length')==131
        assert page.evaluate('vehicles.filter(v=>!v.rented).length')==130
        assert page.evaluate('Object.keys(originals).length')==(0 if original else 28)
        brand=page.locator('.brand-tagline').evaluate('(e)=>({width:e.clientWidth,scrollWidth:e.scrollWidth,rect:e.getBoundingClientRect().right,sidebar:e.closest(".sidebar").getBoundingClientRect().right,font:parseFloat(getComputedStyle(e).fontSize)})')
        assert brand['scrollWidth']<=brand['width']+1 and brand['rect']<=brand['sidebar']+1 and brand['font']>=9
        capture('overview')
        click('Vehicles')
        seen=[]
        for i in range(11):
            seen+=page.locator('[data-car]').evaluate_all('(items)=>items.map(x=>x.dataset.car)')
            if i<10:click('Next')
        assert len(seen)==len(set(seen))==131
        page.get_by_label('Search vehicles').fill('M001')
        page.locator('[data-car=M001]').click()
        assert page.get_by_text('Motorcycle · 471 cc',exact=True).is_visible()
        capture('motorcycle')
        click('Table view')
        assert page.locator('[data-car=M001]').get_attribute('aria-pressed')=='true'
        click('Clear selection')
        assert page.get_by_text('Select a vehicle to inspect its details.',exact=True).is_visible()
        click('Gallery view')
        page.get_by_label('Search vehicles').fill('C002')
        page.locator('[data-car=C002]').click()
        assert page.get_by_role('button',name='Review booking ›').is_disabled()
        if not original:
            click('View original reference');assert page.get_by_role('dialog').is_visible()
            page.keyboard.press('Tab')
            focus=page.locator('#reference-dialog button').evaluate('(e)=>{e.focus();const c=getComputedStyle(e);return {color:c.outlineColor,width:c.outlineWidth,visible:e.matches(":focus-visible")}}')
            assert focus=={'color':'rgb(144, 185, 255)','width':'3px','visible':True},focus
            capture('reference-focus')
            page.keyboard.press('Escape')
        else:assert page.get_by_role('button',name='No model reference in this variant').is_disabled()
        page.get_by_label('Search vehicles').fill('')
        page.get_by_label('Availability filter').select_option('available')
        assert page.get_by_text('130 of 131 records',exact=False).is_visible()
        page.get_by_label('Availability filter').select_option('all')
        page.get_by_label('Sort vehicles').select_option('name')
        capture('catalogue')
        click('Add vehicle')
        for key in ['Tab','Shift+Tab']:
            for _ in range(14):
                page.keyboard.press(key)
                assert page.evaluate('document.querySelector("#closure-dialog").contains(document.activeElement)')
        page.keyboard.press('Escape')
        assert page.evaluate('document.activeElement.dataset.closure')=='add'
        page.evaluate("vehicles.find(v=>v.id==='C001').name='Synthetic long model '+ 'X'.repeat(64)")
        page.get_by_label('Search vehicles').fill('C001')
        page.locator('[data-car=C001]').click()
        capture('long-content')
        assert not errors,errors
        page.close()
    browser.close()
(build.out/'catalogue-report.json').write_text(json.dumps(report,indent=2)+'\n')
print('CATALOGUE_REPORT '+json.dumps(report,separators=(',',':')),flush=True)
