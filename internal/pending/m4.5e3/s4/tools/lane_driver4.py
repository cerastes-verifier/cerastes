"""viper_mutate.py's mutants and verdicts (its own functions, unchanged), with two changes of HOW they run:
(1) each mutant is run on the Viper with the bodies of the other methods removed (abstract methods; lines kept, so the map holds): Silicon verifies
    methods one by one, so only the mutated method, and for a contract clause its callers, can answer differently.  The base of that pruned text is run once.
(2) order: rows whose shape the pre-part corpus (S/base/vpr, f7956220ce) does not hold first, then quantifier rows of an older shape.
A dropped body check of a method whose base has no error is recorded `trivial` without a run (it can only survive).  Results: mut/all.jsonl."""
import concurrent.futures, dataclasses, json, os, pathlib, random, re, sys, threading, time
W = pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3')
S = W / 'build/m4.5e3/s4'
M = S / 'mutator-lane'
sys.path.insert(0, str(W / 'scripts'))
import viper_mutate as vm
rt = vm.rt
rt.install_stop_handlers()

DROP = frozenset({'assert-dropped', 'clause-dropped', 'conjunct-dropped', 'exhale-dropped', 'amount-raised'})
WEAK = frozenset({'bound-widened', 'guard-true'})
env = vm.silicon_env()
work = M / 'tmp/work'
work.mkdir(parents=True, exist_ok=True)
known = vm.known_shapes(S / 'base/vpr')
out = M / 'mut/all.jsonl'
lock = threading.Lock()
END = time.time() + float(sys.argv[1])

def record(**k):
    with lock, open(out, 'a') as f:
        f.write(json.dumps(k) + '\n')

done = set()
for f in (M / 'mut').glob('*.jsonl'):
    for l in open(f):
        r = json.loads(l)
        done.add((os.path.basename(r['test']), r['cls'], r['line'], r['desc']))

class Method:
    def __init__(self, name, head, open_, close):
        self.name, self.head, self.open, self.close = name, head, open_, close

def methods(lines):
    res, i = [], 0
    while i < len(lines):
        m = re.match(r'method (\w+)\(', lines[i])
        if m:
            j = i + 1
            while j < len(lines) and lines[j] != '{' and not re.match(r'(method|function|predicate|domain|field)\b', lines[j]):
                j += 1
            if j < len(lines) and lines[j] == '{':
                k = lines.index('}', j)
                res.append(Method(m.group(1), i + 1, j + 1, k + 1))
                i = k + 1
                continue
            res.append(Method(m.group(1), i + 1, None, j))
        i += 1
    return res

items = []
cases = {}
order = (M / 'files.txt').read_text().split()
for fi, name in enumerate(order):
    case = vm.load_case(W / f'tests/memory/negative/{name}.c', M / 'vpr', DROP | WEAK)
    if isinstance(case, str):
        print(name, case, flush=True)
        continue
    case.ms = methods(case.lines)
    cases[name] = case
    targets, measures = vm.row_targets(case, DROP | WEAK, 'expected')
    muts = vm.generate(case.lines, targets, DROP | WEAK, measures=measures, positive=not case.expected)
    for mi, mut in enumerate(muts):
        row = case.lines[mut.line - 1].strip()
        new = vm.shape(row) not in known
        quant = bool(re.search(r'hvq_|forall q', row))
        if mut.cls in DROP:
            phase = 0 if new else (1 if quant else 3)
        else:
            phase = 2 if new else 4
        if (os.path.basename(case.test), mut.cls, mut.line, mut.desc) in done:
            continue
        items.append((phase, fi, mi, name, mut, new))
items.sort(key=lambda x: x[:3])
import collections
print('queue', sorted(collections.Counter(i[0] for i in items).items()), flush=True)

# (3) from driver3: one mutant per (file, family of row, leaf) first, then the second of each, and so on; a raised amount on a body `assert` (a
# stronger row) and rows behind a `goto` (dead) are left out.
import fam
rank = collections.Counter()
kept = []
for it in items:
    phase, fi, mi, name, mut, new = it
    case = cases[name]
    r = dict(test=case.test, line=mut.line, cls=mut.cls)
    f = fam.family(r)
    row = case.lines[mut.line - 1].strip()
    if f[0] == 'no-entry' or f[2] == 'dead' or (mut.cls == 'amount-raised' and row.startswith('assert ')) or phase > 1:
        continue
    leaf = tuple(sorted(set(re.findall(r'member\(loc\(block_of\([^()]*\), q0\), (\d+)\)', row))))
    k = (name, f, leaf, mut.cls)
    rank[k] += 1
    # within a rank: Commit 4's files take turns with Commit 3's, so that a cut run holds both
    turn = order.index(name) if not name.startswith('forall_struct_old_loop') else 4 * (order.index(name) - order.index('forall_struct_old_loop_wrong')) + 2
    ran = {d[0] for d in done}
    kept.append(((rank[k], (W / f"tests/memory/negative/{name}.c").name in ran, turn, mi), it))
kept.sort(key=lambda x: x[0])
items = [it for _k, it in kept]
print('reordered', len(items), 'first-of-family', sum(1 for k, _ in kept if k[0] == 1), flush=True)

bases, base_locks = {}, collections.defaultdict(threading.Lock)

def pruned(case, lines, keep):
    t = list(lines)
    for m in case.ms:
        if m.open and m.name not in keep:
            for n in range(m.open, m.close + 1):
                t[n - 1] = ''
    return '\n'.join(t)

def keepset(case, mut):
    for m in case.ms:
        end = m.close
        if m.head <= mut.line <= end:
            keep = {m.name}
            if m.open is None or mut.line < m.open:
                pat = re.compile(r'\b' + m.name + r'\(')
                keep |= {o.name for o in case.ms if o.open and any(pat.search(case.lines[n]) for n in range(o.open, o.close))}
            return m, frozenset(keep)
    return None, frozenset(m.name for m in case.ms)

def base_of(name, keep):
    case = cases[name]
    k = (name, keep)
    with base_locks[k]:
        if k not in bases:
            p = work / f'c{len(bases)}_{threading.get_ident()}.vpr'
            p.write_text(pruned(case, case.lines, keep))
            run = vm.run_silicon(p, env, jvm_opts=vm.JVM_OPTS)
            p.unlink()
            mapped, problems = vm.map_errors(run.errors, case.rows)
            bad = run.problem if run.problem and not run.errors else ('; '.join(problems) if problems else
                  f'pruned base reports more than expected: {sorted((mapped - case.expected).elements())}' if mapped - case.expected else '')
            bases[k] = (mapped, bad)
            record(test=case.test, mode='c23', cls='base', line=0, desc='pruned base ' + ','.join(sorted(keep)), kind='invalid' if bad else 'same',
                   cpu=run.cpu, wall=run.wall, detail=bad or str(sorted((c, n) for c, _f, n in mapped.elements())), text='', new=False, method='', phase=-1)
        return bases[k]

def one(it):
    phase, fi, mi, name, mut, new = it
    if time.time() > END or (M / 'STOP').exists():
        return
    case = cases[name]
    meth, keep = keepset(case, mut)
    mapped, bad = base_of(name, keep)
    common = dict(test=case.test, mode='c23', cls=mut.cls, line=mut.line, desc=mut.desc, text=case.lines[mut.line - 1].strip(), new=new,
                  method=meth.name if meth else '', phase=phase)
    if bad:
        record(kind='invalid', detail='pruned base: ' + bad, cpu=0, wall=0, **common)
        return
    body = meth is not None and meth.open is not None and mut.line > meth.open
    if not mapped and body and mut.cls in ('assert-dropped', 'amount-raised', 'bound-widened', 'guard-true'):
        record(kind='trivial', detail='the method has no error in the base', cpu=0, wall=0, **common)
        return
    text, _map = vm.apply_mutant(case.lines, case.map_text, mut)
    p = work / f'm{fi}_{mi}.vpr'
    p.write_text(pruned(case, text.split('\n'), keep))
    run = vm.run_silicon(p, env, jvm_opts=vm.JVM_OPTS)
    kind, detail = vm.judge(mapped, run, case.rows)
    if kind == 'verified':
        (M / 'out' / f'VERIFIED_{name}_{mi}.vpr').write_text(p.read_text())
    p.unlink()
    record(kind=kind, detail=detail, cpu=run.cpu, wall=run.wall, **common)

with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool:
    for f in [pool.submit(one, it) for it in items]:
        f.result()
print('done', flush=True)
