"""Hand mutants of Part W's own rows (record 0078 line 154): for each must-fail test and each row kind (classify.py), every
row of that kind dropped at once, Silicon run, judged as the lane judges (killed: the expected errors are not the ones reported).
usage: hand.py [-j N] <test>...   (.vpr in mut-w/vpr)"""
import collections
import concurrent.futures as cf
import json
import os
import sys
from pathlib import Path

W = Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15')
sys.path.insert(0, str(W / 'scripts'))
sys.path.insert(0, str(Path(__file__).resolve().parent))
import classify  # noqa: E402
import viper_mutate as vm  # noqa: E402

M = Path(__file__).resolve().parent
TMP = M / 'tmp' / 'hand'
env = vm.silicon_env()


class Row:
    def __init__(self, test, mode, line):
        self.test, self.mode, self.line = test, mode, line


def kinds(case):
    out = collections.defaultdict(set)
    for n, text in enumerate(case.lines, 1):
        t = text.strip()
        if not t.startswith(('assert', 'invariant')):
            continue
        k = classify.kind_of(Row(case.test, case.mode, n), t)
        if k is not None:
            out[k].add(n)
    # the atom's groups together: all of the entry's rows, all of the back edge's
    for name, pref in (('ALL entry rows', 'entry-'), ('ALL back-edge rows', 'in-or-after-')):
        both = set().union(*[v for k, v in out.items() if k.startswith(pref)], set())
        if both:
            out[name] = both
    held = set().union(*[v for k, v in out.items() if 'held (aw > none)' in k], set())
    if held:
        out['ALL held rows (inv and back and entry)'] = held
    return out


def positive_case(test):
    rel = vm.rt.rel(Path(test))
    for mode in ('c23', 'c++20'):
        base = M / 'vpr' / f'{rel}.{mode}.vpr'
        if base.is_file():
            text = base.read_text()
            map_text = Path(str(base) + '.map').read_text()
            return vm.Case(rel, mode, text.split('\n'), map_text, vm.parse_map(map_text), vm.Counts())
    return 'no kept Viper'


def one(job):
    case, kind, lines, n = job
    mut = vm.lm.Mutant('assert-dropped', min(lines), kind, drops=set(lines))
    text, map_text = vm.apply_mutant(case.lines, case.map_text, mut)
    path = TMP / f'{Path(case.test).stem}_{n}.vpr'
    path.write_text(text)
    run = vm.run_silicon(path, env)
    k, detail = vm.judge(case.expected, run, vm.parse_map(map_text))
    return case.test, kind, len(lines), k, detail


def main(argv):
    jobs_n = 4
    if argv[0] == '-j':
        jobs_n, argv = int(argv[1]), argv[2:]
    TMP.mkdir(parents=True, exist_ok=True)
    jobs = []
    for t in argv:
        case = positive_case(t) if '/negative/' not in t else vm.load_case(Path(t), M / 'vpr')
        if isinstance(case, str):
            print('SKIP', t, case)
            continue
        for kind, lines in sorted(kinds(case).items()):
            jobs.append((case, kind, lines, len(jobs)))
    print(len(jobs), 'mutants', flush=True)
    log = M / os.environ.get('HAND_LOG', 'hand.jsonl')
    done = {}
    if log.exists():
        for line in log.read_text().splitlines():
            r = json.loads(line)
            done[(r[0], r[1])] = tuple(r)
    res = [done[(j[0].test, j[1])] for j in jobs if (j[0].test, j[1]) in done]
    todo = [j for j in jobs if (j[0].test, j[1]) not in done]
    print(len(todo), 'to run', flush=True)
    with cf.ThreadPoolExecutor(jobs_n) as ex, log.open('a') as out:
        for f in cf.as_completed([ex.submit(one, j) for j in todo]):
            r = f.result()
            res.append(r)
            out.write(json.dumps(r) + '\n')
            out.flush()
    by = collections.defaultdict(lambda: [[], []])
    for test, kind, count, verdict, detail in res:
        short = ('+' if '/negative/' not in test else '') + Path(test).name.replace('const_mem_loop_owns_', '').replace('.c', '')
        killed = verdict not in ('same', 'invalid')
        by[kind][0 if killed else 1].append(f'{short}' + (f'[{verdict}]' if killed or verdict == 'invalid' else ''))
    for kind, (k, s) in sorted(by.items()):
        print(f'\n## {kind}: killed by {len(k)}, survives in {len(s)}')
        print('  killed:', ' '.join(k))
        print('  survives:', ' '.join(s))
    for test, kind, count, verdict, detail in res:
        if verdict != 'same':
            print('DETAIL', Path(test).name, '|', kind, '|', verdict, detail[:200])


if __name__ == '__main__':
    main(sys.argv[1:])
