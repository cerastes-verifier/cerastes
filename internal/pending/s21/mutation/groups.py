"""Group mutants of record 0087 item 5's loop rows: at each place, drop every union of the cells (single|joined) x (values|live) together.
Run in the lane directory: python3 groups.py <out.jsonl>."""
import concurrent.futures, itertools, json, os, sys
from pathlib import Path
M = Path('/lane/mut-M1')
sys.path.insert(0, str(M / 'tree/scripts'))
import viper_mutate as vm
NEW = 'may have kept part of it'
env = vm.silicon_env()
work = M / 'tmp/groups'
work.mkdir(parents=True, exist_ok=True)
jobs = []
for t in (sys.argv[2:] or (M / 'order.lst').read_text().split()):
    case = vm.load_case(M / 'tree' / t, M / 'vpr')
    assert not isinstance(case, str), case
    loop = sorted({r.vpr_line for r in case.rows if NEW in r.message})
    cells = {}
    for n in loop:
        cl = [r.line for r in case.rows if NEW in r.message]
        assert len(set(cl)) == 2, (t, set(cl))
        place = 'entry' if min(r.line for r in case.rows if r.vpr_line == n and NEW in r.message) == min(cl) else 'back-edge'
        row = case.lines[n - 1]
        kind = 'joined' if ' && ' in row and row.count('acc(') > 1 else 'single'
        cells.setdefault(place, {}).setdefault(f'{kind}-{"live" if "lvloc(" in row else "values"}', []).append(n)
    for place, c in cells.items():
        seen = set()
        for k in range(1, len(c) + 1):
            for combo in itertools.combinations(sorted(c), k):
                drop = sorted(x for name in combo for x in c[name])
                jobs.append((case, place, '+'.join(combo), drop))
def one(a):
    i, (case, place, what, drop) = a
    text, map_text = vm.apply_mutant(case.lines, case.map_text, vm.lm.Mutant('assert-dropped', drop[0], what, drops=set(drop)))
    p = work / f'g{i}.vpr'
    p.write_text(text)
    run = vm.run_silicon(p, env, jvm_opts=vm.JVM_OPTS)
    p.unlink()
    kind, detail = vm.judge(vm.Counts(case.expected), run, case.rows)
    return dict(test=case.test, place=place, what=what, rows=len(drop), kind=kind, detail=detail)
print(len(jobs), 'group mutants', flush=True)
with concurrent.futures.ThreadPoolExecutor(4) as pool, open(sys.argv[1], 'w') as out:
    for r in pool.map(one, list(enumerate(jobs))):
        out.write(json.dumps(r) + '\n'); out.flush()
print('DONE')
