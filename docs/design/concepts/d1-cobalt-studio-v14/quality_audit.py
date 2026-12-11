"""D1 browser-scope rendered contrast/focus audit; not native certification."""
import argparse, hashlib, io, json, math, re, shutil
from pathlib import Path
from PIL import Image
from playwright.sync_api import sync_playwright

args=argparse.ArgumentParser()
args.add_argument('--html',type=Path)
args.add_argument('--out',type=Path)
a=args.parse_args()
if a.html:
    html=a.html; out=a.out or html.parent
else:
    import build
    html=build.original_path; out=a.out or build.out
out.mkdir(parents=True,exist_ok=True)
source=html.read_text(encoding='utf-8')
assert 'data:image/jpeg;base64,' not in source
report={'html_sha256':hashlib.sha256(html.read_bytes()).hexdigest(),'text':[],'controls':[]}
lin=[x/255/12.92 if x/255<=.04045 else ((x/255+.055)/1.055)**2.4 for x in range(256)]
def lum(c):return sum(w*lin[round(x)] for w,x in zip((.2126,.7152,.0722),c))
def ratio(a,b):
    a,b=lum(a),lum(b);return (max(a,b)+.05)/(min(a,b)+.05)
TEXT=r'''()=>{const modal=document.querySelector('dialog[open]');return [...(modal||document.body).querySelectorAll('*')].flatMap(e=>{if(e.closest('svg,script,style,dialog:not([open]),:disabled')||!e.getClientRects().length)return [];let c=getComputedStyle(e);if(c.visibility!=='visible')return [];let bounds=[0,0,innerWidth,innerHeight];let opacity=1;for(let p=e;p;p=p.parentElement){let s=getComputedStyle(p),r=p.getBoundingClientRect();opacity*=+s.opacity;if(p!==e&&/(hidden|clip|auto|scroll)/.test(s.overflowX)){bounds[0]=Math.max(bounds[0],r.left);bounds[2]=Math.min(bounds[2],r.right)}if(p!==e&&/(hidden|clip|auto|scroll)/.test(s.overflowY)){bounds[1]=Math.max(bounds[1],r.top);bounds[3]=Math.min(bounds[3],r.bottom)}}return [...e.childNodes].filter(n=>n.nodeType===3&&n.textContent.trim()).flatMap(n=>{let range=document.createRange();range.selectNodeContents(n);return [...range.getClientRects()].map(r=>({text:n.textContent.trim().slice(0,70),color:c.color,opacity,size:parseFloat(c.fontSize),weight:Number(c.fontWeight),rect:[Math.max(r.left,bounds[0]),Math.max(r.top,bounds[1]),Math.min(r.right,bounds[2]),Math.min(r.bottom,bounds[3])]}))})})}'''
with sync_playwright() as p:
    b=p.chromium.launch(executable_path=shutil.which('google-chrome') or shutil.which('chromium'),args=['--no-sandbox','--disable-gpu']);report['browser']=b.version
    for w,h in [(1500,860),(1280,720),(1024,660)]:
        pg=b.new_page(viewport={'width':w,'height':h},reduced_motion='reduce');pg.route('http**/*',lambda r:r.abort());pg.set_content(source)
        def click(n):pg.get_by_role('button',name=n,exact=True).click(timeout=5000)
        def text(name):
            rows=pg.evaluate(TEXT);style=pg.add_style_tag(content='*{-webkit-text-fill-color:transparent!important;text-shadow:none!important}');im=Image.open(io.BytesIO(pg.screenshot(animations='disabled'))).convert('RGB');style.evaluate('(e)=>e.remove()');checked=[];skip=0
            for r in rows:
                x1,y1,x2,y2=r['rect'];x1=max(0,math.ceil(x1));y1=max(0,math.ceil(y1));x2=min(w,math.floor(x2));y2=min(h,math.floor(y2))
                if x2-x1<2 or y2-y1<2:skip+=1;continue
                c=list(map(float,re.findall(r'[\d.]+',r['color'])));alpha=(c[3] if len(c)>3 else 1)*r['opacity'];colors=im.crop((x1,y1,x2,y2)).getcolors((x2-x1)*(y2-y1))
                v=min(ratio([round(c[i]*alpha+bg[i]*(1-alpha)) for i in range(3)],bg) for _,bg in colors)
                limit=3 if r['size']>=24 or r['size']>=18.67 and r['weight']>=700 else 4.5
                checked.append(dict(text=r['text'],minimum=round(v,3),limit=limit,passed=v>=limit))
            bad=[x for x in checked if not x['passed']];report['text'].append(dict(width=w,view=name,count=len(checked),clipped=skip,minimum=min((r['minimum'] for r in checked),default=None),fail=bad))
            assert not bad,(w,name,bad)
        text('overview');click('Vehicles');pg.locator('[data-car=C001]').click();text('fleet');click('Add vehicle');text('add');pg.keyboard.press('Escape');click('Rentals');text('rentals');click('Review return');text('return');pg.keyboard.press('Escape');click('Booking');text('booking');click('Review quote ›');text('quote');click('SQLite Lab');text('lab');click('Rehearse Quote');text('lab-quote');click('Vehicles');pg.locator('[data-car=C001]').click();click('Removal eligibility');text('remove-blocked');pg.keyboard.press('Escape');click('Photo treatment');text('photo');pg.keyboard.press('Escape');click('Rentals');pg.get_by_label('Contract status').select_option('returned');click('Review archive');text('archive');pg.keyboard.press('Escape');click('Deletion eligibility');text('delete');pg.keyboard.press('Escape');click('Booking');click('Review quote ›');click('Rehearse stale quote');text('stale');click('Re-review details');click('Review quote ›');click('Rehearse failed write');text('write-error');pg.keyboard.press('Escape');click('Preview receipt layout');text('receipt');pg.close()
        pg=b.new_page(viewport={'width':w,'height':h},reduced_motion='reduce');pg.route('http**/*',lambda r:r.abort());pg.set_content(source)
        def control(label,e,boundary=False):
            e.scroll_into_view_if_needed();pg.keyboard.press('Tab');e.focus();q=e.evaluate('''e=>{let s=getComputedStyle(e);return {rect:e.getBoundingClientRect().toJSON(),color:s.outlineColor,offset:parseFloat(s.outlineOffset),width:parseFloat(s.outlineWidth),visible:e.matches(':focus-visible')}}''');im=Image.open(io.BytesIO(pg.screenshot(animations='disabled'))).convert('RGB');r=q['rect'];x=(r['left']+r['right'])/2;y=(r['top']+r['bottom'])/2;t=q['offset'];u=q['width'];edges=[];intended=tuple(map(int,re.findall(r'\d+',q['color'])[:3]))
            for axis,d,v1,v2 in [('y',-1,r['top'],x),('y',1,r['bottom'],x),('x',-1,r['left'],y),('x',1,r['right'],y)]:
                def pixel(dist):
                    v=v1+d*dist;xx,yy=(round(v2),round(v)) if axis=='y' else (round(v),round(v2));return im.getpixel((xx,yy)) if 0<=xx<w and 0<=yy<h else None
                ring=pixel(t+u/2);outer=pixel(t+u+2);inner=pixel(max(.5,t/2))
                if ring is None or outer is None or inner is None:continue
                if sum(abs(a-b) for a,b in zip(ring,intended))<=18:edges.append(dict(edge=axis+str(d),ring=ring,outer=outer,inner=inner,ratio=round(min(ratio(ring,outer),ratio(ring,inner)),3)))
            record=dict(width=w,label=label,focus_visible=q['visible'],edges=edges,minimum=min((x['ratio'] for x in edges),default=0));assert q['visible'] and len(edges)==4 and record['minimum']>=3,record
            if boundary:
                e.blur();im=Image.open(io.BytesIO(pg.screenshot(animations='disabled'))).convert('RGB');xx=round(x);yy=round(r['top']);vals=[im.getpixel((xx,yy+i)) for i in [-2,0,2] if 0<=yy+i<h];record['boundary_pixels']=vals;record['boundary_ratio']=round(min(ratio(vals[1],vals[0]),ratio(vals[1],vals[2])),3) if len(vals)==3 else 0;assert record['boundary_ratio']>=3,record
            report['controls'].append(record)
        control('sidebar',pg.get_by_role('button',name='Overview',exact=True));control('hero-primary',pg.get_by_role('button',name='Review contract ›',exact=True));click('Vehicles');control('search',pg.get_by_label('Search vehicles'),True);control('filter',pg.get_by_label('Availability filter'),True);control('gallery-selected',pg.locator('[data-car=C001]'));pg.locator('[data-car=C001]').click();control('inspector-primary',pg.get_by_role('button',name='Review booking ›',exact=True));click('Add vehicle');control('dialog-input',pg.get_by_label('Daily rate (R)'),True);control('dialog-select',pg.get_by_label('Vehicle category'),True);control('dialog-action',pg.get_by_role('button',name='Rehearse action'));pg.keyboard.press('Escape');click('Rentals');control('register-search',pg.get_by_label('Search contracts'),True);click('Review return');control('return-action',pg.get_by_role('button',name='Rehearse action'));pg.keyboard.press('Escape');click('Booking');control('duration',pg.get_by_label('Duration (days)'),True);control('booking-review',pg.get_by_role('button',name='Review quote ›',exact=True));pg.close()
        print('Quality audit passed viewport',w,flush=True)
    pg=b.new_page(viewport={'width':1500,'height':860},reduced_motion='reduce');pg.set_content(source);pg.evaluate('''()=>{const first=Object.entries(artGroups).map(([k,names])=>vehicles.find(v=>v.name===names[0]));document.body.innerHTML='<div style="display:grid;grid-template-columns:repeat(5,1fr);gap:12px;padding:12px;background:#fff">'+first.map(v=>'<article><h3>'+artLabels[artClass(v)]+'</h3>'+studioArt(v)+'</article>').join('')+'</div>'}''');pg.screenshot(path=str(out/'studio-all-art.png'));pg.close();b.close()
report['all_art_sha256']=hashlib.sha256((out/'studio-all-art.png').read_bytes()).hexdigest()
(out/'quality-audit-report.json').write_text(json.dumps(report,indent=2)+'\n')
print('QUALITY_REPORT '+json.dumps({'browser':report['browser'],'html_sha256':report['html_sha256'],'text_views':len(report['text']),'text_ranges':sum(r['count'] for r in report['text']),'clipped_ranges':sum(r['clipped'] for r in report['text']),'minimum_text':min(r['minimum'] for r in report['text']),'focus_samples':len(report['controls']),'minimum_focus':min(r['minimum'] for r in report['controls']),'boundary_samples':sum('boundary_ratio' in r for r in report['controls']),'minimum_boundary':min(r['boundary_ratio'] for r in report['controls'] if 'boundary_ratio' in r),'all_art_sha256':report['all_art_sha256']},separators=(',',':')),flush=True)
