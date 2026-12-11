"""Extend the verified D2 v0.1 source with compact inspector and keyboard refinements."""
from pathlib import Path
import importlib.util, hashlib
HERE=Path(__file__).resolve().parent
spec=importlib.util.spec_from_file_location('v01',HERE.parent/'d2-cobalt-v01'/'build.py')
base=importlib.util.module_from_spec(spec);spec.loader.exec_module(base)
out=base.out
page=base.path.read_text(encoding='utf-8')
css=(HERE/'refine.css').read_text(encoding='utf-8')
js=(HERE/'refine.js').read_text(encoding='utf-8')
assert hashlib.sha256(css.encode()).hexdigest()=='41e0149500ab3aa11460540a26b87a7b0754f496d8836d3d99fe5fd5a2ca4395'
assert hashlib.sha256(js.encode()).hexdigest()=='d487ed609e1ca480750214e28fc393e168115a89c6dd4f29e95a4616981febea'
assert page.count('</style>')==1 and 'COBALT / D2 SYSTEM v0.1' in page
page=page.replace('</style>',css+'\n</style>').replace('COBALT / D2 SYSTEM v0.1','COBALT / D2 SYSTEM v0.2')
i=page.rfind('</script>');assert i>0
page=page[:i]+js+'\n'+page[i:]
path=out/'RENTinMOTION_Cobalt_D2_v02.html'
path.write_text(page,encoding='utf-8')
