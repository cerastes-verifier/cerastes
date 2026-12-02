import sys, importlib.util, re
lintdir, vpr, method, var, hi = sys.argv[1:6]
extra = sys.argv[6:]
spec = importlib.util.spec_from_file_location("lv", f"{lintdir}/scripts/lint_viper.py")
L = importlib.util.module_from_spec(spec); sys.modules["lv"] = L; spec.loader.exec_module(L)
text = open(vpr).read(); mp = open(vpr + ".map").read() if __import__("os").path.exists(vpr + ".map") else None
lines = text.split("\n")
start = next(i for i, l in enumerate(lines) if l.startswith(f"method {method}("))
end = next((i for i in range(start + 1, len(lines)) if lines[i].startswith("method ")), len(lines))
n = 0
for i in range(start, end):
    l = lines[i]
    if l.startswith("  assert forall") and f"block_of({var})" in l and "==> acc(" not in l:
        l2 = l.replace(f"(offset_of({var}) <= k) && (k < (offset_of({var}) + 2))", f"(0 <= k) && (k < {hi})")
        assert l2 != l, l
        lines[i] = l2; n += 1
print("rows rewritten:", n)
for p in L.lint_vpr("\n".join(lines), mp, "t.vpr", "t.vpr.map" if mp else None):
    if "decreases" in p: continue
    print(p[:300])
