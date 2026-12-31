#!/usr/bin/env python3
"""cmp_proof.py BASE_DIR NEW_DIR OUT_DIR: S/base against S/c3, the vpr and st trees (.vpr with .map, and any other file).
A pair is `raw` (byte for byte), `paths` (equal once the checkout paths are cut), `restored` (equal after unkeep.py's
rule D part alone: ghosts(), move_expects(), restore_map(); rules A to C are in the base) or FAIL."""
import re, sys
from pathlib import Path
T = Path(__file__).resolve().parents[1] / "tools"
sys.path.insert(0, str(T))
import unkeep

base, new, out = (Path(a) for a in sys.argv[1:4])
out.mkdir(parents=True, exist_ok=True)


def li(text):
    return sum(1 for line in text.split("\n") if unkeep.GHOST.search(line))


def undo_d(vpr, mp, b):
    lines = vpr.split("\n")
    drop, done = unkeep.ghosts(lines, b.split("\n"))
    kept, origin = [], []
    for i, line in enumerate(lines):
        if i not in drop:
            kept.append(line)
            origin.append(i + 1)
    unkeep.move_expects(kept, origin)
    om = None if mp is None else "\n".join(unkeep.restore_map(mp.split("\n"), origin, len(lines)))
    return "\n".join(kept), om, done["ghost"]


for tree in ("vpr", "st"):
    B, N = base / tree, new / tree
    fb = {p.relative_to(B).as_posix() for p in B.rglob("*") if p.is_file()}
    fn = {p.relative_to(N).as_posix() for p in N.rglob("*") if p.is_file()}
    raw, paths, restored, fail, other = 0, [], [], [], []
    for rel in sorted(fb & fn):
        if rel in (".regen.lock", "MANIFEST"):
            # the regeneration's own files, not programs
            continue
        if rel.endswith(".map") and rel[:-4] in fb & fn:
            continue
        m = rel + ".map" if rel + ".map" in fb | fn else None
        same = (B / rel).read_bytes() == (N / rel).read_bytes() and (
            m is None or ((B / m).exists() == (N / m).exists() and (not (B / m).exists() or (B / m).read_bytes() == (N / m).read_bytes())))
        if same:
            raw += 1
            continue
        bv, nv = unkeep.norm((B / rel).read_text()), unkeep.norm((N / rel).read_text())
        bm = unkeep.norm((B / m).read_text()) if m and (B / m).exists() else None
        nm = unkeep.norm((N / m).read_text()) if m and (N / m).exists() else None
        if (bv, bm) == (nv, nm):
            paths.append(rel)
            continue
        try:
            t, om, n = undo_d(nv, nm, bv)
        except unkeep.Refused as e:
            fail.append(f"{rel}: refused: {e}")
            continue
        if t != bv:
            x, y = t.split("\n"), bv.split("\n")
            first = next((i + 1 for i, (p, q) in enumerate(zip(x, y)) if p != q), min(len(x), len(y)) + 1)
            fail.append(f"{rel}: the text differs from the base's from line {first} after undoing {n} li_ lines")
        elif om != bm:
            fail.append(f"{rel}: the map differs after undoing {n} li_ lines")
        else:
            restored.append((rel, n))
    print(f"== {tree}: files base {len(fb)}, new {len(fn)}; compared {raw + len(paths) + len(restored) + len(fail)} "
          f"(.map with its .vpr): raw {raw}, equal but paths {len(paths)}, restored {len(restored)}, FAIL {len(fail)}")
    (out / f"{tree}.paths").write_text("".join(f"{r}\n" for r in paths))
    (out / f"{tree}.restored").write_text("".join(f"{r}\t{n}\n" for r, n in restored))
    (out / f"{tree}.fail").write_text("".join(f"{r}\n" for r in fail))
    (out / f"{tree}.only-base").write_text("".join(f"{r}\n" for r in sorted(fb - fn)))
    (out / f"{tree}.only-new").write_text("".join(f"{r}\n" for r in sorted(fn - fb)))
    for r, n in restored:
        print(f"  restored {r}: {n} li_ lines")
    for r in fail[:30]:
        print(f"  FAIL {r}")
    print(f"  only base {len(fb - fn)}:", *sorted(fb - fn)[:12])
    ob = sorted(fn - fb)
    print(f"  only new {len(ob)}:", *[r for r in ob if not r.endswith('.map')][:60])
