#!/usr/bin/env python3
# probe.py <spec> : a spec is a preamble, a line `---`, then one type per line (`T`), or `v: expr` for a value.
# Prints the values the compilers give (g++-16, g++-15, clang over libstdc++ 16; clang over libc++), where they differ,
# and what the audited driver (and the base) says of `static_assert` and of a function that returns the value.
import subprocess, sys, os, re, concurrent.futures as cf
S = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3"
spec = sys.argv[1]
drv = os.environ.get("DRV", S + "/frozen/xs1/cerastes")
base = S + "/frozen/base/cerastes"
libs = os.environ.get("LIBS", "libstdc++ libc++").split()
out = os.path.splitext(spec)[0] + ".d"
os.makedirs(out, exist_ok=True)
txt = open(spec).read()
pre, rows = txt.split("\n---\n", 1)
rows = [r.strip() for r in rows.splitlines() if r.strip() and not r.strip().startswith("//")]
def exprs(r):
    if r.startswith("v:"):
        e = r[2:].strip()
        return [("(long long)(" + e + ")")]
    return ["(long long)sizeof(" + r + ")", "(long long)alignof(" + r + ")"]
items = []  # (row index, expr)
for i, r in enumerate(rows):
    for e in exprs(r):
        items.append((i, e))
pr = pre + "\n#include <cstdio>\nint main(){\n" + "".join('  std::printf("%%lld\\n", %s);\n' % e for _, e in items) + "}\n"
open(out + "/print.cpp", "w").write(pr.replace("#include <cerastes.h>", ""))
comps = {
 "g++-16 O0": (["g++-16", "-std=c++20", "-O0"], "libstdc++"),
 "g++-16 O2": (["g++-16", "-std=c++20", "-O2"], "libstdc++"),
 "g++-15 O0": (["g++-15", "-std=c++20", "-O0"], "libstdc++15"),
 "clang O0": (["clang++-21", "-std=c++20", "-O0"], "libstdc++"),
 "clang lib15 O0": (["clang++-21", "-std=c++20", "--gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/15", "-O0"], "libstdc++15"),
 "clang O2": (["clang++-21", "-std=c++20", "-O2"], "libstdc++"),
 "clang libc++ O0": (["clang++-21", "-std=c++20", "-stdlib=libc++", "-O0"], "libc++"),
 "clang libc++ O2": (["clang++-21", "-std=c++20", "-stdlib=libc++", "-O2"], "libc++"),
}
def run_comp(name):
    cmd, lib = comps[name]
    exe = out + "/print." + re.sub(r"[^a-z0-9]", "_", name.lower())
    p = subprocess.run(cmd + ["-w", out + "/print.cpp", "-o", exe], capture_output=True, text=True)
    if p.returncode != 0:
        return name, None, p.stderr
    q = subprocess.run([exe], capture_output=True, text=True)
    return name, q.stdout.split(), ""
vals = {}
with cf.ThreadPoolExecutor(8) as ex:
    for name, v, err in ex.map(run_comp, comps):
        if v is None:
            print("COMPILE ERROR", name); print("\n".join(l for l in err.splitlines() if "error" in l)[:3000])
        vals[name] = v
def by_lib(lib):
    return [n for n in comps if comps[n][1] == lib and vals[n] is not None]
for lib in ("libstdc++", "libstdc++15", "libc++"):
    ns = by_lib(lib)
    for k, (i, e) in enumerate(items):
        vs = {n: vals[n][k] for n in ns}
        if len(set(vs.values())) > 1:
            print("COMPILERS DIFFER over", lib, ":", e, vs)
ns15 = by_lib("libstdc++15"); ns16 = by_lib("libstdc++")
if ns15 and ns16:
    for k, (i, e) in enumerate(items):
        if vals[ns15[0]][k] != vals[ns16[0]][k]:
            print("15 vs 16:", e, vals[ns15[0]][k], vals[ns16[0]][k])
if os.environ.get("COMPILERS_ONLY"): sys.exit(0)
def hook(d, lib, f):
    p = subprocess.run([d, "verify", "--stdlib=" + lib, "--cerastes_verify_selftest=silicon_timeout", f], capture_output=True, text=True)
    return p.stdout + p.stderr
def errs(text, f):
    r = {}
    for m in re.finditer(r'"%s", line (\d+): (error[^\n]*)' % re.escape(f), text):
        r.setdefault(int(m.group(1)), m.group(2))
    return r
for lib in libs:
    ref = {"libstdc++": "clang O0", "libstdc++-16": "clang O0", "libstdc++-15": "clang lib15 O0"}.get(lib, "clang libc++ O0")
    if vals.get(ref) is None:
        print("no reference for", lib); continue
    npre = pre.count("\n") + 1
    fa = out + "/assert_%s.cpp" % lib.replace("+", "x")
    open(fa, "w").write(pre + "\n" + "".join("static_assert(%s == %s, \"\");\n" % (e, vals[ref][k]) for k, (i, e) in enumerate(items)))
    fc = out + "/code_%s.cpp" % lib.replace("+", "x")
    open(fc, "w").write(pre + "\n" + "".join("long long f%d() CERASTES_ENSURES(r, r == %s) { return %s; }\n" % (k, vals[ref][k], e) for k, (i, e) in enumerate(items)))
    with cf.ThreadPoolExecutor(3) as ex:
        ta, tc, tb = ex.map(lambda a: hook(*a), [(drv, lib, fa), (drv, lib, fc), (base, lib, fc)])
    ea = errs(ta, fa); ec = errs(tc, fc); eb = errs(tb, fc)
    other = [l for l in (ta + tc + tb).splitlines() if "error" in l and fa not in l and fc not in l and "Silicon did not finish" not in l]
    fe = [l for l in (tc + tb).splitlines() if "error #" in l and "#cerastes" not in l]
    if fe: print("   FRONT-END ERRORS IN THE CODE FILE (refusals not shown):", fe[0][:300])
    print("== %s (reference %s): %d items; assert file: %s; code file: %s; base: %s" % (lib, ref, len(items),
          "NOT REFUSED" if "Silicon did not finish" in ta else "errors", "NOT REFUSED" if "Silicon did not finish" in tc else "errors",
          "NOT REFUSED" if "Silicon did not finish" in tb else "errors"))
    for ln in sorted(ec):
        if ln <= npre: print("   PREAMBLE line %d REFUSED: %s | %s" % (ln, pre.splitlines()[ln-1][:90], ec[ln][:110]))
    for l in other[:6]:
        print("   other:", l[:300])
    for k, (i, e) in enumerate(items):
        la = npre + 1 + k
        a = ea.get(la); c = ec.get(la); b = eb.get(la)
        def short(x):
            if x is None: return "ok"
            m = re.search(r"#([a-z_\-]+)", x)
            if "static assertion failed" in x or "#1574" in x: return "ASSERT-FAILS"
            return (m.group(1) if m else x[:60])
        flag = ""
        if a is not None and c is None: flag = "  <<<< FRONT END DIFFERS AND CODE ACCEPTED" if short(a) == "ASSERT-FAILS" else "  (assert refused, code accepted)"
        if os.environ.get("ALL") or a is not None or c is not None:
            print("  %-70s = %-4s assert:%s code:%s base:%s%s" % (e[11:], vals[ref][k], short(a), short(c), short(b), flag))
    if os.environ.get("RAW"):
        print(ta[-3000:]); print(tc[-3000:])
