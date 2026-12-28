#!/usr/bin/env python3
"""check.py <build label> <test files...>: run each test's source on the STOCK front end of a build (old computer),
filter as edgy does, and evaluate the test's match_regex lines; prints the ones that fail and ambiguous selectors."""
import os
import pathlib
import re
import subprocess
import sys

W = pathlib.Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written")
F = pathlib.Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/keep-written-fork")
S = W / "build/m5b-keep-written/a1"
sys.path.insert(0, str(F / "dev_tools/pylibs"))
from edgtest.il_filter import extract_filter_spec, filter_il_dump  # noqa: E402

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import gen_field  # noqa: E402

label = sys.argv[1]
def report(src, out, r, stem, case_no, path):
    diags = [ln for ln in r.stdout.splitlines() if re.match(r'^"', ln)]
    errors = [ln for ln in diags if ": error" in ln or ": internal" in ln]
    regexes = re.findall(r"^//match_regex:(.*)$", src, re.M)
    failed = [x for x in regexes if not re.search(x, out, re.M)]
    print(f"== {stem} case {case_no}: status {r.returncode}, records {out.count(chr(10) + chr(10))}, regexes {len(regexes)}, failing {len(failed)}, errors {len(errors)}")
    for e in errors[:8]:
        print("   ", e)
    test = next((t for t in gen_field.TESTS if t.name.split("/")[0].startswith(stem.split('.')[0]) and (t.name.startswith(stem) or t.name.split('/')[0] == stem)), None)
    if test is None:
        return
    for srcline, cases in test.lines:
        for case in cases:
            expect, (head, looks) = case
            names = gen_field.NAMES
            rx = head + "".join(looks) + r"(?:[^\n]+\n)+"
            for k, v in names.items():
                rx = rx.replace(k, v)
            hits = re.findall(rx, out, re.M)
            bad = [x for x in gen_field.regexes(case) if not re.search(x.replace("@F@", names["@F@"]).replace("@LIT@", names["@LIT@"]).replace("@ZERO@", names["@ZERO@"]).replace("@ENUM@", names["@ENUM@"]), out, re.M)]
            if len(hits) != 1 or (bad and expect in ("NONE", "BARE")):
                print(f"    [{expect}] {len(hits)} records, {len(bad)} failing: {srcline.strip()[:90]}")


def run_one(name):
    path = pathlib.Path(name)
    src = path.read_text()
    allopts = re.search(r"^//options_all:(.*)$", src, re.M).group(1).split()
    variants = [v.split() for v in re.search(r"^//options:(.*)$", src, re.M).group(1).split(":")]
    work = path.parent / "work"
    work.mkdir(exist_ok=True)
    (work / "Test_name.c").write_text(src)
    for h in re.findall(r"^//source_files:(.*)$", src, re.M):
        (work / h.strip()).write_text((path.parent / h.strip()).read_text())
    spec = extract_filter_spec(src)
    stem = path.name.replace("/", "_") if path.name != "test.mft.cpp" else path.parent.name
    for case_no, variant in enumerate(variants, 1):
        r = subprocess.run([str(pathlib.Path(__file__).resolve().parent / "remote.sh"), label, str(work / "Test_name.c"),
                            *variant, *allopts], capture_output=True, text=True, timeout=600)
        out = "".join(filter_il_dump(r.stdout.splitlines(keepends=True), spec))
        (work / f"{stem}.{case_no}.out").write_text(out)
        report(src, out, r, stem, f"{case_no}", path)


for name in sys.argv[2:]:
    run_one(name)
