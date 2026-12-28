#!/usr/bin/env python3
"""drafts.py [-j N] [file...]: H2's drafted tests (and the two changed tests of question 1730) with the h2 tree's binary through the no-prover
hook.  A rejected test must report the expected tags and lines; any other must reach Silicon."""
import sys, os, re, shlex, subprocess, concurrent.futures
from pathlib import Path
W = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18")
S = W / "build/s18/s2"
BIN = os.environ.get("PROBE_BIN", str(S / "h2-wt/build/cerastes"))
HOOK = "--cerastes_verify_selftest=silicon_timeout"
argv = sys.argv[1:]
jobs = 4
if argv[:1] == ["-j"]:
    jobs = int(argv[1]); argv = argv[2:]
if argv:
    files = [Path(a).resolve() for a in argv]
else:
    files = []
    for d in ("test-mutator-2/drafts/tests", "test-mutator/drafts/tests/memory"):
        files += sorted(p for p in (S / d).rglob("*") if p.suffix in (".c", ".cpp") and "headers" not in p.parts)

def one(f):
    head = [l for l in f.read_text().splitlines() if l.startswith("//")]
    modes, opts = [], []
    for l in head:
        m = re.match(r"//\s*mode:\s*(.*)", l)
        if m:
            modes += [x.strip() for x in m.group(1).split(",")]
        m = re.match(r"//\s*verify-options:\s*(.*)", l)
        if m:
            opts += shlex.split(m.group(1))
    want = sorted((int(n), t) for t, n in re.findall(r"// expect: rejected (\S+) @ L(\d+)", "\n".join(head)))
    out = []
    for mode in modes or (["c++20"] if f.suffix == ".cpp" else ["c23"]):
        cmd = [str(S / "tools/memrun"), "timeout", "300", BIN, "verify", str(f), "--std=" + mode, *opts, HOOK]
        p = subprocess.run(cmd, cwd=W, capture_output=True, text=True, errors="replace")
        got, lines = [], []
        for m in re.finditer(r'^"([^"]*)", line (\d+): (?:catastrophic )?error #(\S+?)(?:-D)?: (.*)$', p.stderr, re.M):
            file, line, tag, msg = m.groups()
            got.append((int(line), tag) if Path(file).name == f.name else (file.rsplit("/", 1)[-1] + ":" + line, tag))
            lines.append(f"{file.rsplit('/', 1)[-1]}:{line}: {tag}: {msg}")
        accepted = p.returncode == 3 and "Silicon did not finish within 0 seconds" in p.stderr
        if want:
            ok = p.returncode == 2 and sorted(got, key=str) == sorted(want, key=str)
        else:
            ok = accepted
        out.append((str(f).replace(str(S) + "/", ""), mode, ok, p.returncode, lines, p.stderr))
    return out

with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
    res = [r for rs in ex.map(one, files) for r in rs]
print(len(files), "files", len(res), "runs", sum(r[2] for r in res), "ok")
for name, mode, ok, code, lines, err in res:
    if not ok or os.environ.get("SHOW"):
        print("OK " if ok else "MISMATCH", name, mode, "exit", code)
        for l in lines or [l for l in err.splitlines() if "error" in l.lower()][:5]:
            print("      ", l.replace(str(W), "W")[:700])
