#!/usr/bin/env python3
"""For interest: the `error` tests of C++20 mode with a `main`, built with the opt-in (level 2) and run.
usage: errors.py <include-dir> <cxx> <jobs> <out.json>"""
import collections, json, os, re, resource, subprocess, sys, tempfile, concurrent.futures
from pathlib import Path

W = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s17")
sys.path.insert(0, str(W / "scripts"))
sys.path.insert(0, str(W / "build/s17/s1/il-analyst/rc"))
import run_tests as rt  # noqa: E402
import run_contracts as rc  # noqa: E402

include, cxx, jobs, out = sys.argv[1], sys.argv[2], int(sys.argv[3]), Path(sys.argv[4])
env = rt.load_env()
incs = ["-I", include, "-I", rt.vlibc_include_dir(env)]
resource.setrlimit(resource.RLIMIT_CORE, (1, resource.getrlimit(resource.RLIMIT_CORE)[1]))


def items():
    for root in rt.DEFAULT_PATHS:
        for path in sorted((W / root).rglob("*.cpp")):
            try:
                text = path.read_text(encoding="utf-8")
                header = rt.parse_header(text, path.suffix)
            except (OSError, UnicodeDecodeError, rt.HeaderError):
                continue
            modes = header.modes or rt.DEFAULT_MODES[path.suffix]
            if header.kind == "error" and "c++20" in modes and header.platform in (None, rt.HOST_PLATFORM) and rc.has_main(text):
                yield path, header


def one(item):
    path, header = item
    lines = sorted({e.line for e in header.errors if e.file is None})
    with tempfile.TemporaryDirectory(dir=os.environ["TMPDIR"]) as tmp:
        exe = Path(tmp) / "p"
        cmd = [cxx, "-x", "c++", "-std=c++26", "-fcontracts", "-O0", "-DCERASTES_RUN_CONTRACTS=2", *incs, str(path), "-o", str(exe)]
        b = subprocess.run(cmd, capture_output=True, text=True, timeout=300, cwd=tmp)
        if b.returncode:
            return str(path.relative_to(W)), "does not build", ""
        try:
            r = subprocess.run([str(exe)], capture_output=True, text=True, timeout=10, cwd=tmp, stdin=subprocess.DEVNULL, errors="replace")
        except subprocess.TimeoutExpired:
            return str(path.relative_to(W)), "timeout", ""
        m = re.search(r"contract violation in function [^\n]*? at ([^\n]+?):(\d+): [^\n]*\n\[assertion_kind: (\w+)", r.stderr)
        if m:
            at = int(m.group(2))
            same = m.group(1) == str(path) and at in lines
            return str(path.relative_to(W)), "stops at an expected line" if same else "stops elsewhere", f"{m.group(3)} L{at}, expected {lines}"
        if r.returncode < 0:
            return str(path.relative_to(W)), f"killed by signal {-r.returncode}", ""
        return str(path.relative_to(W)), "runs to its end", f"exit {r.returncode}"


todo = list(items())
with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
    rows = list(pool.map(one, todo))
out.write_text(json.dumps(rows, indent=1))
print(len(rows), "error tests with a main")
for k, v in collections.Counter(r[1] for r in rows).most_common():
    print(f"  {v:4d} {k}")
