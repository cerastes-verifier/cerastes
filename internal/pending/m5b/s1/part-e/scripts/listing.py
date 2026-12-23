#!/usr/bin/env python3
"""The walker listing and diagnostics of every .c/.cpp file under tests/ and doc/, through scripts/cerastes-fe.sh
(the front end build/env.sh names), with vlibc's include directory so that <vlibc/...> is found.
usage: listing.py <outdir> <jobs>"""
import concurrent.futures, subprocess, sys
from pathlib import Path
out = Path(sys.argv[1]); out.mkdir(parents=True, exist_ok=False)
files = sorted(str(p) for d in ("tests", "doc") for e in ("*.c", "*.cpp") for p in Path(d).rglob(e))
def one(f):
    mode = "--c23" if f.endswith(".c") else "--c++20"
    try:
        p = subprocess.run(["scripts/cerastes-fe.sh", mode, "--sys_include=third_party/vlibc/include",
                            "--cerastes_walk", f], capture_output=True, timeout=600)
        rc, text = p.returncode, p.stdout + b"\n---stderr---\n" + p.stderr
    except subprocess.TimeoutExpired:
        rc, text = "TIMEOUT", b""
    (out / f.replace("/", "__")).write_bytes(f"# exit {rc}\n".encode() + text)
    return str(rc)
with concurrent.futures.ThreadPoolExecutor(int(sys.argv[2])) as ex:
    codes = list(ex.map(one, files))
print(len(files), "files", {c: codes.count(c) for c in sorted(set(codes))})
