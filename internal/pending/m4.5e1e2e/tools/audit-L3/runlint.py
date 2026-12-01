# usage: python3 -B runlint.py <lintdir (has scripts/lint_viper.py)> <out list> <path>...   (audit L3 scratch tool; lints each .vpr with its .map beside it via lint_file)
import sys, os, importlib.util
from pathlib import Path
from multiprocessing import Pool

lintdir, out = sys.argv[1], sys.argv[2]
paths = sys.argv[3:]

def load():
    sys.path.insert(0, str(Path(lintdir) / "scripts"))
    spec = importlib.util.spec_from_file_location("lint_viper_x", str(Path(lintdir) / "scripts" / "lint_viper.py"))
    mod = importlib.util.module_from_spec(spec)
    sys.modules["lint_viper_x"] = mod
    spec.loader.exec_module(mod)
    return mod

_mod = None
def one(f):
    global _mod
    if _mod is None:
        _mod = load()
    try:
        return f, _mod.lint_file(Path(f))
    except Exception as e:  # an exception of the lint is reported, not swallowed
        return f, [f"{f}:0: EXCEPTION {type(e).__name__}: {e}"]

if __name__ == "__main__":
    files = []
    for p in paths:
        pp = Path(p)
        if pp.is_dir():
            files += sorted(str(x) for x in pp.rglob("*.vpr") if x.is_file() and not x.name.startswith("._"))
        elif pp.is_file():
            files.append(str(pp))
    with Pool(int(os.environ.get("J", "24"))) as pool:
        res = pool.map(one, files, chunksize=8)
    n = 0
    dirty = 0
    with open(out, "w") as o:
        for f, probs in res:
            if probs:
                dirty += 1
            for x in probs:
                o.write(x.replace("\n", " ") + "\n")
                n += 1
    with open(out + ".files", "w") as o:
        for f, probs in res:
            o.write(f"{len(probs)}\t{f}\n")
    print(f"{out}: {len(files)} files, {dirty} with problems, {n} problem lines")
