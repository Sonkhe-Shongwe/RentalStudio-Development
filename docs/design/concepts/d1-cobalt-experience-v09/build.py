"""Build a self-contained, offline fictional design prototype from existing repository assets."""
from pathlib import Path
import importlib.util,json,os,hashlib
HERE=Path(__file__).resolve().parent
spec=importlib.util.spec_from_file_location('prior',HERE.parent/'d1-cobalt-v07'/'generate.py')
prior=importlib.util.module_from_spec(spec)
spec.loader.exec_module(prior)
a=prior.assets()
vehicles=[dict(id=v[1],name=v[2]+' '+v[3],rate=float(v[4]),rented=v[5]=='1') for v in prior.fleet_data()]
assert len(vehicles)==6 and sum(x['rented'] for x in vehicles)==1
out=Path(os.environ.get('VISUAL_OUT','/tmp/rim-cobalt-experience'))
out.mkdir(parents=True,exist_ok=True)
page=(HERE/'prototype.html').read_text(encoding='utf-8').replace('__LOGO__',a['logo']).replace('__VEHICLES__',json.dumps(vehicles)).replace('__PHOTOS__',json.dumps({v['id']:a[v['id']] for v in vehicles}))
path=out/'RENTinMOTION_Cobalt_Experience_v09.html'
path.write_text(page,encoding='utf-8')
print('Prototype SHA256',hashlib.sha256(path.read_bytes()).hexdigest())
