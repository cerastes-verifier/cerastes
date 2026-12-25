# the two conjuncts of a K2 give-back's condition (record item 7): `w_r_N && ` dropped, `&& perm(P(w_c_N)) >= write` dropped; one mutant per give-back and conjunct
import concurrent.futures, json, pathlib, re, sys, collections
W = pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14')
sys.path.insert(0, str(W / 'scripts'))
import viper_mutate as vm  # noqa: E402
L = W / 'build/s14/s2/test-mutator-b/lane'
D = W / 'build/s14/s2/test-mutator-c'
WR = re.compile(r'^(\s*if \(\()w_r_(\d+) && ')
FULL = re.compile(r' && \(perm\(P_\w+\(w_c_\d+\)\) >= write\)')
tests = [t for t in (L / 'list.txt').read_text().split() if pathlib.Path(t).name.startswith('pred_walk_')]
cases = [c for c in (vm.load_case(W / t, L / 'vpr', frozenset(vm.WALK_CLASSES)) for t in tests) if not isinstance(c, str)]
work, unmatched = [], collections.Counter()
for case in cases:
    for i, line in enumerate(case.lines):
        if not re.match(r'\s*if \(.*w_r_\d+ && .*--\*', line):
            continue
        a, n = re.subn(r'\bw_r_\d+ && ', '', line, count=1)
        work.append((case, i, a, 'w_r') if n else None)
        b, n = FULL.subn('', line, count=1)
        if n:
            work.append((case, i, b, 'held'))
        else:
            unmatched['held'] += 1
work = [w for w in work if w]
print(len(cases), 'cases,', dict(collections.Counter(w[3] for w in work)), 'unmatched', dict(unmatched))
if '--show' in sys.argv:
    c, i, new, k = work[1]
    print(c.lines[i][:200]); print(c.lines[i][-200:]); print(new[-200:]); raise SystemExit
env = vm.silicon_env()
tmp = D / 'tmp' / 'gdrop'
tmp.mkdir(parents=True, exist_ok=True)
def one(w):
    case, i, new, k = w
    lines = list(case.lines)
    lines[i] = new
    p = tmp / (re.sub(r'\W', '_', case.test) + f'_{k}_{i}.vpr')
    p.write_text('\n'.join(lines))
    run = vm.run_silicon(p, env, jvm_opts=vm.JVM_OPTS)
    p.unlink()
    kind, detail = vm.judge(case.expected, run, case.rows)
    return {'test': case.test, 'conjunct': k, 'line': i + 1, 'kind': kind, 'detail': detail}
with concurrent.futures.ThreadPoolExecutor(6) as pool:
    res = list(pool.map(one, work))
(D / 'gdrop.jsonl').write_text(''.join(json.dumps(r) + '\n' for r in res))
for k in ('w_r', 'held'):
    rs = [r for r in res if r['conjunct'] == k]
    print(f"== {k}: {len(rs)} mutants, {sum(r['kind'] not in ('same', 'invalid') for r in rs)} killed, {sum(r['kind'] == 'same' for r in rs)} survivors, {sum(r['kind'] == 'invalid' for r in rs)} invalid")
    for r in rs:
        if r['kind'] != 'same':
            print('  ', r['kind'], r['test'].split('tests/memory/')[1], r['line'], r['detail'][:100])
