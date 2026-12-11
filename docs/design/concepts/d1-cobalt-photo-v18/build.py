"""Correct CB500F and provide source credits for every model reference."""
from pathlib import Path
import importlib.util, json, re, hashlib, base64, io
from PIL import Image
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[3]
spec=importlib.util.spec_from_file_location('v17',HERE.parent/'d1-cobalt-photo-v17'/'build.py')
base=importlib.util.module_from_spec(spec);spec.loader.exec_module(base)
out=base.out
page=base.path.read_text(encoding='utf-8')
def read_var(name):
    return json.loads(re.search(r'^const '+name+r'=(.*?);$',page,re.M).group(1))
vehicles=read_var('vehicles');photos=read_var('photos');originals=read_var('originals')
credits=read_var('batch06Credits')
legacy=json.loads((ROOT/'catalogue_acquisition/batch09/legacy_reconciliation.json').read_text())['records']
assert len(legacy)==28
for rec in legacy:
    rel=rec['path'];raw=(ROOT/rel).read_bytes()
    assert hashlib.sha256(raw).hexdigest()==rec['sha256'],rel
    assert originals[rel]=='data:image/jpeg;base64,'+base64.b64encode(raw).decode(),rel
    assert rec['licence']=='CC0' and rec['creator']==rec['declared_creator']
    if rec['model']=='Honda CB500F':continue
    assert any(v['asset']==rel and v['name']==rec['model'] for v in vehicles),rel
    credits[rel]={k:rec[k] for k in ('creator','source_page','licence','licence_url')}
    credits[rel]['modification']='Resized/re-encoded; model reference, not actual unit.'
rec=json.loads((ROOT/'catalogue_acquisition/batch09/source_manifest.json').read_text())['images'][0]
v=next(v for v in vehicles if v['id']=='M001')
old=v['asset'];assert old=='assets/portfolio/honda_cb500.jpg' and v['name']=='Honda CB500F'
assert sum(x['asset']==old for x in vehicles)==1
del photos[old];del originals[old]
rel=rec['local_file'];raw=(ROOT/rel).read_bytes()
assert hashlib.sha256(raw).hexdigest()==rec['sha256'],rel
with Image.open(io.BytesIO(raw)) as im: im.verify()
with Image.open(io.BytesIO(raw)) as im:
    im=im.convert('RGB');im.thumbnail((640,480));buf=io.BytesIO();im.save(buf,'JPEG',quality=86,optimize=True)
photos[rel]='data:image/jpeg;base64,'+base64.b64encode(buf.getvalue()).decode()
originals[rel]='data:image/jpeg;base64,'+base64.b64encode(raw).decode()
credits[rel]={k:rec[k] for k in ('creator','source_page','licence','licence_url','modification')}
v['asset']=rel
assert len(vehicles)==131 and all(v['asset'] in photos for v in vehicles)
assert len(photos)==len(originals)==len(credits)==70 and set(photos)==set(credits)==set(originals)
for name,value in [('vehicles',vehicles),('photos',photos),('originals',originals),('batch06Credits',credits)]:
    page,n=re.subn(r'^const '+name+r'=.*?;$',lambda _: 'const '+name+'='+json.dumps(value,separators=(',',':'))+';',page,flags=re.M)
    assert n==1,name
page=page.replace('COBALT / v1.7 PHOTO CATALOGUE','COBALT / v1.8 PHOTO CATALOGUE')
path=out/'RENTinMOTION_Cobalt_Photo_Catalogue_v18.html'
path.write_text(page,encoding='utf-8')
(out/'photo-v18-assets.json').write_text(json.dumps({'records':131,'mapped_records':131,'unique_references':70,'credited_references':70,'fallback_records':0,'prototype_sha256':hashlib.sha256(path.read_bytes()).hexdigest()},indent=2)+'\n')
