"""Build a self-contained, offline fictional design prototype from existing repository assets."""
from pathlib import Path
import importlib.util,json,os,hashlib,base64,io
from PIL import Image
HERE=Path(__file__).resolve().parent
spec=importlib.util.spec_from_file_location('prior',HERE.parent/'d1-cobalt-v07'/'generate.py')
prior=importlib.util.module_from_spec(spec)
spec.loader.exec_module(prior)
a=prior.assets()
vehicles=[dict(id=v[1],name=v[2]+' '+v[3],rate=float(v[4]),rented=v[5]=='1') for v in prior.fleet_data()]
assert len(vehicles)==6 and sum(x['rented'] for x in vehicles)==1
out=Path(os.environ.get('VISUAL_OUT','/tmp/rim-cobalt-experience'))
out.mkdir(parents=True,exist_ok=True)
# Per-model editorial crops are display derivatives only; original bytes are retained.
frames={'C001':(.17,.35,.72,.85),'C002':(.11,.065,.90,.93),'C003':(.275,.20,.73,.74),'C004':(.015,.16,.985,.88),'C005':(.17,.16,.87,.75),'C006':(.17,.22,.90,.94)}
originals={v['id']:a[v['id']] for v in vehicles}
framed={}
asset_report={}
for key,uri in originals.items():
    raw=base64.b64decode(uri.split(',',1)[1])
    with Image.open(io.BytesIO(raw)) as image:
        w,h=image.size
        rect=tuple(round(x*(w if j%2==0 else h)) for j,x in enumerate(frames[key]))
        im=image.convert('RGB').crop(rect)
        im.thumbnail((1000,750),Image.Resampling.LANCZOS)
        buf=io.BytesIO()
        im.save(buf,format='JPEG',quality=90,optimize=True)
        derived=buf.getvalue()
        framed[key]='data:image/jpeg;base64,'+base64.b64encode(derived).decode('ascii')
        asset_report[key]={'source_path':prior.FILES[key],'source_sha256':hashlib.sha256(raw).hexdigest(),'source_size':[w,h],'crop_px':list(rect),'derived_size':list(im.size),'derived_sha256':hashlib.sha256(derived).hexdigest(),'disclosure':'model reference; not unit photo; publication rights unresolved'}
(out/'photo-framing.json').write_text(json.dumps(asset_report,indent=2)+'\n')
page=(HERE/'prototype.html').read_text(encoding='utf-8').replace('__LOGO__',a['logo']).replace('__VEHICLES__',json.dumps(vehicles)).replace('__PHOTOS__',json.dumps(framed)).replace('__ORIGINALS__',json.dumps(originals))
path=out/'RENTinMOTION_Cobalt_Experience_v10.html'
path.write_text(page,encoding='utf-8')
print('Prototype SHA256',hashlib.sha256(path.read_bytes()).hexdigest())
