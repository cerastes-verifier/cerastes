#!/usr/bin/env python3
"""lists.py: after composed.py S/g1/vpr S/mbase/vpr S/g1/composed: the restored lists against V-A (S/a1/v-a.txt) and V-D
(S/d2/v-d.txt); every program that is in neither is named with its test's expect lines, whether main brought the test
(added between 57ece29be0 and 1d95a36f9e), and why it changes: per method, the calls before each least statement and
after each run of moved rows.  Read only."""

from __future__ import annotations

import re
import subprocess
import sys
from pathlib import Path

W = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f")
S = W / "build/m4.5e1f/s1"
sys.path.insert(0, str(S / "tools"))
sys.path.insert(0, str(S / "edg-backend-n"))

import composed  # noqa: E402
import invcommon  # noqa: E402
import keepers  # noqa: E402
import unleast  # noqa: E402
import unorderd  # noqa: E402

CALL = re.compile(r"^\s*(?:[\w, ]+ := )?((?:f_|fnptr_call_)\w+)\(")
METHOD = re.compile(r"^method (\w+)\(")


def git_names(flt: str, a: str, b: str) -> set[str]:
    out = subprocess.run(["git", "-C", str(W), "diff", "--name-only", f"--diff-filter={flt}", a, b, "--", "tests", "doc"],
                         capture_output=True, text=True, check=True).stdout
    return set(out.split())


def test_of(rel: str) -> str:
    return re.sub(r"\.(?:c\+\+\d+|c\d+)\.vpr$", "", rel)


def why(rel: str) -> str:
    """For the changed program: each method with a least statement or moved rows, and the call the change belongs to."""
    lines = invcommon.norm((S / "g1/vpr" / rel).read_text()).split("\n")
    mid = unleast.inverse(lines)[0] if any(unleast.TAG in s for s in lines) else lines
    moved = unorderd.inverse(mid)[0]
    found: dict[str, set[str]] = {}
    method = "?"
    for i, s in enumerate(lines):
        m = METHOD.match(s)
        if m:
            method = m.group(1)
        if unleast.TAG in s:
            nxt = next((c.group(1) for t in lines[i:] if (c := CALL.match(t))), "a copy (no call follows)")
            found.setdefault(method, set()).add(f"least before {nxt}")
    method = "?"
    for i, (a, b) in enumerate(zip(mid, moved)):
        m = METHOD.match(a)
        if m:
            method = m.group(1)
        if a != b:
            nxt = next((c.group(1) for t in mid[i:] if (c := CALL.match(t))), "?")
            found.setdefault(method, set()).add(f"order D at {nxt}")
    return "; ".join(f"{k}: {', '.join(sorted(v))}" for k, v in sorted(found.items()))


def main() -> int:
    new_tests = git_names("A", "57ece29be0", "1d95a36f9e")
    edited = git_names("M", "1d95a36f9e", "87a88f54dc")
    composed_dir = Path(sys.argv[1]) if len(sys.argv) > 1 else S / "g1/composed"
    lists = {n: set((composed_dir / f"{n}.txt").read_text().split()) for n in ("v-least", "v-orderd", "v-both", "v-neither")}
    va = set((S / "a1/v-a.txt").read_text().split())
    vd = set((S / "d2/v-d.txt").read_text().split())
    least = lists["v-least"] | lists["v-both"]
    orderd = lists["v-orderd"] | lists["v-both"]
    print(f"least {len(least)} programs (V-A {len(va)}); order D {len(orderd)} (V-D {len(vd)}); both {len(lists['v-both'])}; "
          f"neither {len(lists['v-neither'])}")
    for name, ours, got in (("V-A", va, least), ("V-D", vd, orderd)):
        lost = sorted(ours - got)
        print(f"{name} programs that no longer change on the merged tree: {len(lost)}")
        for x in lost:
            print(f"  {x}")
    extra = sorted((least - va) | (orderd - vd))
    print(f"programs beyond V-A and V-D: {len(extra)} ({len({test_of(x) for x in extra})} tests); of main's new tests: "
          f"{sum(test_of(x) in new_tests for x in extra)} programs ({len({test_of(x) for x in extra if test_of(x) in new_tests})} tests)")
    by_test: dict[str, list[str]] = {}
    for x in extra:
        by_test.setdefault(test_of(x), []).append(x)
    for t, programs in sorted(by_test.items()):
        source = W / t
        expects = [s[3:] for s in source.read_text().split("\n") if s.startswith("// expect:")] if source.is_file() else ["(no file)"]
        kind = "+".join(sorted({("least" if x in least else "") + ("+D" if x in orderd else "") for x in programs}))
        print(f"{t} [{kind}; {len(programs)} programs; {'new on main' if t in new_tests else 'NOT new on main'}]")
        print(f"    {' | '.join(expects)}")
        print(f"    {why(programs[0])}")
    both_edit = sorted(t for t in {test_of(x) for x in least | orderd} if t in edited)
    print(f"tests in a list that the merge edited after main: {both_edit}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
