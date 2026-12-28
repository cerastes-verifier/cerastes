#!/usr/bin/env python3
"""Spike 3a: every C++-mode `cerastes verify` test of the snapshot, without Silicon, under two drivers that differ only in
the C++ library directories (v1: libc++ 21; the other: libstdc++ 16 or 15).  One row per test: same or what differs.
usage: diff_run3.py <base spec> <other spec>[,<other spec>...] <out dir>  (one results-<other>.tsv per other) [--only-list FILE] [--cpp-only] [-j N]
spec: a program name in bin/ (c3-v1, c3-s16, c3-s15), with "@after" for the include-order experiment; the tree is tree3."""
import concurrent.futures, os, re, sys, time
from pathlib import Path
S = Path("/tmp/claude-1000/s/094487129815/scratchpad")
sys.path.insert(0, str(S / "tree3" / "scripts"))
import run_tests as rt
rt.ENV_SH = S / "s3" / "env3-v1.sh"
HOOK = "--cerastes_verify_selftest=silicon_timeout"
base = sys.argv[1]
others = sys.argv[2].split(',')
out = Path(sys.argv[3]); out.mkdir(parents=True, exist_ok=True)
cpp_only = False
only = None
jobs = 2
args = sys.argv[4:]
while args:
    a = args.pop(0)
    if a == "--only-list":
        only = set(Path(args.pop(0)).read_text().split())
    elif a == "--cpp-only":
        cpp_only = True
    elif a == "-j":
        jobs = int(args.pop(0))
env = rt.load_env()
INC = re.compile(r'^\s*#\s*include\s*(<(?!cerastes\.h>)[^>]+>|")', re.M)
def selected():
    sel = rt.discover(rt.default_paths())
    for f in sorted(sel.tests):
        exp = rt.read_header(f)
        if not isinstance(exp, rt.Expectation) or exp.platform not in (None, rt.HOST_PLATFORM):
            continue
        if not rt.is_verify_test(f, exp) or "c++20" not in exp.modes:
            continue
        try:
            text = f.read_text(errors="replace")
        except OSError:
            continue
        if not INC.search(text):
            continue
        if cpp_only and f.suffix != ".cpp":
            continue
        if only is not None and rt.rel(f) not in only:
            continue
        yield f, exp
def norm(s):
    s = s.replace("/usr/lib/llvm-21/include/c++/v1", "<CXXLIB>")
    s = s.replace(str(S / "vlibc-h"), "<VLIBC>").replace(str(S / "vlibc-f2"), "<VLIBC>").replace(str(S / "vlibc-g"), "<VLIBC>").replace(str(S / "tree3" / "third_party" / "vlibc"), "<VLIBC>")
    s = re.sub(r"/usr/include/(x86_64-linux-gnu/)?c\+\+/1[56]", "<CXXLIB>", s)
    return s
def run(variant, f, exp):
    e = dict(env); e["CERASTES_VERIFY"] = str(S / "bin" / variant.split("@")[0])
    if variant.endswith("@after"):
        e["CERASTES_SPIKE_ORDER"] = "1"
    vpr = out / "tmp" / variant.replace("@", "_") / (rt.rel(f) + ".c++20.vpr")
    vpr.parent.mkdir(parents=True, exist_ok=True)
    for g in (vpr, vpr.with_name(vpr.name + ".map")):
        g.unlink(missing_ok=True)
    cmd = ["nice", "-n", "19", *rt.verify_command(e, f, "c++20", vpr, [*exp.verify_options, HOOK])]
    r = rt.run_tool(cmd, e, 600)
    body = vpr.read_bytes() if vpr.exists() else b""
    mp = vpr.with_name(vpr.name + ".map")
    mapb = norm(mp.read_text(errors="replace")).encode() if mp.exists() else b""
    err = norm((r.stderr or "") + (r.error or "")).replace("/tmp/" + variant.replace("@", "_") + "/", "/tmp/V/")
    return r.returncode, norm(r.stdout or "").replace("/tmp/" + variant.replace("@", "_") + "/", "/tmp/V/"), err, body, mapb
def one(f, exp):
    t0 = time.monotonic()
    a = run(base, f, exp)
    rows = []
    for other in others:
        b = run(other, f, exp)
        what = []
        if a[0] != b[0]: what.append(f"rc {a[0]}->{b[0]}")
        if a[1] != b[1]: what.append("stdout")
        if a[2] != b[2]: what.append("stderr")
        if a[3] != b[3]: what.append("vpr")
        if a[4] != b[4]: what.append("map")
        if what:
            d = out / ("diff-" + other.replace("@", "_")) / rt.rel(f); d.parent.mkdir(parents=True, exist_ok=True)
            for tag, r in ((base.replace("@", "_"), a), (other.replace("@", "_"), b)):
                Path(str(d) + f".{tag}.err").write_text(f"rc={r[0]}\n--stdout--\n{r[1]}\n--stderr--\n{r[2]}", errors="replace")
                Path(str(d) + f".{tag}.vpr").write_bytes(r[3])
        rows.append((other, a[0], b[0], ",".join(what) or "same"))
    return rt.rel(f), exp.kind, rows, time.monotonic() - t0
done = set()
first = out / ("results-" + others[-1].replace("@", "_") + ".tsv")
if first.exists():
    done = {line.split("\t")[0] for line in first.read_text().splitlines()}
todo = [(f, e) for f, e in selected() if rt.rel(f) not in done]
todo.sort(key=lambda fe: (fe[0].suffix != ".cpp", "tests/memory" in rt.rel(fe[0]), rt.rel(fe[0])))
print(f"{len(todo)} to run ({len(done)} done), -j {jobs}", flush=True)
files = {o: open(out / ("results-" + o.replace("@", "_") + ".tsv"), "a") for o in others}
with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
    for fut in concurrent.futures.as_completed([pool.submit(one, f, e) for f, e in todo]):
        name, kind, rows, dt = fut.result()
        for other, ra, rb, what in rows:
            files[other].write(f"{name}\t{kind}\t{ra}\t{rb}\t{what}\t{dt:.1f}\n"); files[other].flush()
print("DONE", flush=True)
