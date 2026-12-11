"""Browser evidence, not native acceptance."""
import hashlib,json,os,shutil,subprocess
from pathlib import Path
from PIL import Image,ImageDraw
from playwright.sync_api import sync_playwright
from generate import generate,OUT as GENERATED
OUT=Path(os.environ.get('VISUAL_OUT','/tmp/rentinmotion-workspaces'))
OUT.mkdir(parents=True,exist_ok=True)
frames=generate()
assert len(frames)==36 and len({f['name'] for f in frames})==36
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
          return {outside:bad,brokenImages:images.filter(e=>!e.complete||!e.naturalWidth).map(e=>e.alt),mainOverflowX:m.scrollWidth>m.clientWidth+1,mainOverflowY:m.scrollHeight>m.clientHeight+1,imageCount:images.length,staticDisclosure:document.querySelector('footer').innerText.includes('No transactions')};
        }"""))
        path=OUT/(f['name']+'.png')
        page.screenshot(path=str(path),animations='disabled')
        page.close()
        f['sha256']=hashlib.sha256(path.read_bytes()).hexdigest()
        report['frames'].append(f)
    browser.close()
for theme in ('obsidian','precision','atelier'):
    sheet=Image.new('RGB',(1200,1020),'#e4e4e4')
    draw=ImageDraw.Draw(sheet)
    for i,f in enumerate(x for x in frames if x['theme']==theme):
        x=(i%3)*400;y=(i//3)*255
        with Image.open(OUT/(f['name']+'.png')) as img:
            img.thumbnail((390,225));sheet.paste(img,(x+5,y+20))
        draw.text((x+5,y+4),f['name'],fill='#111111')
    sheet.save(OUT/(theme+'-contact.jpg'),quality=85)
(OUT/'report.json').write_text(json.dumps(report,indent=2)+'\n')
print('WORKSPACE_REPORT '+json.dumps(report,separators=(',',':')),flush=True)
if any(f['outside'] or f['brokenImages'] or f['mainOverflowX'] or f['mainOverflowY'] or not f['staticDisclosure'] for f in frames):
    raise SystemExit('Viewport or asset issue; inspect evidence and correct')
