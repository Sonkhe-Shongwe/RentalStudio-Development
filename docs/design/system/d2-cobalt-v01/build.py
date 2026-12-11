"""Derive the approved v1.8 browser reference without modifying historical source."""
from pathlib import Path
import importlib.util, hashlib
HERE=Path(__file__).resolve().parent
root=HERE.parents[1]
spec=importlib.util.spec_from_file_location('v18',root/'concepts/d1-cobalt-photo-v18/build.py')
base=importlib.util.module_from_spec(spec);spec.loader.exec_module(base)
out=base.out
page=base.path.read_text(encoding='utf-8')
css=(HERE/'system.css').read_text(encoding='utf-8')
assert hashlib.sha256(css.encode()).hexdigest()=='7a1584b00df8be2dda4a63e37b64f1e345e1ef786d6902e79c314212eb81f72c'
assert page.count('</style>')==1
assert 'COBALT / v1.8 PHOTO CATALOGUE' in page
page=page.replace('</style>',css+'\n</style>').replace('COBALT / v1.8 PHOTO CATALOGUE','COBALT / D2 SYSTEM v0.1')
path=out/'RENTinMOTION_Cobalt_D2_v01.html'
path.write_text(page,encoding='utf-8')
