"""Extend v1.2 to the full fictional native catalogue; no native changes."""
from pathlib import Path
import importlib.util, json, re, hashlib, base64, io
from PIL import Image
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[3]
spec=importlib.util.spec_from_file_location('v12',HERE.parent/'d1-cobalt-closure-v12'/'build.py')
base=importlib.util.module_from_spec(spec);spec.loader.exec_module(base)
out=base.out
mapping={}
for rel,prefix in [('portfolio/photo_map.tsv','assets/portfolio/'),('catalogue_acquisition/model_photo_map.tsv','catalogue_acquisition/')]:
    for line in (ROOT/rel).read_text().splitlines():
        make,model,slug=line.split('|')
        mapping[(make.casefold(),model.casefold())]=prefix+slug+'.jpg'
mapping.update({('toyota','corolla'):'assets/toyota_corolla.jpg',('ford','ranger'):'assets/ford_ranger.jpg',('hyundai','i20'):'assets/hyundai_i20.jpg'})
vehicles=[]
for line in (ROOT/'portfolio/vehicles.txt').read_text().splitlines():
    kind,id,make,model,rate,rented,extra=line.split('|')
    vehicles.append(dict(id=id,name=make+' '+model,kind=kind,rate=float(rate),rented=rented=='1',extra=int(extra),asset=mapping.get((make.casefold(),model.casefold()))))
vehicles.sort(key=lambda v:v['id'])
assert len(vehicles)==131 and len({v['id'] for v in vehicles})==131 and sum(v['rented'] for v in vehicles)==1
assert sum(v['asset'] is not None for v in vehicles)==60
assert len({v['asset'] for v in vehicles if v['asset']})==28
photos={};originals={};manifest={}
for rel in sorted({v['asset'] for v in vehicles if v['asset']}):
    raw=(ROOT/rel).read_bytes()
    with Image.open(io.BytesIO(raw)) as image:
        im=image.convert('RGB');im.thumbnail((640,480))
        buf=io.BytesIO();im.save(buf,format='JPEG',quality=86,optimize=True);derived=buf.getvalue()
    photos[rel]='data:image/jpeg;base64,'+base64.b64encode(derived).decode()
    originals[rel]='data:image/jpeg;base64,'+base64.b64encode(raw).decode()
    manifest[rel]={'source_sha256':hashlib.sha256(raw).hexdigest(),'display_sha256':hashlib.sha256(derived).hexdigest(),'display_bytes':len(derived)}
def make(only):
    page=base.path.read_text(encoding='utf-8')
    for name,value in [('vehicles',vehicles),('photos',{} if only else photos),('originals',{} if only else originals)]:
        page,n=re.subn(r'^const '+name+r'=.*?;$',lambda _: 'const '+name+'='+json.dumps(value,separators=(',',':'))+';',page,flags=re.M)
        assert n==1,name
    marker='\nrender();\n</script>'
    assert page.count(marker)==1
    page=page.replace(marker,'\nconst illustrationOnly='+json.dumps(only)+';\n'+(HERE/'catalogue.js').read_text()+marker)
    page=page.replace('</style><body>',(HERE/'catalogue.css').read_text()+'</style><body>',1).replace('COBALT / v1.2 STATE REVIEW','COBALT / v1.3 CATALOGUE')
    if only: assert 'data:image/jpeg;base64,' not in page
    path=out/('RENTinMOTION_Cobalt_Original_Art_v13.html' if only else 'RENTinMOTION_Cobalt_Catalogue_v13.html')
    path.write_text(page,encoding='utf-8');return path
path=make(False);original_path=make(True)
(out/'catalogue-assets.json').write_text(json.dumps({'records':131,'mapped_records':60,'unique_references':28,'fallback_records':71,'assets':manifest,'prototype_sha256':hashlib.sha256(path.read_bytes()).hexdigest(),'original_only_sha256':hashlib.sha256(original_path.read_bytes()).hexdigest()},indent=2)+'\n')
