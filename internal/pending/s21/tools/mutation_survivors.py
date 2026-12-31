"""Read the lane's results: counts by class and verdict, the survivors grouped by (class, folded row shape), and the groups
that no test kills (a group is the class and the shape of the row, so a row that one test cannot exercise and another does is
not listed as unkilled)."""
import collections
import json
import sys
from pathlib import Path

sys.path.insert(0, '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s21/scripts')
import viper_mutate as vm  # noqa: E402

M = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else Path(__file__).resolve().parent  # the lane directory, with out/
rows = []
for f in sorted((M / 'out').glob('*.jsonl')):
    for line in f.read_text().splitlines():
        rows.append(vm.Result(**json.loads(line)))
rows = [r for r in rows if r.cls != 'base' or r.verdict != 'survivor']
print('files', len(list((M / 'out').glob('*.jsonl'))), 'mutants', len(rows))
print(collections.Counter((r.verdict) for r in rows))
table = collections.Counter((r.cls, r.verdict) for r in rows)
for cls in sorted({r.cls for r in rows}):
    print(f'{cls:20} killed {table[cls, "killed"]:5} survivor {table[cls, "survivor"]:5} invalid {table[cls, "invalid"]:4}')
groups = collections.defaultdict(list)
for r in rows:
    groups[(r.cls, vm.shape(r.row or r.desc))].append(r)
unkilled = {k: v for k, v in groups.items() if not any(x.verdict == 'killed' for x in v)}
print('groups', len(groups), 'unkilled', len(unkilled))
with (M / 'unkilled.txt').open('w') as out:
    for (cls, shape), v in sorted(unkilled.items(), key=lambda kv: (kv[0][0], -len(kv[1]))):
        x = v[0]
        tests = sorted({Path(y.test).name for y in v})
        out.write(f'## {cls} x{len(v)} [{", ".join(tests[:4])}{" .." if len(tests) > 4 else ""}]\n')
        out.write(f'{x.desc} | L{x.line} {x.kind} {x.detail[:200]}\n{(x.row or "")[:400]}\n')
inval = [r for r in rows if r.verdict == 'invalid']
for r in inval[:10]:
    print('INVALID', Path(r.test).name, r.cls, r.line, r.detail[:200])
