"""Derive studio artwork candidate from verified v1.3, no native modifications."""
from pathlib import Path
import importlib.util, hashlib, json
HERE=Path(__file__).resolve().parent
spec=importlib.util.spec_from_file_location('v13',HERE.parent/'d1-cobalt-catalogue-v13'/'build.py')
base=importlib.util.module_from_spec(spec);spec.loader.exec_module(base)
out=base.out
def make(source):
    page=source.read_text(encoding='utf-8')
    marker='\nrender();\n</script>'
    assert page.count(marker)==1
    page=page.replace(marker,'\n'+(HERE/'art.js').read_text()+'\nrender();\n</script>').replace('</style><body>',(HERE/'art.css').read_text()+'</style><body>',1)
    path=out/source.name.replace('v13','v14')
    path.write_text(page,encoding='utf-8')
    return path
path=make(base.path);original_path=make(base.original_path)
assert 'data:image/jpeg;base64,' not in original_path.read_text()
(out/'studio-assets.json').write_text(json.dumps({'prototype_sha256':hashlib.sha256(path.read_bytes()).hexdigest(),'original_only_sha256':hashlib.sha256(original_path.read_bytes()).hexdigest(),'art_js_sha256':hashlib.sha256((HERE/'art.js').read_bytes()).hexdigest(),'art_css_sha256':hashlib.sha256((HERE/'art.css').read_bytes()).hexdigest()},indent=2)+'\n')
