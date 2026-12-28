#!/usr/bin/env python3
"""condcheck.py <new cerastes> [<reference cerastes>]: item 4 of the narrowed rule (question 1738).  Every draft's Viper (no Silicon) from both builds; per method:
a function whose source holds a written fold or unfold must have the reference build's conditions (u1 gives one in every function), any other function none."""
import re, subprocess, sys
from pathlib import Path
W = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18")
S = W / "build/s18/s2"
B = S / "test-mutator-b"
sys.path.insert(0, str(W / "scripts"))
import viper_mutate as vm
NEW, REF = sys.argv[1], sys.argv[2] if len(sys.argv) > 2 else str(S / "frozen/u1/cerastes")
D = B / "mirror/tests/memory"
drafts = [D / f.relative_to(S / "drafts-u/tests/memory") for f in sorted((S / "drafts-u/tests/memory").rglob("*.c"))]
out = B / "condcheck"
out.mkdir(exist_ok=True)

def gen(binary, tag, f, mode):
    vpr = out / f"{tag}.{f.name}.{mode}.vpr"
    vpr.unlink(missing_ok=True)
    subprocess.run([str(B / "genvpr.sh"), binary, str(D), str(f.relative_to(D)), mode, str(vpr)])
    return vpr.read_text().split("\n") if vpr.is_file() else None

def per_method(lines):
    heads = [(i, m.group(1)) for i, l in enumerate(lines, 1) if (m := re.match(r"method (\w+)", l))]
    got = {name: [] for _i, name in heads}
    for n, cond, _bare in vm.chain_conditions(lines):
        got[[name for i, name in heads if i < n][-1]].append(cond)
    return got

def steps(f):
    return {m.group(1): bool(re.search(r"CERASTES_(UN)?FOLD", m.group(2))) for m in
            re.finditer(r"^[\w][\w \t\*]*?\b(\w+)\([^;{]*?\)\n(?:    CERASTES[^\n]*\n)*\{\n(.*?)^\}", f.read_text(), re.M | re.S)}

bad = 0
for f in drafts:
    for mode in ("c23", "c++20"):
        new, ref = gen(NEW, "new", f, mode), gen(REF, "ref", f, mode)
        if new is None:
            print("NO VIPER (new)", f.name, mode); bad += 1; continue
        have = per_method(new)
        was = per_method(ref) if ref is not None else None
        for fn, step in steps(f).items():
            m = [k for k in have if re.fullmatch(rf"f_{fn}__[0-9]+", k)]
            if len(m) != 1:
                print("METHOD?", f.name, mode, fn, list(have)); bad += 1; continue
            got = have[m[0]]
            if not step and got:
                print("CONDITION WITHOUT A STEP", f.name, mode, fn, got); bad += 1
            elif step and was is not None and got != was[m[0]]:
                print("DIFFERS FROM REF", f.name, mode, fn, got, was[m[0]]); bad += 1
            if mode == "c23":
                print(f"{f.name}\t{fn}\tstep={int(step)}\tconditions={len(got)}{'' if was is not None else '  (no reference Viper)'}")
print("problems:", bad)
