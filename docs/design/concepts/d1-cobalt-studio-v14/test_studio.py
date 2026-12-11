"""Test actual catalogue artwork and retain pinned data; no native acceptance."""
import hashlib,json,shutil,subprocess
from playwright.sync_api import sync_playwright
import build
report={'source':subprocess.check_output(['git','rev-parse','HEAD'],text=True).strip(),'scenarios':[],'coverage':[]}
with sync_playwright() as pw:
    b=pw.chromium.launch(executable_path=shutil.which('google-chrome') or shutil.which('chromium'),args=['--no-sandbox','--disable-gpu'])
    report['browser']=b.version
    for w,h in [(1500,860),(1280,720),(1024,660)]:
      for orig in [False,True]:
        page=b.new_page(viewport={'width':w,'height':h},reduced_motion='reduce');errors=[];page.on('pageerror',lambda e:errors.append(str(e)));page.route('http**/*',lambda r:r.abort())
        page.goto((build.original_path if orig else build.path).as_uri())
        coverage=page.evaluate('()=>({count:vehicles.length,families:new Set(vehicles.map(v=>v.name)).size,unmapped:vehicles.filter(v=>!artMap.has(v.name)).map(v=>v.name),classes:[...new Set(vehicles.map(artClass))],unique:new Set(vehicles.map(studioArt)).size,photos:vehicles.filter(refAvailable).length})')
        assert coverage['count']==131 and coverage['families']==70 and not coverage['unmapped'] and len(coverage['classes'])==coverage['unique']==10,coverage
        assert coverage['photos']==(0 if orig else 60),coverage
        report['coverage'].append(dict(width=w,original_only=orig,**coverage))
        def click(n):page.get_by_role('button',name=n,exact=True).click(timeout=5000)
        def cap(n):
            assert not errors,errors
            assert page.evaluate('document.querySelector("main").scrollWidth<=document.querySelector("main").clientWidth+1')
            page.wait_for_function('Array.from(document.images).filter(i=>i.hasAttribute("src")).every(i=>i.complete&&i.naturalWidth>0)')
            file=build.out/f'art-{n}-{w}-{int(orig)}.png';page.screenshot(path=str(file),animations='disabled');report['scenarios'].append(dict(name=n,width=w,original_only=orig,sha256=hashlib.sha256(file.read_bytes()).hexdigest()))
        cap('overview');click('Vehicles');cap('gallery')
        page.get_by_label('Search vehicles').fill('M001');page.locator('[data-car=M001]').click();cap('motorcycle')
        page.get_by_label('Search vehicles').fill('C002');page.locator('[data-car=C002]').click();cap('pickup')
        if orig:
            assert page.locator('[data-art-class=pickup]').count()>=1
        else:
            click('View original reference');assert page.get_by_role('dialog').is_visible();page.keyboard.press('Escape')
        assert not errors,errors
        page.close()
    b.close()
(build.out/'studio-report.json').write_text(json.dumps(report,indent=2)+'\n')
print('STUDIO_REPORT '+json.dumps(report,separators=(',',':')),flush=True)
