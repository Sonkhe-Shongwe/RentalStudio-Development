"""Reconcile current public Commons metadata against the existing mapped local bytes; read only."""
import json, hashlib, html, re, os
from pathlib import Path
from PIL import Image
import requests
def clean(s): return html.unescape(re.sub(r'<[^>]+>','',s or '')).strip()
def value(m,k): return clean(m.get(k,{}).get('value',''))
records=json.loads(Path('catalogue_acquisition/batch09/legacy_sources.json').read_text())
assert len(records)==28
s=requests.Session()
s.headers['User-Agent']='RENTinMOTION-PortfolioReferenceReconciliation/1.0 (https://github.com/Sonkhe-Shongwe/RentalStudio-Development)'
out=[]
for r in records:
    try:
        res=s.get('https://commons.wikimedia.org/w/api.php',params={'action':'query','format':'json','formatversion':2,'titles':r['title'],'redirects':1,'prop':'imageinfo','iiprop':'url|extmetadata'},timeout=25)
        res.raise_for_status()
        page=res.json()['query']['pages'][0]
        info=page['imageinfo'][0];m=info['extmetadata']
        raw=Path(r['path']).read_bytes()
        with Image.open(r['path']) as im: im.verify()
        row={**r,'source_title':page['title'],'creator':value(m,'Artist'),'licence':value(m,'LicenseShortName'),'licence_url':value(m,'LicenseUrl'),'description':value(m,'ImageDescription')[:550],'sha256':hashlib.sha256(raw).hexdigest()}
    except Exception as exc: row={**r,'error':str(exc)[:300]}
    out.append(row)
    print('LEGACY_REFERENCE '+json.dumps(row,ensure_ascii=True,separators=(',',':')),flush=True)
p=Path(os.environ['RUNNER_TEMP'])/'vehicle-references-batch09'
p.mkdir(exist_ok=True)
(p/'legacy_reconciliation.json').write_text(json.dumps(out,indent=2,ensure_ascii=True)+'\n')
print('LEGACY_RECONCILIATION '+json.dumps({'records':len(out),'retrieved':sum('error' not in r for r in out)}),flush=True)
