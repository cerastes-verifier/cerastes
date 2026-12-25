import json, sys, pathlib, collections
W = pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14')
sys.path.insert(0, str(W / 'scripts'))
import viper_mutate as vm
L = W / 'build/s14/s1/test-mutator-d/lane'
classes = frozenset(vm.WALK_CLASSES)
ran = [json.loads(x) for x in (L / 'walk-mutants.jsonl').read_text().splitlines()]
kind = {(r['test'], r['cls'], r['line']): r['kind'] for r in ran if r['cls'] != 'base'}
now = set()
for path in (L / 'list.txt').read_text().split():
    case = vm.load_case(W / path, L / 'vpr', classes)
    if isinstance(case, str):
        continue
    now |= {(case.test, m.cls, m.line) for m in vm.walk_mutants(case.lines, classes, not case.expected)}
gone = sorted(set(kind) - now)
print('before', len(kind), 'now', len(now), 'added', len(now - set(kind)), 'gone', len(gone), dict(collections.Counter((c, kind[t, c, l]) for t, c, l in gone)))
for t, c, l in gone:
    print('  ', t.split('/memory/')[1][:-2], c[5:], l)
