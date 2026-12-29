#!/usr/bin/env python3
"""cmpb6.py: $S/b6 (the checked tree b6ab059196) against $S/j (c33f817a17), same checkout: self-test files, Viper with maps,
raw rejection texts (without the command line)."""
from pathlib import Path
S = Path(__file__).resolve().parents[1]
def files(r): return {p.relative_to(r).as_posix(): p for p in r.rglob("*") if p.is_file()}
def rd(p, drop):
    d = p.read_bytes(); return d.split(b"\n", 1)[-1] if drop else d
for name, sub, drop in (("st", "st", False), ("vpr", "vpr", False), ("rej", "rej-out", True)):
    a, b = files(S / "j" / sub), files(S / "b6" / sub)
    skip = {k for k in set(a) | set(b) if k.rsplit("/", 1)[-1] in ("MANIFEST", ".regen.lock") or k.endswith(".part")}
    both = sorted((set(a) & set(b)) - skip); differ = [k for k in both if rd(a[k], drop) != rd(b[k], drop)]
    print(name, "same", len(both) - len(differ), "differ", len(differ), "new", len(set(b) - set(a) - skip), "gone", len(set(a) - set(b) - skip))
    for t, ks in (("differ", differ), ("gone", sorted(set(a) - set(b) - skip)), ("new", sorted(set(b) - set(a) - skip))):
        (S / "b6-logs" / f"{name}-{t}.txt").write_text("".join(k + "\n" for k in ks))
        for k in ks[:12]: print("  ", t, k)
