#!/usr/bin/env python3
"""The targeted tests/long run: the units (record 0067 item 20; `bymessage.unit_key`) of the covering classes that a tests/long test mutates and
that no result kills.  Generation only, no Silicon.  Writes long-targets.tsv: test, mode, class, Viper line, description, unit number; at most
--per mutants of one unit, each from another test where there is one (the runner stops at a unit's first kill).

usage: long_groups.py --results all.jsonl [--origins origins.tsv] [--per 3]     (re-run it with the results at phase 1's end)"""
import argparse
import collections
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import bymessage as bm  # noqa: E402
vm = bm.vm

W = bm.W
BASE = W / 'build/m4.8/s1/base-wt'
VPR = W / 'build/m4.8/s1/base/vpr'


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--results', required=True, type=Path)
    ap.add_argument('--origins', type=Path)
    ap.add_argument('--by-caller', action='store_true')
    ap.add_argument('--per', type=int, default=3)
    ap.add_argument('--out', type=Path, default=HERE / 'long-targets.tsv')
    a = ap.parse_args()
    results = vm.load_results(a.results)
    long_tests = {(r, m) for f in (BASE / 'tests/long').rglob('*.c*') for r in [str(f.relative_to(BASE))] for m in ('c23', 'c++20', 'c17', 'c++23')}
    maps, origins = bm.Maps(VPR), bm.read_origins(a.origins, long_tests | {(r.test, r.mode) for r in results}, a.by_caller)
    units, _, _ = bm.read_units(results, maps, origins)
    killed = {k for k, u in units.items() if u['killed']}
    vm.rt.ROOT = BASE
    covering = frozenset(vm.CLASSES) - vm.STRENGTHENING
    found = collections.defaultdict(list)
    total, skipped, tests = 0, [], 0
    for src in sorted((BASE / 'tests/long').rglob('*')):
        if src.suffix not in ('.c', '.cpp'):
            continue
        exp = vm.rt.read_header(src)
        if isinstance(exp, vm.rt.HeaderError) or exp.kind != 'error':
            continue
        case = vm.load_case(src, VPR)
        if isinstance(case, str):
            skipped.append(f'{vm.rt.rel(src)}: {case}')
            continue
        tests += 1
        targets, measures = vm.row_targets(case, covering, 'expected')
        for m in vm.generate(case.lines, targets, covering, measures=measures, positive=not case.expected):
            total += 1
            r = vm.Result(case.test, case.mode, m.cls, m.line, m.desc, 'uncounted', 0.0, 0.0, '', case.lines[m.line - 1].strip())
            key = bm.unit_key(r, maps, origins)
            if key not in killed:
                found[key].append(r)
    rows = []
    for n, key in enumerate(sorted(found)):
        by_test = collections.OrderedDict()
        for r in found[key]:
            by_test.setdefault(r.test, []).append(r)
        picked = [rs[0] for rs in by_test.values()][:a.per]
        picked += [r for rs in by_test.values() for r in rs[1:]][:a.per - len(picked)]
        rows += [(r.test, r.mode, r.cls, str(r.line), r.desc, str(n)) for r in picked]
    a.out.write_text(''.join('\t'.join(x) + '\n' for x in rows))
    print(f'tests/long: {tests} must-fail tests, {total} covering mutants, {len(found)} units no result kills, {len(rows)} mutants to run'
          f' (at most {a.per} a unit){"" if origins else "; NO ORIGINS"}; skipped {len(skipped)}')
    for s in skipped[:10]:
        print('  skipped', s)
    print(dict(collections.Counter(x[0] for x in rows)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
