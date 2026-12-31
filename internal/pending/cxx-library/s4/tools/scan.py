#!/usr/bin/env python3
"""scan.py <join tree> <binary dir> <jobs> <out> {braces|all|c23} (all and braces: the C++ runs; c23: the C ones): `cerastes verify` with the silicon_timeout hook over every C++ run of
the tree's tests and doc examples (braces: the files that hold `{}`, or include a helper header that does).  A `verified` or `error`
test must reach Silicon; a `rejected` one must give its expected diagnostics.  One line a run that does not; the last line counts."""
import concurrent.futures
import os
import re
import sys
from pathlib import Path

J, binary, jobs, out, which = Path(sys.argv[1]), sys.argv[2], int(sys.argv[3]), Path(sys.argv[4]), sys.argv[5]
sys.path.insert(0, str(J / "scripts"))
import run_tests as rt  # noqa: E402

env = rt.load_env()
env["CERASTES_VERIFY"] = binary + "/cerastes"
env["CERASTES_FE"] = binary + "/cerastes-fe"
env["TMPDIR"] = sys.argv[4] + ".tmp"
os.makedirs(env["TMPDIR"], exist_ok=True)
registry = rt.load_registry(env)
BRACES = re.compile(r"\{\s*\}")
INC = re.compile(r'^[ \t]*#[ \t]*include[ \t]*"([^"\n]+)"', re.M)


def holds_braces(path, seen):
    if path in seen or not path.is_file():
        return False
    seen.add(path)
    text = path.read_text(errors="replace")
    return bool(BRACES.search(text)) or any(holds_braces((path.parent / n).resolve(), seen) for n in INC.findall(text))


todo, skipped = [], []
for top in ("tests", "doc/modules"):
    for path in sorted((J / top).rglob("*")):
        if path.suffix not in (".c", ".cpp") or "headers" in path.relative_to(J).parts[:-1]:
            continue
        if which == "braces" and not holds_braces(path.resolve(), set()):
            continue
        exp = rt.read_header(path)
        if isinstance(exp, rt.HeaderError):
            skipped.append(f"{path.relative_to(J)}\theader: {exp}")
            continue
        if exp.kind not in rt.VERIFY_KINDS or (exp.platform and exp.platform != "linux"):
            continue
        for mode in exp.modes:
            if mode.startswith("c++") != (which == "c23"):
                todo.append((path, mode, exp))


def one(t):
    path, mode, exp = t
    rel = str(path.relative_to(J))
    cmd = [env["CERASTES_VERIFY"], "verify", rel, rt.VERIFY_STD_OPTIONS[mode], *exp.verify_options,
           "--cerastes_verify_selftest=silicon_timeout"]
    os.chdir(J)
    run = rt.run_tool(cmd, env, 600)
    text = run.stdout + run.stderr
    reached = run.returncode == 3 and "did not finish within 0 seconds" in text
    if exp.kind in ("verified", "error"):
        if reached:
            return None
    else:
        problems = rt.evaluate_verify(run, exp, registry, rel)
        if not problems:
            return None
        # a rejection that another diagnostic of a test's own fault-injection hook makes reaches no Silicon anyway
    first = re.search(r"(line \d+: )?error.*|internal.*|cerastes:.*", text)
    return "%s\t%s\t%s\trc=%s\t%s" % (rel, mode, exp.kind, run.returncode, (first[0] if first else text.strip()[:200])[:400])


with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
    res = sorted(x for x in pool.map(one, todo) if x)
out.write_text("\n".join(res + skipped + ["ran %d, differing %d, bad headers %d" % (len(todo), len(res), len(skipped))]) + "\n")
