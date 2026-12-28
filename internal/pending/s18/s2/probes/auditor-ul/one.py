import importlib.util, sys
from pathlib import Path
def load(name, path):
    sys.path.insert(0, str(Path(path).parent)); spec = importlib.util.spec_from_file_location(name, path); m = importlib.util.module_from_spec(spec); sys.modules[name] = m; spec.loader.exec_module(m); return m
lv = load("lv", sys.argv[1])
for f in sys.argv[2:]:
    p = lv.lint_vpr(Path(f).read_text(), Path(f + ".map").read_text(), "t.vpr", "t.vpr.map")
    print(f.split("/")[-1], len(p)); [print("   ", x[:420]) for x in p[:8]]
