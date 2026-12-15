#!/usr/bin/env python3
"""Run every probe .c/.cpp under probes-all (not the attack corpora) with the base and r7 front ends in three variants; record (exit, tags);
print the probes whose outcome differs and every probe refused by base but not by r7.
usage: probe_sweep.py <jobs> <out>"""
import subprocess, sys, re, concurrent.futures, pathlib, json
ROOT = pathlib.Path("/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3")
S = ROOT / "build/m4.5f3/s4"
files = sorted(p for p in (S / "edg-backend-r7/probes-all").rglob("*") if p.suffix in (".c", ".cpp") and "attack" not in p.parts)
variants = {"default": [], "walk": ["--cerastes_walk"], "walk1665": ["--cerastes_walk", "--diag_warning=1665"]}
def run(args):
    fe, f, v = args
    mode = "--c23" if f.suffix == ".c" else "--c++20"
    p = subprocess.run([str(S / fe / "cerastes-fe.sh"), mode, "--display_error_number", "--no_wrap_diagnostics", *variants[v], str(f)], capture_output=True, text=True, errors="replace", cwd=ROOT, timeout=300)
    txt = p.stdout + p.stderr
    tags = sorted(set(re.findall(r"error #(cerastes-[a-z_]+|1665)", txt)))
    return (str(f.relative_to(S / "edg-backend-r7/probes-all")), v, fe, p.returncode, tags)
jobs = [(fe, f, v) for f in files for v in variants for fe in ("frozen/base", "frozen/r7")]
with concurrent.futures.ThreadPoolExecutor(int(sys.argv[1])) as ex:
    res = list(ex.map(run, jobs))
d = {}
for f, v, fe, rc, tags in res:
    d.setdefault((f, v), {})[fe] = (rc, tags)
out = open(sys.argv[2], "w")
lost = changed = same = 0
for (f, v), r in sorted(d.items()):
    b, n = r["frozen/base"], r["frozen/r7"]
    pp_b = "cerastes-preprocessor_state_change" in b[1]
    pp_n = "cerastes-preprocessor_state_change" in n[1]
    if b == n:
        same += 1
        continue
    changed += 1
    flag = "LOST-REFUSAL" if (pp_b and not pp_n) else ""
    if flag: lost += 1
    print(f"{flag or 'changed':12} {f} [{v}] base={b} r7={n}", file=out)
print(f"{len(d)} probe runs, {same} identical, {changed} changed, {lost} lost refusals", file=out)
print(len(d), same, changed, lost)
