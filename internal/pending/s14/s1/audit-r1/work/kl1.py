"""is d1's text (the ghost w_r taken out) accepted by the lint that Audit KL read (kl1)?"""
import sys, re, pathlib, importlib
from m1 import *
def strip(f):
    out = []
    for t, e in f.r:
        if re.match(r" *(var w_r_\d+: Bool|w_r_\d+ := (true|false))$", t): continue
        t = re.sub(r"if \(w_r_\d+ && \((perm\(.*\)) > none\)\) \{", r"if (\1 > none) {", t); out.append((t, e))
    return out
sys.path.insert(0, str(R.parent / "audit-kl/snap/scripts")); del sys.modules["lint_viper"]
K = importlib.import_module("lint_viper"); print(K.__file__)
for n in ("d1_return_behind_inner.c23", "d2_break_behind_inner.c23"):
    f = F(R / "d" / (n + ".vpr")); t, m = render(strip(f), f.head)
    p = K.lint_vpr(t, m, "x"); print(n, "kl1:", len(p), p[:2])
