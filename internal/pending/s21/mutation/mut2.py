"""The new rows of record 0087 items 4 and 7 only, over viper_mutate.py's runner and judge.  Per test: one run of the unmutated Viper (its failing
rows), then: item 7's rows (dropped, `true`, guard false, and all of them dropped together), the carried ghosts `lpb_`/`lob_` (each conjunct and
each assignment dropped), and the failing rows of the loop's sites (dropped).  A pool that follows the lane's rule: 12 runs until 05:00 UTC, 4 after.
Resumable: a (test, class, line) already in out/results.jsonl is not run again.  A file STOP starts no further run."""
import concurrent.futures, dataclasses, json, os, re, sys, threading, time
from pathlib import Path
D = Path(__file__).resolve().parent
sys.path.insert(0, str(D / 'tree/scripts'))
import viper_mutate as vm
import lint_mutate as lm

I7 = 'does not hold before that atom'
LOOP = re.compile(r'this loop|the loop|an iteration of')
GHOST_INV = re.compile(r'^\s*invariant l[po]b_')
GHOST_SET = re.compile(r'^\s*l[po]b_\S+ :=')
vm.rt.install_stop_handlers()
env = vm.silicon_env()
out = D / 'out'; out.mkdir(exist_ok=True); work = D / 'tmp'; work.mkdir(exist_ok=True)
res_path = out / 'results.jsonl'
done = {}
if res_path.is_file():
    for l in res_path.read_text().split('\n'):
        if l:
            r = json.loads(l); done[(r['test'], r['cls'], r['line'])] = r
lock, gate, running = threading.Lock(), threading.Condition(), [0]

def limit():
    h = time.gmtime().tm_hour
    return 4 if 5 <= h < 21 else 12

def silicon(path):
    with gate:
        while running[0] >= limit():
            gate.wait(5)
        running[0] += 1
    try:
        return vm.run_silicon(path, env, timeout=420, jvm_opts=vm.JVM_OPTS)
    finally:
        with gate:
            running[0] -= 1; gate.notify()

def record(r):
    with lock:
        with res_path.open('a') as f:
            f.write(json.dumps(r) + '\n')

def run_one(job):
    case, cls, line, desc, drops, edits = job
    key = (case.test, cls, line)
    if key in done or (D / 'STOP').exists():
        return
    stem = re.sub(r'\W', '_', f'{case.test}_{cls}_{line}')
    path = work / f'{stem}.vpr'
    if cls == 'base':
        path.write_text('\n'.join(case.lines))
    else:
        text, _ = vm.apply_mutant(case.lines, case.map_text, lm.Mutant(cls, line, desc, drops=drops, edits=edits))
        path.write_text(text)
    run = silicon(path)
    path.unlink(missing_ok=True)
    r = dict(test=case.test, mode=case.mode, cls=cls, line=line, desc=desc, wall=round(run.wall, 1), fail=[])
    if run.problem and not run.errors:
        r.update(kind='invalid' if not run.problem.startswith('timed out') else 'not-measured', detail=run.problem)
    elif cls == 'base':
        mapped, problems = vm.map_errors(run.errors, case.rows)
        ok = not problems and mapped == case.expected
        r.update(kind='same' if ok else 'base-differs', detail='; '.join(problems) if problems else str(sorted(mapped.elements())),
                 fail=sorted({e.line for e in run.errors if e.line}))
    else:
        kind, detail = vm.judge(case.base_mapped, run, case.rows)
        r.update(kind=kind, detail=detail)
    record(r)
    with lock:
        done[key] = r

def jobs_of(case, base):
    lines = case.lines
    out_ = []
    i7 = sorted({x.vpr_line for x in case.rows if I7 in x.message and x.category != 'internal'})
    whiles = [n for n, l in enumerate(lines, 1) if re.match(r'^\s*while \(', l)]
    for n in i7:
        m = vm.CHECK_LINE_RE.match(lines[n - 1])
        ind, kw, body = m.groups()
        assert kw == 'assert', lines[n - 1][:80]
        out_.append((case, 'i7-drop', n, 'item 7 row dropped', {n}, {}))
        out_.append((case, 'i7-true', n, 'item 7 row `assert true`', set(), {n: f'{ind}assert true'}))
        top = vm.top_level(body, '==>')
        if top:
            out_.append((case, 'i7-guardfalse', n, 'item 7 row, guard false', set(), {n: f'{ind}assert false ==> {body[body.index('==>', top[0]) + 3:].strip()}'}))
    if len(i7) > 1:
        out_.append((case, 'i7-dropall', i7[0], f'all {len(i7)} item 7 rows dropped', set(i7), {}))
    for n, l in enumerate(lines, 1):
        if GHOST_INV.match(l):
            out_.append((case, 'ghost-conjunct', n, l.strip()[:20], {n}, {}))
        elif GHOST_SET.match(l):
            place = 'entry' if whiles and n < whiles[0] else 'back'
            out_.append((case, 'ghost-assign', n, f'{l.split()[0]} ({place})', {n}, {}))
    if 'owning_field' in case.test or 'held_twice' in case.test:
        fail = set(base['fail'])
        for n in vm.check_rows(lines, case.rows, None, case.test):
            ms = [r for r in case.rows if r.vpr_line == n and r.category != 'internal' and LOOP.search(r.message)]
            if ms and n in fail:
                out_.append((case, 'site-drop', n, ms[0].message, {n}, {}))
    return out_

def main():
    tests = (D / sys.argv[1]).read_text().split()
    cases = []
    for t in tests:
        c = vm.load_case(D / 'tree' / t, D / 'vpr')
        if '/negative/' not in t:
            # a right program: the case is its verifying Viper (load_case takes a `verified` test only for the walk classes)
            f = D / 'vpr' / f'{t}.c23.vpr'
            text = f.read_text(); mt = Path(str(f) + '.map').read_text()
            c = vm.Case(t, 'c23', text.split('\n'), mt, vm.parse_map(mt), vm.Counts())
        if isinstance(c, str):
            record(dict(test=t, mode='', cls='base', line=0, desc='', wall=0, fail=[], kind='skipped', detail=c)); continue
        c.base_mapped = c.expected
        cases.append(c)
    with concurrent.futures.ThreadPoolExecutor(12) as pool:
        list(pool.map(run_one, [(c, 'base', 0, 'unmutated', set(), {}) for c in cases]))
        jobs = []
        for c in cases:
            b = done.get((c.test, 'base', 0))
            if b and b['kind'] == 'same':
                jobs += [j for j in jobs_of(c, b) if '/negative/' in c.test or (j[1] == 'ghost-conjunct' and '==>' in c.lines[j[2] - 1][:40])]
        dur = {c.test: done[(c.test, 'base', 0)]['wall'] for c in cases if (c.test, 'base', 0) in done}
        order = {'i7': 0, 'ghost': 1, 'site': 2}
        jobs.sort(key=lambda j: (order[j[1].split('-')[0]], dur.get(j[0].test, 0)))
        print(len(jobs), 'mutants', flush=True)
        (out / 'count').write_text(f'{len(jobs)}\n')
        list(pool.map(run_one, jobs))
    (out / 'DONE').write_text('done\n')

main()
