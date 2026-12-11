"""Browser evidence, not native acceptance."""
import base64,hashlib,json,os,shutil,subprocess
from pathlib import Path
from PIL import Image,ImageDraw
from playwright.sync_api import sync_playwright
from generate import generate,OUT as GENERATED
OUT=Path(os.environ.get('VISUAL_OUT','/tmp/rentinmotion-workspaces'))
OUT.mkdir(parents=True,exist_ok=True)
frames=generate()
assert len(frames)==42 and len({f['name'] for f in frames})==42
report={'source':subprocess.check_output(['git','rev-parse','HEAD'],text=True).strip(),'frames':[]}
with sync_playwright() as p:
    browser=p.chromium.launch(executable_path=os.environ.get('CHROME_PATH') or shutil.which('google-chrome') or shutil.which('chromium'),args=['--no-sandbox','--disable-gpu'])
    report['browser']=browser.version
    for f in frames:
        page=browser.new_page(viewport={'width':f['width'],'height':f['height']},device_scale_factor=1)
        page.route('http**/*',lambda route:route.abort())
        page.goto((GENERATED/(f['name']+'.html')).as_uri())
        page.evaluate('document.fonts.ready')
        f.update(page.evaluate("""() => {
          const m=document.querySelector('main');
          const bad=Array.from(document.querySelectorAll('h1,.metric,.urgent,.available,.contracts,.ready')).filter(e=>{const b=e.getBoundingClientRect();return b.left<-.5||b.top<-.5||b.right>innerWidth+.5||b.bottom>innerHeight-27.5}).map(e=>e.textContent.trim().slice(0,90));
          const images=Array.from(document.images);
          const inside=(el,root)=>{const b=el.getBoundingClientRect(),r=root.getBoundingClientRect();return b.left>=r.left-1&&b.right<=r.right+1&&b.top>=r.top-1&&b.bottom<=r.bottom+1};
          const cards=Array.from(document.querySelectorAll('.gallery .vehicle'));
          const clippedCards=cards.filter(e=>!inside(e,e.closest('.list'))).map(e=>e.innerText.slice(0,100));
          const inspector=document.querySelector('.inspector');
          const clippedActions=inspector?Array.from(inspector.querySelectorAll('button')).filter(e=>!inside(e,inspector)).map(e=>e.innerText):[];
          const cardTextOverflow=cards.flatMap(e=>Array.from(e.querySelectorAll('.details>*')).filter(x=>x.scrollWidth>x.clientWidth+1).map(x=>x.innerText));
          return {clippedCards,clippedActions,cardTextOverflow,outside:bad,brokenImages:images.filter(e=>!e.complete||!e.naturalWidth).map(e=>e.alt),mainOverflowX:m.scrollWidth>m.clientWidth+1,mainOverflowY:m.scrollHeight>m.clientHeight+1,imageCount:images.length,staticDisclosure:document.querySelector('footer').innerText.includes('No transactions')};
        }"""))
        path=OUT/(f['name']+'.png')
        page.screenshot(path=str(path),animations='disabled')
        page.close()
        f['sha256']=hashlib.sha256(path.read_bytes()).hexdigest()
        report['frames'].append(f)
    browser.close()
for theme in ('obsidian','precision','atelier'):
    sheet=Image.new('RGB',(1200,1275),'#e4e4e4')
    draw=ImageDraw.Draw(sheet)
    for i,f in enumerate(x for x in frames if x['theme']==theme):
        x=(i%3)*400;y=(i//3)*255
        with Image.open(OUT/(f['name']+'.png')) as img:
            img.thumbnail((390,225));sheet.paste(img,(x+5,y+20))
        draw.text((x+5,y+4),f['name'],fill='#111111')
    sheet.save(OUT/(theme+'-contact.jpg'),quality=85)
    # Durable review images can be archived from CI logs without external file transfer.
    preview=OUT/(theme+'-review.jpg')
    sheet.resize((900,956)).save(preview,quality=65,optimize=True)
    encoded=base64.b64encode(preview.read_bytes()).decode('ascii')
    pieces=[encoded[i:i+4096] for i in range(0,len(encoded),4096)]
    for i,piece in enumerate(pieces):
        print(f'WORKSPACE_PREVIEW {theme} {i+1}/{len(pieces)} {piece}',flush=True)
    report.setdefault('previews',{})[theme]=hashlib.sha256(preview.read_bytes()).hexdigest()
(OUT/'report.json').write_text(json.dumps(report,indent=2)+'\n')
print('WORKSPACE_REPORT '+json.dumps(report,separators=(',',':')),flush=True)
if any(f['clippedCards'] or f['clippedActions'] or f['cardTextOverflow'] or f['outside'] or f['brokenImages'] or f['mainOverflowX'] or f['mainOverflowY'] or not f['staticDisclosure'] for f in frames):
    raise SystemExit('Viewport or asset issue; inspect evidence and correct')
