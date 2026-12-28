#!/usr/bin/env python3
"""Step 0: every C++-mode `cerastes verify` test with an include (or with none, --none), without the prover
(--cerastes_verify_selftest=silicon_timeout), under several scratch drivers: exit status, diagnostics (library,
vlibc and include paths normalized), Viper and map compared with the first driver's.  After the planning's
diff_run3.py, re-pointed; paths under build/cxx-library/s1.
usage: diff_run4.py <base> <other>[,<other>...] <out dir> [--only-list FILE] [--none] [-j N]"""
import concurrent.futures, os, re, sys, time
from pathlib import Path

sys.dont_write_bytecode = True
W = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library")
S = W / "build/cxx-library/s1"
A = S / "il-analyst"
TREE = A / "tree"
sys.path.insert(0, str(TREE / "scripts"))
import run_tests as rt

HOOK = "--cerastes_verify_selftest=silicon_timeout"
base = sys.argv[1]
others = sys.argv[2].split(",")
out = Path(sys.argv[3]).resolve()
out.mkdir(parents=True, exist_ok=True)
only = None
want_none = False
jobs = 8
args = sys.argv[4:]
while args:
    a = args.pop(0)
    if a == "--only-list":
        only = set(Path(args.pop(0)).read_text().split())
    elif a == "--none":
        want_none = True
    elif a == "-j":
        jobs = int(args.pop(0))

envs = {}
for v in [base, *others]:
    rt.ENV_SH = A / "env" / f"{v}.sh" if v != "wbuild" else W / "build/env.sh"
    envs[v] = rt.load_env()
    if v == "wbuild":
        envs[v]["CERASTES_VERIFY"] = str(W / "build/cerastes")

INC = re.compile(r'^\s*#\s*include\s*(<(?!cerastes\.h>)[^>]+>|")', re.M)
OTHER = re.compile(r'__has_include|__has_include_next|%:\s*include|#\s*include\s+[A-Za-z_]|^\s*/\*.*?\*/\s*#\s*include|^\s*import\b|#\s*include_next|#\s*embed|#\s*include\s*\\\s*$', re.M)


def selected():
    sel = rt.discover(rt.default_paths())
    for f in sorted(sel.tests):
        exp = rt.read_header(f)
        if not isinstance(exp, rt.Expectation) or exp.platform not in (None, rt.HOST_PLATFORM):
            continue
        if not rt.is_verify_test(f, exp) or "c++20" not in exp.modes:
            continue
        text = f.read_text(errors="replace")
        has = bool(INC.search(text) or OTHER.search(text))
        if has == want_none:
            continue
        if only is not None and rt.rel(f) not in only:
            continue
        yield f, exp


NORM = [
    (str(S / "vlibc-exact"), "<VLIBC>"),
    (str(S / "base-tree/third_party/vlibc"), "<VLIBC>"),
    (str(W / "third_party/vlibc"), "<VLIBC>"),
    (str(S / "base-tree/include"), "<INC>"),
    (str(W / "include"), "<INC>"),
    ("/usr/lib/llvm-21/include/c++/v1", "<CXXLIB>"),
]
RE16 = re.compile(r"/usr/include/(x86_64-linux-gnu/)?c\+\+/1[56]")


def norm(s):
    for a, b in NORM:
        s = s.replace(a, b)
    return RE16.sub("<CXXLIB>", s)


def run(variant, f, exp):
    e = envs[variant]
    vpr = out / "tmp" / variant / (rt.rel(f) + ".c++20.vpr")
    vpr.parent.mkdir(parents=True, exist_ok=True)
    for g in (vpr, vpr.with_name(vpr.name + ".map")):
        g.unlink(missing_ok=True)
    cmd = ["nice", "-n", "19", *rt.verify_command(e, f, "c++20", vpr, [*exp.verify_options, HOOK])]
    r = rt.run_tool(cmd, e, 600)
    body = vpr.read_bytes() if vpr.exists() else b""
    mp = vpr.with_name(vpr.name + ".map")
    mapb = mp.read_text(errors="replace") if mp.exists() else ""
    mapb = norm(mapb.replace("/tmp/" + variant + "/", "/tmp/V/")).encode()
    vprs = body
    if body:
        vprs = norm(body.decode(errors="replace")).encode()
    sub = lambda s: norm(s.replace("/tmp/" + variant + "/", "/tmp/V/"))
    err = sub((r.stderr or "") + (r.error or ""))
    return r.returncode, sub(r.stdout or ""), err, vprs, mapb


def one(f, exp):
    t0 = time.monotonic()
    a = run(base, f, exp)
    rows = []
    kept = {}
    for other in others:
        b = run(other, f, exp)
        what = []
        if a[0] != b[0]:
            what.append(f"rc {a[0]}->{b[0]}")
        for i, n in ((1, "stdout"), (2, "stderr"), (3, "vpr"), (4, "map")):
            if a[i] != b[i]:
                what.append(n)
        if what:
            d = out / ("diff-" + other) / rt.rel(f)
            d.parent.mkdir(parents=True, exist_ok=True)
            for tag, r in ((base, a), (other, b)):
                Path(str(d) + f".{tag}.err").write_text(f"rc={r[0]}\n--stdout--\n{r[1]}\n--stderr--\n{r[2]}", errors="replace")
                Path(str(d) + f".{tag}.vpr").write_bytes(r[3])
        rows.append((other, a[0], b[0], ",".join(what) or "same"))
    # leave no .vpr of an identical row behind (the whole corpus would be large)
    for v in [base, *others]:
        vpr = out / "tmp" / v / (rt.rel(f) + ".c++20.vpr")
        for g in (vpr, vpr.with_name(vpr.name + ".map")):
            g.unlink(missing_ok=True)
    return rt.rel(f), exp.kind, rows, time.monotonic() - t0


first = out / f"results-{others[-1]}.tsv"
done = set()
if first.exists():
    done = {line.split("\t")[0] for line in first.read_text().splitlines()}
todo = [(f, e) for f, e in selected() if rt.rel(f) not in done]
todo.sort(key=lambda fe: (fe[0].suffix != ".cpp", "tests/memory" in rt.rel(fe[0]), rt.rel(fe[0])))
print(f"{len(todo)} to run ({len(done)} done), -j {jobs}", flush=True)
files = {o: open(out / f"results-{o}.tsv", "a") for o in others}
n = 0
with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
    for fut in concurrent.futures.as_completed([pool.submit(one, f, e) for f, e in todo]):
        name, kind, rows, dt = fut.result()
        for other, ra, rb, what in rows:
            files[other].write(f"{name}\t{kind}\t{ra}\t{rb}\t{what}\t{dt:.1f}\n")
            files[other].flush()
        n += 1
        if n % 500 == 0:
            print(n, time.strftime("%T"), flush=True)
print("DONE", n, flush=True)
