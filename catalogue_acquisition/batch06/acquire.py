"""Acquire a pinned list of Commons references into a staging artifact; never auto-commit."""
import base64, hashlib, html, io, json, os, re, time
from pathlib import Path
from urllib.parse import urlparse
import requests
from PIL import Image, ImageOps, ImageDraw
HERE=Path(__file__).resolve().parent
OUT=Path(os.environ.get('ACQUISITION_OUT',str(HERE/'staged')))
OUT.mkdir(parents=True,exist_ok=True)
(OUT/'images').mkdir(exist_ok=True)
session=requests.Session()
session.headers['User-Agent']='RENTinMOTION-PortfolioAssetAcquisition/1.0 (https://github.com/Sonkhe-Shongwe/RentalStudio-Development; non-commercial demo)'
api='https://commons.wikimedia.org/w/api.php'
def clean(s):return html.unescape(re.sub(r'<[^>]+>','',s or '')).strip()
def value(meta,k):return clean(meta.get(k,{}).get('value',''))
def get(url,**kw):
    for attempt in range(3):
        try:
            r=session.get(url,timeout=(10,30),**kw)
            if r.status_code in (429,502,503,504) and attempt<2:
                time.sleep(3*(attempt+1));continue
            r.raise_for_status();return r
        except requests.RequestException:
            if attempt==2:raise
            time.sleep(2*(attempt+1))
candidates=json.loads((HERE/'candidates.json').read_text())
report={'images':[],'omitted':[]}
for c in candidates:
    try:
        r=get(api,params={'action':'query','format':'json','formatversion':2,'titles':'File:'+c['file'],'prop':'imageinfo','iiprop':'url|extmetadata|size|mime','iiurlwidth':1024}).json()
        page=r['query']['pages'][0]
        info=page['imageinfo'][0];m=info['extmetadata']
        licence=value(m,'LicenseShortName');licence_url=value(m,'LicenseUrl');creator=value(m,'Artist')
        if not creator or not licence_url or not re.fullmatch(r'(CC0(?: 1\.0)?|CC BY(?:-SA)? (?:2\.0|2\.5|3\.0|4\.0)(?: [A-Za-z ]+)?)',licence,re.I):
            raise ValueError('unsupported or incomplete license metadata: '+licence)
        if urlparse(licence_url).hostname not in ('creativecommons.org','www.creativecommons.org'):
            raise ValueError('unexpected license link')
        raw=None;used=None
        for url in dict.fromkeys([info.get('thumburl'),info.get('url')]):
            if not url or urlparse(url).hostname!='upload.wikimedia.org':continue
            try:raw=get(url).content;used=url;break
            except requests.RequestException:continue
        if raw is None:raise ValueError('no image bytes')
        with Image.open(io.BytesIO(raw)) as image:
            im=ImageOps.exif_transpose(image).convert('RGB')
            im.thumbnail((1024,680),Image.Resampling.LANCZOS)
            if min(im.size)<160:raise ValueError('reference too small')
            # Preserve entire subject; use native aspect ratio, common matte handled by UI.
            dest=OUT/'images'/(c['slug']+'.jpg')
            im.save(dest,'JPEG',quality=85,optimize=True)
        data=dest.read_bytes()
        with Image.open(io.BytesIO(data)) as decoded:decoded.verify()
        rec={**c,'source_title':page['title'],'source_page':info['descriptionurl'],'creator':creator,'licence':licence,'licence_url':licence_url,'source_url':used,'sha256':hashlib.sha256(data).hexdigest(),'source_sha256':hashlib.sha256(raw).hexdigest(),'local_file':'catalogue_acquisition/batch06/images/'+dest.name,'width':im.width,'height':im.height,'modification':'Oriented, resized, re-encoded as JPEG; retained original image license. Model reference, not individual unit photo.','review':'pending visual review'}
        report['images'].append(rec)
        print('ACQUIRED '+json.dumps(rec,ensure_ascii=True,separators=(',',':')),flush=True)
        # Chunked base64 bridge for reviewed public assets, not credentials or private data.
        encoded=base64.b64encode(data).decode('ascii')
        for index in range(0,len(encoded),3000):
            print('IMAGE_CHUNK '+c['slug']+' '+str(index//3000)+' '+encoded[index:index+3000],flush=True)
    except Exception as exc:
        report['omitted'].append({**c,'error':str(exc)[:450]})
        print('OMITTED '+json.dumps(report['omitted'][-1],ensure_ascii=True),flush=True)
    time.sleep(.5)
(OUT/'source_manifest.json').write_text(json.dumps(report,indent=2,ensure_ascii=True)+'\n')
if report['images']:
    cols=4;cw,ch=300,224
    sheet=Image.new('RGB',(cols*cw,((len(report['images'])+cols-1)//cols)*ch),'#e8e9eb');draw=ImageDraw.Draw(sheet)
    for i,r in enumerate(report['images']):
        x=(i%cols)*cw;y=(i//cols)*ch
        with Image.open(OUT/'images'/(r['slug']+'.jpg')) as img:
            img.thumbnail((cw-16,ch-34));sheet.paste(img,(x+(cw-img.width)//2,y+5+(ch-34-img.height)//2))
        draw.text((x+8,y+ch-24),r['make']+' '+r['model'],fill='#101114')
    sheet.save(OUT/'review.jpg',quality=90)
print('ACQUISITION_REPORT '+json.dumps({'requested':len(candidates),'acquired':len(report['images']),'omitted':len(report['omitted']),'manifest_sha256':hashlib.sha256((OUT/'source_manifest.json').read_bytes()).hexdigest()},separators=(',',':')),flush=True)
if not report['images']:raise SystemExit('No successful downloads; no catalogue mapping changed')
