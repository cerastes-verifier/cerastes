#!/usr/bin/env python3
"""`cerastes verify` of every probe program <probes>/<group>/*.c|*.cpp, run in its group's directory; the output
and, where one is written, the kept Viper go to <outdir>/<group>__<file>.{txt,vpr}.
usage: probes.py <probes> <outdir> <bin-dir> <jobs>
Session 2: Silicon is not run (the driver's self-test hook silicon_timeout, as scripts/regen_vpr.py): a program the
front end and the encoder accept ends with exit 3 and "Silicon did not finish within 0 seconds"; its Viper is kept."""
import concurrent.futures, os, signal, subprocess, sys
from pathlib import Path
probes = Path(sys.argv[1]).resolve(); out = Path(sys.argv[2]).resolve(); binary = Path(sys.argv[3]).resolve() / "cerastes"
jobs = int(sys.argv[4])
out.mkdir(parents=True, exist_ok=False)
files = sorted(p for p in probes.rglob("*") if p.suffix in (".c", ".cpp"))
def one(f):
    name = str(f.relative_to(probes)).replace("/", "__")
    std = "--std=c23" if f.suffix == ".c" else "--std=c++20"
    cmd = [str(binary), "verify", f.name, std, f"--keep-vpr={out / (name + '.vpr')}",
           "--cerastes_verify_selftest=silicon_timeout"]
    # its own process group, so that a timeout kills Silicon and Z3 with it
    p = subprocess.Popen(cmd, cwd=f.parent, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True,
                         start_new_session=True)
    try:
        so, se = p.communicate(timeout=400)
        rc = p.returncode
    except subprocess.TimeoutExpired:
        os.killpg(p.pid, signal.SIGKILL)
        so, se = p.communicate()
        rc = "TIMEOUT"
    (out / (name + ".txt")).write_text(f"# verify {f.name} {std}\n# exit {rc}\n{so}\n---stderr---\n{se}")
    return str(rc)
with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
    codes = list(ex.map(one, files))
print(len(files), "programs", {c: codes.count(c) for c in sorted(set(codes))})
