#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Evidence 1: every name that `mutate.typed_clauses` types, in every verified test and doc example, against EDG's own
name lookup (type, and position of the declaration), in every mode.   python3 oracle.py [-j N]"""
import argparse, collections, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "scripts"))
sys.dont_write_bytecode = True
import mutate as mu  # noqa: E402
import test_mutate as tm  # noqa: E402

if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("-j", type=int, default=10)
    items = []
    for path, modes in mu.select([str(ROOT / "tests"), str(ROOT / "doc/modules/ROOT/examples")]):
        try:
            if any(mu.typed_clauses(mu.rt.read_exact(path)).values()):
                items.append((path, modes))
        except mu.LexError:
            pass
    compared, wrong, unshown = tm.locals_oracle(items, ap.parse_args().j)
    print(f"{len(items)} files, {sum(len(m) for _, m in items)} runs: {compared} names compared, {len(wrong)} disagree, {len(unshown)} not shown")
    print(dict(collections.Counter(u.split("`: ")[-1] if "`: " in u else u.split("]: ")[-1] for u in unshown)))
    for line in wrong + unshown[:12]:
        print("  ", line)
    sys.exit(bool(wrong or unshown))
