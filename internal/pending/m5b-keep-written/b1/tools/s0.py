#!/usr/bin/env python3
"""Step 0 runs of one build, each from its own checkout (cwd). No Silicon: every verify run gets the driver's
`silicon_timeout` hook, so an accepted program ends with exit status 3.

    s0.py vpr <out>                      every verified and `error` test through regen_vpr.py, with exit status, stdout, stderr kept
    s0.py listing <fe-wrapper> <out>     the walker listing of every .c/.cpp under tests/ and doc/ in every mode of its header
    s0.py probes <bin-dir> <out> <dir>.. every .c/.cpp below the dirs: verify (hook) and walker listing
    s0.py wrong <bin-dir> <out>          the 62 programs of wrong-programs.md: exit status and diagnostics
    s0.py readings <probe-bin-dir> <fe-or-driver-dir> <out>   the two readings of every test (and doc file) in every mode
<bin-dir> holds `cerastes` and `cerastes-fe.sh`.  JOBS (default 8) sets the pool."""
import concurrent.futures
import os
import re
import signal
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path.cwd() / "scripts"))
import regen_vpr  # noqa: E402
import run_tests as rt  # noqa: E402

JOBS = int(os.environ.get("JOBS", "8"))
HOOK = "--cerastes_verify_selftest=silicon_timeout"
W = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written")
P = W / "internal/pending/m5b-keep-written"


def capture(cmd, env=None, timeout=600, cwd=None):
    p = subprocess.Popen(cmd, cwd=cwd or rt.ROOT, env=env, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True,
                         errors="replace", start_new_session=True)
    try:
        so, se = p.communicate(timeout=timeout)
        return p.returncode, so, se
    except subprocess.TimeoutExpired:
        os.killpg(p.pid, signal.SIGKILL)
        so, se = p.communicate()
        return "TIMEOUT", so, se


def write(path, cmd, rc, so, se):
    path.write_text(f"# {' '.join(map(str, cmd))}\n# exit {rc}\n{so}\n---stderr---\n{se}")


def pool(fn, items):
    with concurrent.futures.ThreadPoolExecutor(JOBS) as ex:
        return list(ex.map(fn, items))


def count(codes):
    return {str(c): sum(1 for d in codes if str(d) == str(c)) for c in set(map(str, codes))}


def name_of(path, mode):
    return f"{str(path).replace('/', '__')}.{mode}.txt"


def do_vpr(out):
    out = Path(out).resolve()
    errdir = out.parent / (out.name + "-err")
    errdir.mkdir(parents=True, exist_ok=False)
    real = rt.run_tool

    def run_tool(cmd, env, timeout, *a, **k):
        run = real(cmd, env, timeout, *a, **k)
        keep = next(c for c in cmd if str(c).startswith("--keep-vpr="))
        stem = Path(str(keep).split("=", 1)[1]).name
        rel = os.path.relpath(Path(rt.ROOT, str(keep).split("=", 1)[1]).resolve(), out)
        (errdir / (rel.replace("/", "__")[:-len(".vpr")] + ".txt")).write_text(
            f"# {' '.join(map(str, cmd))}\n# exit {run.returncode}\n{run.stdout}\n---stderr---\n{run.stderr}")
        del stem
        return run
    rt.run_tool = run_tool
    return regen_vpr.main(["--out", str(out), "--cerastes", os.environ["S0_CERASTES"], "-j", str(JOBS)])


def test_runs():
    """(path relative to the root, mode, expectation or None) of every .c/.cpp under tests/ and doc/."""
    files = sorted(p for d in ("tests", "doc") for e in ("*.c", "*.cpp") for p in Path(d).rglob(e))
    runs = []
    for f in files:
        exp = rt.read_header(f.resolve())
        if isinstance(exp, rt.Expectation) and exp.modes:
            runs += [(f, m, exp) for m in exp.modes]
        else:
            runs.append((f, "c23" if f.suffix == ".c" else "c++20", None))
    return runs


def do_listing(fe, out):
    out = Path(out)
    out.mkdir(parents=True, exist_ok=False)

    def one(run):
        f, mode, _exp = run
        cmd = [fe, rt.MODE_OPTIONS[mode], "--sys_include=third_party/vlibc/include", "--cerastes_walk", str(f)]
        rc, so, se = capture(cmd)
        write(out / name_of(f, mode), cmd, rc, so, se)
        return rc
    runs = test_runs()
    print(len(runs), "runs", count(pool(one, runs)))
    return 0


def probe_modes(f):
    exp = rt.read_header(f)
    if isinstance(exp, rt.Expectation) and exp.modes:
        return [(m, list(exp.verify_options)) for m in exp.modes]
    return [("c23" if f.suffix == ".c" else "c++20", [])]


def do_probes(bin_dir, out, dirs):
    out = Path(out)
    out.mkdir(parents=True, exist_ok=False)
    files = sorted(p.resolve() for d in dirs for e in ("*.c", "*.cpp") for p in Path(d).rglob(e))
    runs = [(f, m, o) for f in files for m, o in probe_modes(f)]

    def one(run):
        f, mode, opts = run
        stem = name_of(os.path.relpath(f, W / "internal/pending"), mode)
        v = [f"{bin_dir}/cerastes", "verify", str(f), rt.VERIFY_STD_OPTIONS[mode], *opts, HOOK]
        env = dict(os.environ)
        rc, so, se = capture(v, env=env, timeout=300)
        write(out / ("v__" + stem), v, rc, so, se)
        w = [f"{bin_dir}/cerastes-fe.sh", rt.MODE_OPTIONS[mode], "--sys_include=third_party/vlibc/include",
             "--cerastes_walk", str(f)]
        rc2, so2, se2 = capture(w, timeout=300)
        write(out / ("w__" + stem), w, rc2, so2, se2)
        return rc
    print(len(files), "files", len(runs), "runs", count(pool(one, runs)))
    return 0


ROW = re.compile(r"^\| (\d+) \| (\S+) \| `([^`]+)` \| (C\+\+20|C\d+) \|")


def do_wrong(bin_dir, out):
    out = Path(out)
    out.mkdir(parents=True, exist_ok=False)
    rows = []
    for line in (P / "wrong-programs.md").read_text().splitlines():
        m = ROW.match(line)
        if m:
            rows.append((int(m.group(1)), m.group(2), P / "planning/wrong" / m.group(3), m.group(4)))
    assert [r[0] for r in rows] == list(range(1, 63)), f"rows parsed: {len(rows)}"

    def one(row):
        n, name, f, mode = row
        std = {"C++20": "c++20", "C23": "c23"}[mode]
        assert f.is_file(), f
        cmd = [f"{bin_dir}/cerastes", "verify", str(f), rt.VERIFY_STD_OPTIONS[std], HOOK]
        rc, so, se = capture(cmd, timeout=300)
        write(out / f"{n:02d}__{name.replace('/', '_')}.txt", cmd, rc, so, se)
        return rc
    print(len(rows), "rows", count(pool(one, rows)))
    return 0


def do_readings(probe_dir, raw_dir, out):
    out = Path(out)
    out.mkdir(parents=True, exist_ok=False)
    runs = []
    for f, mode, exp in test_runs():
        runs.append((f, mode, list(exp.verify_options) if exp else []))
    env = dict(os.environ, CERASTES_PROBE_READINGS="1", CERASTES_PROBE_NOSILICON="1")

    def one(run):
        f, mode, opts = run
        std = rt.VERIFY_STD_OPTIONS.get(mode) or ("--std=c23" if f.suffix == ".c" else "--std=c++20")
        cmd = [f"{probe_dir}/cerastes", "verify", str(f), std, *opts]
        rc, so, se = capture(cmd, env=env, timeout=300)
        write(out / ("result__" + name_of(f, mode)), cmd, rc, so, se)
        lines = so.split("\n")
        if "PROBE-ARGS-END" not in lines:
            return "noargs"
        args = lines[lines.index("PROBE-ARGS") + 1:lines.index("PROBE-ARGS-END")]
        head = lines[lines.index("PROBE-ARGS-END") + 1]
        for reading in ("annotated", "erased"):
            c = [f"{raw_dir}/cerastes", "--cerastes_preprocess", reading, *args]
            r2, s2, e2 = capture(c, timeout=300)
            write(out / (reading + "__" + name_of(f, mode)), c, r2, s2, e2)
        return head
    print(len(runs), "runs", count(pool(one, runs)))
    return 0


def do_readings_raw(base_out, raw_dir, probe_dir, out):
    """The tip's two readings: the arguments of the base run with the checkout's paths replaced.  Equal outputs make an equal
    comparison, so the probe driver runs only where the base run gave no arguments."""
    base_out, out = Path(base_out), Path(out)
    out.mkdir(parents=True, exist_ok=False)
    here = str(Path.cwd())
    subs = [(str(W / "build/m5b-keep-written/b1/base-wt"), here), (str(W / "third_party"), here + "/third_party")]
    env = dict(os.environ, CERASTES_PROBE_READINGS="1")

    def one(p):
        stem = p.name[len("result__"):]
        lines = p.read_text().split("\n")
        if "PROBE-ARGS-END" not in lines:
            f, mode = stem[:-len(".txt")].rsplit(".", 1)
            f = f.replace("__", "/")
            opts = lines[0].split()[1:]
            i = opts.index("verify")
            cmd = [f"{probe_dir}/cerastes", *opts[i:]]
            rc, so, se = capture(cmd, env=env, timeout=300)
            write(out / p.name, cmd, rc, so, se)
            return "noargs"
        args = lines[lines.index("PROBE-ARGS") + 1:lines.index("PROBE-ARGS-END")]
        for a, b in subs:
            args = [x.replace(a, b) for x in args]
        for reading in ("annotated", "erased"):
            c = [f"{raw_dir}/cerastes", "--cerastes_preprocess", reading, *args]
            rc, so, se = capture(c, timeout=300)
            write(out / (reading + "__" + stem), c, rc, so, se)
        return "raw"
    files = sorted(base_out.glob("result__*"))
    print(len(files), "runs", count(pool(one, files)))
    return 0


def probe_args(probe_dir, f, mode, opts):
    """(the reading's EDG arguments or None, the driver's output) of one run of the probe driver."""
    std = rt.VERIFY_STD_OPTIONS.get(mode) or ("--std=c23" if f.suffix == ".c" else "--std=c++20")
    cmd = [f"{probe_dir}/cerastes", "verify", str(f), std, *opts]
    env = dict(os.environ, CERASTES_PROBE_READINGS="1")
    rc, so, se = capture(cmd, env=env, timeout=300)
    lines = so.split("\n")
    if "PROBE-ARGS-END" not in lines:
        return None, f"# {' '.join(cmd)}\n# exit {rc}\n{so}\n---stderr---\n{se}"
    args = lines[lines.index("PROBE-ARGS") + 1:lines.index("PROBE-ARGS-END")]
    return args, f"# {' '.join(cmd)}\n# exit {rc}\n{so}\n---stderr---\n{se}"


def do_readings_grouped(probe_dir, raw_dir, out):
    """The two readings of every test in every mode: one probe run per (mode, options, suffix) group for the arguments, then
    the two raw readings per file (the comparison is a function of those two outputs).  A sample of files is probed too, to
    show that the group's arguments hold (check__*)."""
    out = Path(out)
    out.mkdir(parents=True, exist_ok=False)
    runs = [(f, m, list(e.verify_options) if e else []) for f, m, e in test_runs()]
    groups = {}
    for f, m, o in runs:
        groups.setdefault((m, tuple(o), f.suffix), []).append(f)
    templates, failed = {}, []
    for key, files in sorted(groups.items(), key=str):
        for f in files[:5]:
            args, text = probe_args(probe_dir, f, key[0], list(key[1]))
            (out / ("probe__" + name_of(f, key[0]))).write_text(text)
            if args is not None:
                assert args[-1] == str(f), (args[-1], f)
                templates[key] = args[:-1]
                break
        if key not in templates:
            failed.append(key)
    sample = runs[::97]
    mismatch = []
    for f, m, o in sample:
        args, text = probe_args(probe_dir, f, m, o)
        (out / ("check__" + name_of(f, m))).write_text(text)
        key = (m, tuple(o), f.suffix)
        if args is not None and key in templates and args[:-1] != templates[key]:
            mismatch.append((str(f), m))
    print(len(groups), "groups,", len(templates), "with arguments, without:", failed)
    print(len(sample), "sample files probed, arguments differ from the group's:", mismatch)

    def one(run):
        f, mode, opts = run
        key = (mode, tuple(opts), f.suffix)
        if key not in templates:
            return "nogroup"
        for reading in ("annotated", "erased"):
            c = [f"{raw_dir}/cerastes", "--cerastes_preprocess", reading, *templates[key], str(f)]
            rc, so, se = capture(c, timeout=300)
            write(out / (reading + "__" + name_of(f, mode)), c, rc, so, se)
        return "raw"
    print(len(runs), "runs", count(pool(one, runs)))
    return 1 if mismatch else 0


def main(argv):
    cmd, args = argv[0], argv[1:]
    rt.install_stop_handlers()
    if cmd == "vpr":
        return do_vpr(args[0])
    if cmd == "listing":
        return do_listing(*args)
    if cmd == "probes":
        return do_probes(args[0], args[1], args[2:])
    if cmd == "wrong":
        return do_wrong(*args)
    if cmd == "readings":
        return do_readings(*args)
    if cmd == "readings-raw":
        return do_readings_raw(*args)
    if cmd == "readings-grouped":
        return do_readings_grouped(*args)
    sys.exit(f"s0.py: unknown command {cmd}")


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
