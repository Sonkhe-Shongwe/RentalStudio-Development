"""Check each new model and all catalogue pages at three widths."""
import hashlib,json,shutil,subprocess
from playwright.sync_api import sync_playwright
import build
report={'source':subprocess.check_output(['git','rev-parse','HEAD'],text=True).strip(),'scenarios':[],'checks':[],'prototype_sha256':hashlib.sha256(build.path.read_bytes()).hexdigest()}
with sync_playwright() as p:
    b=p.chromium.launch(executable_path=shutil.which('google-chrome') or shutil.which('chromium'),args=['--no-sandbox','--disable-gpu'])
    report['browser']=b.version
    for w,h in [(1500,860),(1280,720),(1024,660)]:
        page=b.new_page(viewport={'width':w,'height':h},reduced_motion='reduce');errors=[];page.on('pageerror',lambda e:errors.append(str(e)));page.route('http**/*',lambda r:r.abort());page.goto(build.path.as_uri())
        def click(name):page.get_by_role('button',name=name,exact=True).click(timeout=5000)
        def ready():
            page.wait_for_function('Array.from(document.images).filter(i=>i.hasAttribute("src")).every(i=>i.complete&&i.naturalWidth>0)')
            assert not errors,errors
            assert page.evaluate('document.querySelector("main").scrollWidth<=document.querySelector("main").clientWidth+1')
        def cap(name):
            ready();file=build.out/f'photo-v18-{name}-{w}.png';page.screenshot(path=str(file),animations='disabled');report['scenarios'].append(dict(name=name,width=w,sha256=hashlib.sha256(file.read_bytes()).hexdigest()))
        assert page.evaluate('vehicles.filter(refAvailable).length')==131
        assert page.evaluate('Object.keys(originals).length')==70
        assert page.evaluate('vehicles.filter(v=>!v.asset).map(v=>v.id)')==[]
        assert page.evaluate('Object.keys(batch06Credits).length')==70
        assert page.evaluate('vehicles.every(v=>Boolean(batch06Credits[v.asset]))')
        click('Vehicles');cap('gallery')
        seen=[]
        for i in range(11):
            ready();seen+=page.locator('[data-car]').evaluate_all('(items)=>items.map(x=>x.dataset.car)')
            if i<10:click('Next')
        assert len(seen)==len(set(seen))==131
        targets=page.evaluate('Object.keys(batch06Credits).filter(a=>a.startsWith("catalogue_acquisition/batch09/")).map(a=>vehicles.find(v=>v.asset===a))')
        assert len(targets)==1
        targets += page.evaluate('vehicles.filter(v=>["C001","C010","C012"].includes(v.id))')
        for v in targets:
            page.get_by_label('Search vehicles').fill(v['id'])
            car=page.locator('[data-car='+v['id']+']');car.click();ready()
            assert car.locator('img').get_attribute('alt')==v['name']+' model reference'
            assert page.locator('#inspector img').get_attribute('alt')==v['name']+' model reference'
            cap(v['id']+'-gallery-inspector')
            click('View original reference');ready()
            assert page.get_by_role('dialog').is_visible()
            assert page.locator('.reference-note a').count()==2
            cap(v['id']+'-reference')
            page.keyboard.press('Escape');assert not page.get_by_role('dialog').is_visible()
            report['checks'].append({'width':w,'id':v['id'],'model':v['name']})
        page.close()
    b.close()
(build.out/'photo-v18-report.json').write_text(json.dumps(report,indent=2)+'\n')
print('PHOTO_V18_REPORT '+json.dumps(report,separators=(',',':')),flush=True)
