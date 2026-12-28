import sys, collections, multiprocessing
sys.path.insert(0, sys.argv[1])
import lint_mutate as lm, lint_viper as lv
from pathlib import Path
f = sys.argv[2]
text = Path(f).read_text(); mt = Path(f + ".map").read_text(); lines = text.split("\n")
def problems(t, m):
    return collections.Counter(lv.lint_vpr(t, m, "t.vpr", "t.vpr.map"))
base = problems(text, mt)
muts = lm.generate(lines, frozenset(c for c in lm.FQ_CLASSES if c.startswith("fq-block")), "contracts", mt)
def one(i):
    t2, m2 = lm.apply(lines, mt, muts[i])
    if not (problems(t2, m2) - base):
        m = muts[i]
        print("CLEAN", (m.cls, m.line, m.desc), flush=True)
        return 1
    return 0
print("start", len(muts), flush=True)
with multiprocessing.get_context("fork").Pool(10) as pool:
    n = sum(pool.imap_unordered(one, range(len(muts)), chunksize=1))
print("mutants", len(muts), "clean", n, flush=True)
