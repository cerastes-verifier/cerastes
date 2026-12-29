"""The kinds of the count's own check rows over all files, and which kinds no mutant run lost or verified.
kinds.py [--list]   : print the unexercised kinds with their instances
kinds.py lint <dir> : lint (the lint_viper.py of <dir>) the drop of every instance of an unexercised kind; lint/kinds.jsonl"""
import collections, concurrent.futures, json, os, pathlib, re, subprocess, sys
M = pathlib.Path(__file__).resolve().parent
cmd = sys.argv[1] if len(sys.argv) > 1 else '--list'
arg = sys.argv[2] if len(sys.argv) > 2 else ''
import lane  # noqa: E402
vm = lane.vm


def kind_of(case, n):
    m = lane.meth_of(case, n)
    cat, msg, _c = lane.message(case, n)
    stmt = case.lines[n - 1].strip().split(' ', 1)[0]
    return ('wf' if m and m.name.endswith('__wf') else 'body', stmt, cat, msg)


import kinds_own  # noqa: E402


def own(case, p, n):
    return kinds_own.own(lane, case, p, n)


rows = collections.defaultdict(list)
for p in lane.FILES:
    case = lane.load(p)
    for n in vm.check_rows(case.lines, case.rows, None, case.test):
        if lane.dead(case, n):
            continue
        if own(case, p, n):
            rows[kind_of(case, n)].append((p, n))

killed = collections.defaultdict(set)
ran = collections.defaultdict(collections.Counter)
for f in (M / 'mut').glob('*.jsonl'):
    for r in map(json.loads, open(f)):
        if r['cls'] not in ('clause-dropped', 'assert-dropped', 'conjunct-dropped'):
            continue
        p = next(p for p in lane.FILES if p.name == r['test'])
        case = lane.load(p)
        if not own(case, p, r['line']):
            continue
        k = kind_of(case, r['line'])
        ran[k][r['kind']] += 1
        if r['kind'] in ('lost', 'verified') or (r['kind'] == 'new' and r['positive']):
            killed[k].add(r['test'])

unex = {k: v for k, v in rows.items() if not killed[k]}
print('count-row kinds', len(rows), 'with a kill', len(rows) - len(unex), 'without', len(unex))
if cmd == '--list':
    for k, v in sorted(unex.items()):
        print(k, '| rows', len(v), 'runs', dict(ran[k]), '|', ' '.join(f'{lane.short(p)}:{n}' for p, n in v[:4]))
    if arg == 'all':
        print('--- exercised')
        for k, v in sorted(rows.items()):
            if k not in unex:
                print(k, '| rows', len(v), 'killed by', sorted(lane.short(M / x) for x in killed[k])[:3])
    sys.exit(0)

scripts = pathlib.Path(arg)
(M / 'lint').mkdir(exist_ok=True)
out = M / 'lint' / 'kinds.jsonl'
work = M / 'tmp' / 'lint'
work.mkdir(parents=True, exist_ok=True)
env = dict(os.environ, CERASTES_JOBS='1', TMPDIR=str(M / 'tmp'))


def lint_one(it):
    i, (k, p, n) = it
    case = lane.load(p)
    text, map_text = vm.apply_mutant(case.lines, case.map_text, vm.lm.Mutant('x', n, '', drops={n}))
    sub = work / str(i)
    sub.mkdir(exist_ok=True)
    f = sub / f'{p.name}.c23.vpr'
    f.write_text(text)
    pathlib.Path(str(f) + '.map').write_text(map_text)
    res = subprocess.run([sys.executable, str(scripts / 'lint_viper.py'), '-j', '1', str(f)], capture_output=True, text=True, env=env, timeout=900)
    f.unlink()
    pathlib.Path(str(f) + '.map').unlink()
    sub.rmdir()
    return dict(kind=k, test=p.name, line=n, rc=res.returncode, why=(res.stdout + res.stderr).strip().split('\n')[0][:300])


todo = [(k, p, n) for k, v in sorted(unex.items()) for p, n in v[:int(os.environ.get('PER_KIND', '6'))]]
with concurrent.futures.ThreadPoolExecutor(max_workers=int(os.environ.get('LINT_JOBS', '3'))) as pool, open(out, 'w') as o:
    for r in pool.map(lint_one, enumerate(todo)):
        o.write(json.dumps(r) + '\n')
by = collections.defaultdict(collections.Counter)
for r in map(json.loads, open(out)):
    by[tuple(r['kind'])][{0: 'CLEAN', 1: 'refused'}.get(r['rc'], 'error')] += 1
for k, c in sorted(by.items()):
    print(k, dict(c))
