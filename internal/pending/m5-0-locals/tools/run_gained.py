#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Evidence 2: every mutant that joined the bucket, through `cerastes verify`, in every mode of its test.

    python3 run_gained.py <compare.py's out.json> [-j N] [--part K/N]

A mutant in the bucket is a correct program, so each must survive; anything else is printed and fails the run."""
import argparse, collections, dataclasses, json, sys, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "scripts"))
sys.dont_write_bytecode = True
import mutate as mu  # noqa: E402

if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("json"), ap.add_argument("-j", type=int, default=4), ap.add_argument("--part", default="1/1")
    args = ap.parse_args()
    mu.rt.install_stop_handlers()
    gained = set(json.loads(Path(args.json).read_text())["gained"])
    k, n = map(int, args.part.split("/"))
    paths = sorted({mu.entry_path(m) for m in gained})[k - 1::n]
    subjects, problems = mu.generate(mu.select([str(ROOT / p) for p in paths]))
    subjects = [dataclasses.replace(s, mutants=[m for m in s.mutants if m.id in gained]) for s in subjects]
    env = mu.rt.load_env()
    with tempfile.TemporaryDirectory(prefix="mutants-", dir=ROOT / "build") as tmp:
        result = mu.run_all(subjects, env, args.j, Path(tmp))
    print(dict(collections.Counter(result.outcomes.values())), "of", sum(len(s.mutants) for s in subjects),
          "mutants in", len(subjects), "files")
    bad = [f"{o}: {m}" for m, o in sorted(result.outcomes.items()) if o != mu.SURVIVED]
    for line in bad + result.failures + result.baseline_failures:
        print("NOT AS EXPECTED " + line)
    sys.exit(1 if bad or result.failures or result.baseline_failures else 0)
