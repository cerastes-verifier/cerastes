#!/usr/bin/env python3
"""Step 4: for each name of list.json, the line form per reader, true in every default build and false with the switch.
list.json = [{"name":..,"values":[..extra -D values],"readers":[..]}]; writes forms.json."""
import json, concurrent.futures as cf, subprocess, sys, re
from common import *
import stdlib_values as sv, run_tests as rt
env = rt.load_env(); env["LC_ALL"]="C"
FELIB = {l.label: l for l in sv.make_libraries(env)}
DEFS = '#define S_(x) #x\n#define S(x) S_(x)\n'
PRE_MIN = "#include <cstddef>\n" + DEFS
PRE_ALL = STDTU + DEFS
MODES = [["-O0"],["-O2"],["-std=gnu++20"],["-std=c++23"]]
L = json.loads((OUT/"list.json").read_text())
def fam(reader): return "libc++" if "libc++" in reader else "libstdc++"
mins = {r: preprocess(READERS[r][1], [], "#include <cstddef>\n")["macros"] for r in READERS}
alls = {r: preprocess(READERS[r][1], [], STDTU)["macros"] for r in READERS}
def form(reader, n):
    d = alls[reader].get(n)
    if d is None:
        return "spelled", 'static_assert(__builtin_strcmp(S(%s), "%s") == 0, "cerastes-line");' % (n, n)
    if d == "" or not re.fullmatch(r"[\w\s()<>+\-*]+", d) or d.startswith("__attribute"):
        return "nonempty" if d else "empty", 'static_assert(sizeof(S(%s)) %s 1, "cerastes-line");' % (n, ">" if d else "==")
    return "value", 'static_assert((%s) == (%s), "cerastes-line");' % (n, d)
def check(cmd, flags, src):
    p = run(cmd+flags+["-fsyntax-only"], src)
    return p.returncode == 0, ("cerastes-line" in p.stderr), p.stderr
def one(item):
    e, reader = item
    n = e["name"]; _, cmd = READERS[reader]
    kind, line = form(reader, n)
    rec = {"name": n, "reader": reader, "form": kind, "default": alls[reader].get(n), "default_min": mins[reader].get(n), "line": line}
    pre = PRE_MIN if alls[reader].get(n) == mins[reader].get(n) else PRE_ALL
    rec["pre"] = "cstddef" if pre == PRE_MIN else "all-headers"
    rec["default_bad"] = [" ".join(m) for m in MODES if not check(cmd, m, pre + line + "\n")[0]]
    res = {}
    for f in e["flags"].get(reader, []):
        ok, mine, _ = check(cmd, f, pre + line + "\n")
        res[" ".join(f)] = "PASSES" if ok else "line" if mine else "other-error"
    rec["switch"] = res
    return rec
items = [(e, r) for e in L for r in READERS if fam(r) in e["families"]]
with cf.ThreadPoolExecutor(10) as pool:
    out = list(pool.map(one, items))
def fe(lib, src):
    import tempfile, shutil
    d = Path(tempfile.mkdtemp(dir=OUT/"tmp")); (d/"t.cpp").write_text(src)
    p = subprocess.run([env["CERASTES_FE"], *FELIB[lib].front, "t.cpp"], capture_output=True, text=True, env=env, cwd=str(d))
    shutil.rmtree(d, ignore_errors=True)
    return p.returncode == 0, "cerastes-line" in p.stdout + p.stderr, p.stdout + p.stderr
def fe_one(rec):
    lib = READERS[rec["reader"]][0]
    pre = PRE_MIN if rec["pre"] == "cstddef" else PRE_ALL
    ok, mine, txt = fe(lib, pre + rec["line"] + "\n")
    rec["fe_default"] = "ok" if ok else "line" if mine else "other-error: " + txt[:150]
    res = {}
    for k in rec["switch"]:
        name_val = k.split()[0]
        if name_val.startswith("-D"):
            body = name_val[2:].split("=", 1)
            src = "#define %s %s\n" % (body[0], body[1] if len(body) > 1 else "1") + pre + rec["line"] + "\n"
        else:
            src = "#undef %s\n" % name_val[2:] + pre + rec["line"] + "\n"
        ok, mine, txt = fe(lib, src)
        res[k] = "PASSES" if ok else "line" if mine else "other-error"
    rec["fe_switch_in_source"] = res
    return rec
(OUT/"tmp").mkdir(exist_ok=True)
with cf.ThreadPoolExecutor(10) as pool:
    out = list(pool.map(fe_one, out))
(OUT/"forms.json").write_text(json.dumps(out))
print("done", len(out))
