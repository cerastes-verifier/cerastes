#!/usr/bin/env python3
"""Capture the raw output of every rejection run (the runs scripts/rejections.py makes) into a directory.
usage: rejtexts.py <outdir> <bin-dir> [-j N]"""
import sys, os, subprocess, concurrent.futures
from pathlib import Path
sys.path.insert(0, "scripts")
import rejections as rj
import run_tests as rt
out = Path(sys.argv[1]); bindir = Path(sys.argv[2]); jobs = int(sys.argv[sys.argv.index("-j")+1]) if "-j" in sys.argv else 4
out.mkdir(parents=True, exist_ok=False)
root = rt.ROOT
runs, notes, failures = rj.collect()
env = dict(os.environ)
def one(run):
    cmd = rj.command(run, bindir, root)
    p = subprocess.run(cmd, cwd=root, env=env, capture_output=True, text=True, timeout=600)
    name = rt.rel(run.path).replace("/", "__") + "." + run.mode + ".txt"
    (out / name).write_text(f"# {' '.join(cmd)}\n# exit {p.returncode}\n{p.stdout}\n---stderr---\n{p.stderr}")
    return p.returncode
with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
    codes = list(ex.map(one, runs))
print(len(runs), "runs", sorted(set(codes)))
