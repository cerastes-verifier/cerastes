"""harness: load a lint (snap or base) in this process; lint(text, map) -> problems of the per-file rules (no token-level check unless asked)"""
import importlib.util, sys, os, re, pathlib
A = pathlib.Path(__file__).resolve().parent.parent
S = A.parent
def load(which):
    d = A / which / "scripts"
    sys.path.insert(0, str(d))
    for m in ("lint_viper", "run_tests", "token_check"):
        sys.modules.pop(m, None)
    spec = importlib.util.spec_from_file_location("lint_viper", d / "lint_viper.py")
    mod = importlib.util.module_from_spec(spec); sys.modules["lint_viper"] = mod
    spec.loader.exec_module(mod)
    sys.path.pop(0)
    return mod
def files():
    out = []
    for p in sorted((A/"snap/scripts/testdata/part_k").glob("*.vpr")): out.append(p)
    for d in ("lint-owner-b/kfinal",):
        for p in sorted((S/d).glob("*.vpr")): out.append(p)
    return out
def words(L, t): return any(L.KEPT_WORD_RE.search(c.split("//")[0]) for c in t.split("\n"))
