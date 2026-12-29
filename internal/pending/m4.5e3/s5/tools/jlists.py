#!/usr/bin/env python3
"""The test lists of a checkout, and the completeness of a baseline against them.

    jlists.py write <checkout> <out dir>    vpr.txt (files regen_vpr.py would write) and rej.txt (files rejtexts.py would write)
    jlists.py check <lists dir> <base dir>  every listed file is in <base>/vpr (with its .map, non-empty) and <base>/rej-out
                                            (complete); <base>/st is not empty.  Exit 1 when something is missing.

The lists are written from the joined tree before the assembly of our parts (joinJ.sh), so a check can be made at any time."""
import os
import sys
from pathlib import Path

S = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s5"
os.environ["TMPDIR"] = S + "/tmp"


def write(checkout: str, out: str) -> int:
    os.chdir(checkout)
    sys.path.insert(0, str(Path(checkout) / "scripts"))
    sys.dont_write_bytecode = True
    import regen_vpr as rv
    import rejections as rj
    import run_tests as rt

    x = Path("/x")
    vpr = sorted(rv.out_path(x, f, m).relative_to(x).as_posix() for f, e in rv.select([]) for m in e.modes)
    runs, notes, failures = rj.collect()
    rej = sorted(rt.rel(r.path).replace("/", "__") + "." + r.mode + ".txt" for r in runs)
    Path(out).mkdir(parents=True, exist_ok=True)
    (Path(out) / "vpr.txt").write_text("".join(n + "\n" for n in vpr))
    (Path(out) / "rej.txt").write_text("".join(n + "\n" for n in rej))
    print(f"jlists: {len(vpr)} Viper files, {len(rej)} rejection texts expected; {len(failures)} collection failures")
    for f in failures[:10]:
        print("  failure:", f)
    return 1 if failures else 0


def check(lists: str, base: str) -> int:
    lists_dir, base_dir = Path(lists), Path(base)
    vpr = (lists_dir / "vpr.txt").read_text().split()
    rej = (lists_dir / "rej.txt").read_text().split()
    missing = []
    for n in vpr:
        for g in (base_dir / "vpr" / n, base_dir / "vpr" / (n + ".map")):
            if not g.is_file() or g.stat().st_size == 0:
                missing.append(str(g.relative_to(base_dir)))
    for n in rej:
        p = base_dir / "rej-out" / n
        if not p.is_file() or "\n---stderr---\n" not in p.read_text(errors="replace"):
            missing.append("rej-out/" + n)
    have_vpr = sum(1 for p in (base_dir / "vpr").rglob("*.vpr"))
    have_rej = sum(1 for p in (base_dir / "rej-out").glob("*.txt"))
    have_st = sum(1 for p in (base_dir / "st").rglob("*") if p.is_file())
    print(f"jlists: Viper {have_vpr} (expected {len(vpr)}), rejection texts {have_rej} (expected {len(rej)}), self-test files {have_st}")
    if have_st == 0:
        missing.append("st/ is empty")
    for m in missing[:20]:
        print("  missing or incomplete:", m)
    if missing:
        print(f"jlists: INCOMPLETE, {len(missing)} files")
        return 1
    print("jlists: complete")
    return 0


if __name__ == "__main__":
    if len(sys.argv) == 4 and sys.argv[1] == "write":
        sys.exit(write(sys.argv[2], sys.argv[3]))
    if len(sys.argv) == 4 and sys.argv[1] == "check":
        sys.exit(check(sys.argv[2], sys.argv[3]))
    sys.exit(__doc__)
