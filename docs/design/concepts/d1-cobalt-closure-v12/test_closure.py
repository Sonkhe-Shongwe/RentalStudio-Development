"""Real browser checks for D1 state rehearsal, not native acceptance."""
import hashlib,json,shutil,subprocess
from playwright.sync_api import sync_playwright
import build
report={'source':subprocess.check_output(['git','rev-parse','HEAD'],text=True).strip(),'prototype_sha256':hashlib.sha256(build.path.read_bytes()).hexdigest(),'scenarios':[]}
with sync_playwright() as p:
    browser=p.chromium.launch(executable_path=shutil.which('google-chrome') or shutil.which('chromium'),args=['--no-sandbox','--disable-gpu'])
    report['browser']=browser.version
    for w,h in [(1500,860),(1280,720),(1024,660)]:
        page=browser.new_page(viewport={'width':w,'height':h},reduced_motion='reduce')
        errors=[]
        page.on('pageerror',lambda e:errors.append(str(e)))
        page.route('http**/*',lambda r:r.abort())
        page.goto(build.path.as_uri())
        def click(name): page.get_by_role('button',name=name,exact=True).click()
        def capture(name):
            assert not errors,errors
            assert page.evaluate('document.querySelector("main").scrollWidth<=document.querySelector("main").clientWidth+1'),name
            assert page.evaluate('Array.from(document.querySelectorAll("button,input,select")).filter(e=>e.getBoundingClientRect().width>0).every(e=>{const r=e.getBoundingClientRect();return r.left>=-1&&r.right<=innerWidth+1})'),name
            path=build.out/f'closure-{name}-{w}.png'
            page.screenshot(path=str(path),animations='disabled')
            report['scenarios'].append({'name':name,'width':w,'height':h,'sha256':hashlib.sha256(path.read_bytes()).hexdigest()})
        def close():
            page.keyboard.press('Escape')
            assert not page.locator('#closure-dialog').is_visible()
        click('Vehicles')
        click('Use original illustrations')
        assert page.get_by_text('ORIGINAL CATEGORY ILLUSTRATION / NOT A MODEL OR UNIT PHOTO').count()>=6
        capture('illustrations')
        click('Add vehicle')
        page.get_by_label('Daily rate (R)').fill('0')
        click('Rehearse action')
        assert page.locator('#closure-result').inner_text()==''
        page.get_by_label('Daily rate (R)').fill('1000001')
        click('Rehearse action')
        assert page.locator('#closure-result').inner_text()==''
        page.get_by_label('Daily rate (R)').fill('450')
        page.get_by_label('Vehicle category').select_option('Motorcycle')
        page.get_by_label('Engine capacity cc (50–3000)').fill('49')
        click('Rehearse action')
        assert page.locator('#closure-result').inner_text()==''
        page.get_by_label('Rehearsal mode').select_option('fixed')
        assert page.get_by_role('button',name='Rehearse action').is_disabled()
        capture('fixed-add-disabled')
        page.get_by_label('Rehearsal mode').select_option('catalogue')
        click('Rehearse action')
        assert page.get_by_text('Rehearsal complete. No record changed.').is_visible()
        close()
        assert page.evaluate('document.activeElement.dataset.closure')=='add'
        page.locator('[data-car=C001]').click()
        click('Removal eligibility')
        assert page.get_by_text('Vehicle has rental history or an active rental.').is_visible()
        assert page.get_by_role('button',name='Rehearse action').is_disabled()
        capture('history-removal-blocked')
        close()
        page.locator('[data-car=C003]').click()
        click('Removal eligibility')
        page.locator('#closure-phrase').fill('REMOVE C003')
        assert page.get_by_role('button',name='Rehearse action').is_enabled()
        click('Rehearse action')
        close()
        click('Photo treatment')
        capture('photo-treatment')
        close()
        click('Rentals')
        capture('register')
        click('Review return')
        capture('return-review')
        close()
        page.get_by_label('Contract status').select_option('returned')
        assert page.get_by_role('button',name='Review return').is_disabled()
        click('Review archive')
        capture('archive-review')
        close()
        click('Deletion eligibility')
        assert page.get_by_role('button',name='Rehearse action').is_disabled()
        page.get_by_label('Rehearse hypothetical archived R002').check()
        page.locator('#closure-phrase').fill('DELETE R002')
        assert page.get_by_role('button',name='Rehearse action').is_enabled()
        capture('hypothetical-archive-delete')
        click('Rehearse action')
        assert page.get_by_text('Rehearsal complete. No record changed.').is_visible()
        close()
        page.get_by_label('Contract status').select_option('history')
        assert page.locator('[data-contract=R002]').count()==1
        assert page.locator('[data-contract=R001]').count()==0
        page.get_by_label('Contract status').select_option('all')
        page.get_by_label('Search contracts').fill('Ford')
        assert page.get_by_text('No matching contracts in the pinned sample.').is_visible()
        page.get_by_label('Search contracts').fill('c002')
        assert page.locator('[data-contract=R001]').count()==1
        assert page.locator('[data-contract=R002]').count()==0
        page.get_by_label('Search contracts').fill('')
        page.get_by_label('Contract status').select_option('archived')
        assert page.get_by_text('No matching contracts in the pinned sample.').is_visible()
        capture('empty-register')
        click('Booking')
        click('Review quote ›')
        click('Rehearse stale quote')
        capture('stale-quote')
        click('Re-review details')
        click('Review quote ›')
        click('Rehearse failed write')
        capture('failed-write')
        close()
        assert page.get_by_role('heading',name='Review the quote').is_visible()
        click('Preview receipt layout')
        assert page.get_by_text('Not issued',exact=True).is_visible()
        capture('receipt-design')
        close()
        click('SQLite Lab')
        for stage in ['Quote','Confirm','Return','Archive','Retire']: click('Rehearse '+stage)
        assert page.get_by_text('Illustrative sequence finished.',exact=False).is_visible()
        capture('lab-finished')
        click('Overview')
        assert page.get_by_text('130',exact=True).is_visible()
        assert page.get_by_text('131',exact=True).is_visible()
        assert not errors,errors
        page.close()
    browser.close()
(build.out/'closure-report.json').write_text(json.dumps(report,indent=2)+'\n')
print('CLOSURE_REPORT '+json.dumps(report,separators=(',',':')),flush=True)
