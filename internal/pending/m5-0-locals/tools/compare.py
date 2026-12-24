#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Evidence 3: the old classifier against the new one, over every mutant of every verified test and doc example.

    python3 compare.py <old mutate.py> <out.json> [-j N]

The old script is `git show main:scripts/mutate.py`.  Prints the counts; writes {"gained": [ids], "lost": [ids]}."""
import argparse, collections, importlib.util, json, multiprocessing, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "scripts"))
sys.dont_write_bytecode = True
import mutate as new  # noqa: E402


def load(path):
    spec = importlib.util.spec_from_file_location("old_mutate", path)
    mod = importlib.util.module_from_spec(spec)
    sys.modules["old_mutate"] = mod
    spec.loader.exec_module(mod)
    return mod


def generate(path):
    """The path with the number of its mutants, and whether the two scripts generate the same ones."""
    src, name = new.rt.read_exact(path), new.display_path(path)
    try:
        muts = new.mutants_of(src, name)
    except new.LexError:
        return path, 0, True
    return path, len(muts), [m.id for m in muts] == [m.id for m in old.mutants_of(src, name)]


def classify(item):
    """(id, old, new) for a slice of a file's mutants: one `requires` of six parameters costs a minute of grids."""
    path, lo = item
    src = new.rt.read_exact(path)
    return [(m.id, old.is_safe_direction(m, src), new.is_safe_direction(m, src))
            for m in new.mutants_of(src, new.display_path(path))[lo:lo + STEP]]


STEP = 25


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("old"), ap.add_argument("out"), ap.add_argument("-j", type=int, default=10)
    args = ap.parse_args()
    old = load(args.old)
    files = [f for f, _ in new.select([str(ROOT / "tests"), str(ROOT / "doc/modules/ROOT/examples")])]
    with multiprocessing.get_context("fork").Pool(args.j) as pool:
        sizes = pool.map(generate, files, chunksize=8)
        rows = pool.map(classify, [(p, lo) for p, n, _ in sizes for lo in range(0, n, STEP)], chunksize=1)
    different = [str(p) for p, _, same in sizes if not same]
    before = {i for r in rows for i, a, _ in r if a}
    after = {i for r in rows for i, _, b in r if b}
    gained, lost = sorted(after - before), sorted(before - after)
    by = collections.Counter("/".join(m.split("/")[:2]) for m in gained)
    print(f"{len(files)} files; other mutants generated in {len(different)}; bucket {len(before)} -> {len(after)}")
    print(f"gained {len(gained)} in {len({new.entry_path(m) for m in gained})} files {dict(by)}; lost {len(lost)}")
    for m in lost:
        print("LOST " + m)
    Path(args.out).write_text(json.dumps({"gained": gained, "lost": lost}, indent=0) + "\n")
