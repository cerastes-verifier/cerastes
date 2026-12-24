#!/usr/bin/env python3
"""Compile only (-c), every `verified` test and doc example in C++20 mode, with and without the opt-in.
usage: compile.py <include-dir> <cxx> <jobs> <out.json> [--levels 1 2]"""
import json, os, re, subprocess, sys, tempfile, concurrent.futures
from pathlib import Path

W = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s17")
sys.path.insert(0, str(W / "scripts"))
import run_tests as rt  # noqa: E402

include, cxx, jobs, out = sys.argv[1], sys.argv[2], int(sys.argv[3]), Path(sys.argv[4])
env = rt.load_env()
incs = ["-I", include, "-I", rt.vlibc_include_dir(env)]


def eligible():
    for root in rt.DEFAULT_PATHS:
        for path in sorted((W / root).rglob("*")):
            if path.suffix not in (".c", ".cpp") or not path.is_file():
                continue
            try:
                header = rt.parse_header(path.read_text(encoding="utf-8"), path.suffix)
            except (OSError, UnicodeDecodeError, rt.HeaderError):
                continue
            modes = header.modes or rt.DEFAULT_MODES[path.suffix]
            if header.kind != "verified" or "c++20" not in modes or header.platform not in (None, rt.HOST_PLATFORM):
                continue
            extra = ["-isystem", str(rt.SYSTEM_FIXTURE_DIR)] if rt.SYSTEM_FIXTURE_OPTION in header.verify_options else []
            yield path, extra


def build(path, extra, level, tmp):
    obj = Path(tmp) / f"o{level}.o"
    define = [] if level == 0 else [f"-DCERASTES_RUN_CONTRACTS={level}"]
    cmd = [cxx, "-x", "c++", "-std=c++26", "-fcontracts", "-Wall", "-Wextra", "-O0", "-U__CERASTES__", "-c", *define,
           *incs, *extra, str(path), "-o", str(obj)]
    try:
        p = subprocess.run(cmd, capture_output=True, text=True, timeout=300, cwd=tmp, env=dict(os.environ, LC_ALL="C"))
    except subprocess.TimeoutExpired:
        return {"rc": "timeout", "errors": [], "warnings": [], "undef": []}
    errors = [l for l in p.stderr.splitlines() if re.search(r"\berror\b:", l)]
    warnings = sorted({l for l in p.stderr.splitlines() if re.search(r"\bwarning:", l)})
    undef = []
    if p.returncode == 0:
        n = subprocess.run(["nm", "-uC", str(obj)], capture_output=True, text=True, timeout=60)
        undef = sorted({l.split(" U ", 1)[1] for l in n.stdout.splitlines() if " U " in l and "cerastes" in l})
    context = p.stderr[:3000] if p.returncode else ""
    return {"rc": p.returncode, "errors": errors[:4], "warnings": warnings[:8], "undef": undef, "context": context}


def one(item):
    path, extra = item
    with tempfile.TemporaryDirectory(dir=os.environ["TMPDIR"]) as tmp:
        rows = {str(level): build(path, extra, level, tmp) for level in (0, 1, 2)}
    return str(path.relative_to(W)), rows


items = list(eligible())
print(len(items), "eligible", flush=True)
with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
    result = dict(pool.map(one, items))
out.write_text(json.dumps(result, indent=1))
print("written", out)
