"""Complete model coverage with reviewed Batch 08 references."""
from pathlib import Path
import importlib.util, json, re, hashlib, base64, io
from PIL import Image
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[3]
spec=importlib.util.spec_from_file_location('v16',HERE.parent/'d1-cobalt-photo-v16'/'build.py')
base=importlib.util.module_from_spec(spec);spec.loader.exec_module(base)
out=base.out
page=base.path.read_text(encoding='utf-8')
def read_var(name):
    return json.loads(re.search(r'^const '+name+r'=(.*?);$',page,re.M).group(1))
vehicles=read_var('vehicles');photos=read_var('photos');originals=read_var('originals')
credits=read_var('batch06Credits')
manifest=json.loads((ROOT/'catalogue_acquisition/batch08/source_manifest.json').read_text())
assert len(manifest['images'])==2
for rec in manifest['images']:
    rel=rec['local_file'];raw=(ROOT/rel).read_bytes()
    assert hashlib.sha256(raw).hexdigest()==rec['sha256'],rel
    matched=[v for v in vehicles if v['name']==rec['make']+' '+rec['model']]
    assert len(matched)==1,rel
    v=matched[0]
    if v['id']=='C102':
        old=v['asset']
        assert old=='catalogue_acquisition/batch07/images/toyota_gr_yaris.jpg'
        del photos[old];del originals[old];del credits[old]
    else:
        assert v['id']=='C120' and not v['asset']
    v['asset']=rel
    with Image.open(io.BytesIO(raw)) as im:
        im.verify()
    with Image.open(io.BytesIO(raw)) as im:
        im=im.convert('RGB');im.thumbnail((640,480));buf=io.BytesIO();im.save(buf,'JPEG',quality=86,optimize=True)
    photos[rel]='data:image/jpeg;base64,'+base64.b64encode(buf.getvalue()).decode()
    originals[rel]='data:image/jpeg;base64,'+base64.b64encode(raw).decode()
    credits[rel]={k:rec[k] for k in ('creator','source_page','licence','licence_url','modification')}
assert len(vehicles)==131 and sum(bool(v['asset']) for v in vehicles)==131
assert [v['id'] for v in vehicles if not v['asset']]==[]
assert len(photos)==len(originals)==70 and len(credits)==42
for name,value in [('vehicles',vehicles),('photos',photos),('originals',originals),('batch06Credits',credits)]:
    page,n=re.subn(r'^const '+name+r'=.*?;$',lambda _: 'const '+name+'='+json.dumps(value,separators=(',',':'))+';',page,flags=re.M)
    assert n==1,name
assert '130 mapped records / 1 fallback record' in page
page=page.replace('130 mapped records / 1 fallback record','131 mapped records / 0 fallback records').replace('COBALT / v1.6 PHOTO CATALOGUE','COBALT / v1.7 PHOTO CATALOGUE')
path=out/'RENTinMOTION_Cobalt_Photo_Catalogue_v17.html'
path.write_text(page,encoding='utf-8')
(out/'photo-v17-assets.json').write_text(json.dumps({'records':131,'mapped_records':131,'unique_references':70,'fallback_records':0,'new_records':1,'replacement_records':1,'new_references':2,'prototype_sha256':hashlib.sha256(path.read_bytes()).hexdigest()},indent=2)+'\n')
