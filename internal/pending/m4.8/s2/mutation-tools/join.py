#!/usr/bin/env python3
"""The peel's records with their origins, and its numbers.  No Silicon.

usage: join.py RECORDS_DIR UNITS.tsv [--origins origins.tsv] [--out DIR]
Writes explained.tsv (unit, class of explanation, test, mode, depth, the row R and each row in front of it: origin, Viper line, C line, category,
text) and open-units.tsv (unit, state, how each candidate ended); prints the counts."""
import argparse
import collections
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
W = HERE.parents[4]
sys.path.insert(0, str(HERE.parent))
sys.path.insert(1, str(W / 'scripts'))
import bymessage as bm  # noqa: E402


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('records', type=Path)
    ap.add_argument('units', type=Path)
    ap.add_argument('--origins', type=Path, default=W / 'build/m4.8/s2/origin/origins.tsv')
    ap.add_argument('--out', type=Path)
    a = ap.parse_args()
    units = {x[0]: x for x in (line.split('\t') for line in a.units.read_text().split('\n') if line)}
    records = [json.loads(p.read_text()) for p in sorted(a.records.glob('*.json')) if p.stem in units]
    wanted = {(r['found']['test'], r['found']['mode']) for r in records if r['found']}
    origins = bm.read_origins(a.origins, wanted)
    out = a.out or a.records.parent
    out.mkdir(parents=True, exist_ok=True)

    def origin(test, mode, line):
        return origins.get((test, mode, line), ('?', ''))[0]

    def reports(rs):
        return ';'.join(f'{c}@L{n}' for c, _f, n in rs)

    states = collections.Counter(r['state'] for r in records)
    ends = collections.Counter()
    depth = collections.Counter()
    with (out / 'explained.tsv').open('w') as ex, (out / 'open-units.tsv').open('w') as op:
        for r in records:
            u = units[r['uid']]
            key = '\t'.join(u[1:5])
            f = r['found']
            if f:
                depth[f['depth']] += 1
                front = ' ++ '.join(f"{origin(f['test'], f['mode'], x['line'])} V{x['line']} {reports(x['report'])} {'(behind R) ' if x.get('behind') else ''}{x['row'][:160]}" for x in f['front'])
                ex.write(f"{key}\t{r['state']}\t{f['test']}\t{f['mode']}\t{f['depth']}\tR: {origin(f['test'], f['mode'], f['line'])} V{f['line']} "
                         f"{reports(f['row_report'])} {f['row'][:160]}\tlost {f['lost'][0]}@L{f['lost'][2]}\tF: {front}\n")
            else:
                for t in r['tried']:
                    ends[t['end']] += 1
                op.write(f"{key}\t{r['state']}\t" + '; '.join(
                    f"{t['test']} V{t['line']} {t['end']}" + (' (R reports)' if t.get('row_reported') else '') for t in r['tried']) + '\n')
    found = [r['found'] for r in records if r['found']]
    print(f"explained: {sum(not any(x.get('behind') for x in f['front']) for f in found)} by rows in front only, "
          f"{sum(any(x.get('behind') for x in f['front']) for f in found)} only with a row behind R dropped too; "
          f"rows dropped beside R: {dict(sorted(collections.Counter(len(f['front']) for f in found).items()))}")
    n = len(records)
    stats = collections.Counter()
    for r in records:
        for k, v in r['stats'].items():
            stats[k] += v
        stats['seconds'] += r['seconds']
    print(f'units {n} of {len(units)}: {dict(states)}')
    print(f'depth of the explanations (rows dropped in front counted by rounds): {dict(sorted(depth.items()))}')
    print(f'how the candidates of the unexplained units ended: {dict(ends)}')
    print(f"candidates tried {sum(len(r['tried']) for r in records)}; silicon runs {stats['silicon']}, cached {stats['cached']}; "
          f"new runs' wall {stats['wall']:.0f} s, cpu {stats['cpu']:.0f} s; sum of unit wall {stats['seconds']:.0f} s")
    return 0


if __name__ == '__main__':
    sys.exit(main())
