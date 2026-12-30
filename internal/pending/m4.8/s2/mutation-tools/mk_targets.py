#!/usr/bin/env python3
"""The aimed peel's targets: for each open unit of record 0067 item 20 (keyed by origin and first caller, key (ii)) whose mutant drops or weakens
a check row, up to 5 (--max) survivors in which the row can be shown, best first.  No Silicon.

usage (from anywhere): mk_targets.py --results all.jsonl --out DIR [--pilot N --seed S]

Candidates are ranked: 0 = a dropped-row mutant of the same message at the same C line was killed in this test (that message reports there);
1 = the row's own category is expected at its C line; 2 = only its C line is expected.  Then the test's median mutant time.  Distinct tests first.
Writes peel-targets.tsv (uid, rank, tier, test, mode, Viper line, class, desc) and peel-units.tsv (uid, origin, class, category, message,
survived, candidates)."""
import argparse
import collections
import hashlib
import random
import statistics
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
W = HERE.parents[4]
S = W / 'build/m4.8/s2'
sys.path.insert(0, str(HERE.parent))
sys.path.insert(1, str(W / 'scripts'))
import bymessage as bm  # noqa: E402
import viper_mutate as vm  # noqa: E402

BASE = W / 'build/m4.8/s1/base-wt'
VPR = W / 'build/m4.8/s1/base/vpr'
# the classes with a check row that reports: the others (exhale, freeze, walk, chain condition) have none and are not peeled
PEEL = frozenset({'assert-dropped', 'clause-dropped', 'conjunct-dropped', 'bound-widened'})


def uid(key) -> str:
    return hashlib.sha1('\t'.join(key).encode()).hexdigest()[:12]


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--results', type=Path, required=True)
    ap.add_argument('--out', type=Path, required=True)
    ap.add_argument('--origins', type=Path, default=S / 'origin/origins.tsv')
    ap.add_argument('--pilot', type=int, default=0)
    ap.add_argument('--seed', type=int, default=1)
    ap.add_argument('--max', type=int, default=5, help='candidates a unit')
    a = ap.parse_args()
    vm.rt.ROOT = BASE
    results = [r for r in vm.load_results(a.results) if r.cls != 'base']
    maps = bm.Maps(VPR)
    origins = bm.read_origins(a.origins, {(r.test, r.mode) for r in results}, True)
    units, _forms, no_origin = bm.read_units(results, maps, origins)
    state = bm.states(units)
    opened = {k for k in units if state[k] == 'open' and k[1] in PEEL}

    walls = collections.defaultdict(list)
    reported = set()  # (test, mode, message, file, line): a dropped row of this message at this C line was noticed
    for r in results:
        walls[(r.test, r.mode)].append(r.wall)
        if r.cls in ('assert-dropped', 'clause-dropped') and bm.is_kill(r.cls, r.kind):
            for m in maps.rows(r.test, r.mode).get(r.line, []):
                if m.category != 'internal':
                    reported.add((r.test, r.mode, bm.fold(m.message), m.file or r.test, m.line))
    time_of = {k: statistics.median(v) for k, v in walls.items()}
    expected = {}

    def tier(r, message):
        if r.test not in expected:
            expected[r.test] = vm.expected_mapped(vm.rt.read_header(BASE / r.test), r.test)
        exp = expected[r.test]
        rows = [m for m in maps.rows(r.test, r.mode).get(r.line, []) if m.category != 'internal']
        if any((r.test, r.mode, bm.fold(m.message), m.file or r.test, m.line) in reported for m in rows):
            return 0
        if any((m.category, m.file or r.test, m.line) in exp for m in rows):
            return 1
        return 2

    survivors = collections.defaultdict(list)
    for r in results:
        key = bm.unit_key(r, maps, origins)
        if key in opened and r.kind != 'invalid' and not bm.is_kill(key[1], r.kind):
            survivors[key].append((tier(r, key[3]), time_of[(r.test, r.mode)], r.test, r.mode, r.line, r.cls, r.desc))

    keys = sorted(opened)
    if a.pilot:
        keys = sorted(random.Random(a.seed).sample(keys, a.pilot))
    a.out.mkdir(parents=True, exist_ok=True)
    with (a.out / 'peel-targets.tsv').open('w') as t, (a.out / 'peel-units.tsv').open('w') as u:
        for key in keys:
            best = sorted(survivors[key])
            chosen, seen = [], set()
            for c in best:
                if (c[2], c[3]) not in seen and len(chosen) < a.max:
                    chosen.append(c)
                    seen.add((c[2], c[3]))
            for c in best:
                if len(chosen) >= a.max:
                    break
                if c not in chosen:
                    chosen.append(c)
            for rank, (tr, _time, test, mode, line, cls, desc) in enumerate(sorted(chosen)):
                t.write(f'{uid(key)}\t{rank}\t{tr}\t{test}\t{mode}\t{line}\t{cls}\t{desc}\n')
            u.write('\t'.join([uid(key), *key, str(units[key]['survived']), str(len(chosen))]) + '\n')
    print(f'results {len(results)}, without an origin {no_origin}; open units of the peeled classes {len(opened)}; written {len(keys)}')
    print('open units by state and class:', dict(collections.Counter(k[1] for k in units if state[k] == 'open').most_common()))
    return 0


if __name__ == '__main__':
    sys.exit(main())
