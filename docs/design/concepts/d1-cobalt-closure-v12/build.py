"""Derive the D1 closure candidate without altering verified v1.1 sources."""
from pathlib import Path
import importlib.util, os, hashlib
HERE=Path(__file__).resolve().parent
spec=importlib.util.spec_from_file_location('v11_build', HERE.parent/'d1-cobalt-experience-v11'/'build.py')
base=importlib.util.module_from_spec(spec)
spec.loader.exec_module(base)
out=base.out
page=base.path.read_text(encoding='utf-8')
old='const get=id=>vehicles.find(v=>v.id===id), photo=v=>photos[v.id], img=v=>'
start=page.index(old)
end=page.index('\nfunction notify',start)
page=page[:start]+old+'closureImage(v);'+page[end:]
marker='\nrender();\n</script>'
assert page.count(marker)==1
page=page.replace(marker,'\n'+(HERE/'closure.js').read_text(encoding='utf-8')+marker)
page=page.replace('</style><body>',(HERE/'closure.css').read_text(encoding='utf-8')+'</style><body>',1)
page=page.replace('COBALT / v1.1','COBALT / v1.2 STATE REVIEW')
path=out/'RENTinMOTION_Cobalt_Closure_v12.html'
path.write_text(page,encoding='utf-8')
print('Closure prototype SHA256',hashlib.sha256(path.read_bytes()).hexdigest())
