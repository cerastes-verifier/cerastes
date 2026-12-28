"""mutator-lane driver (M4.5e3 session 4): viper_mutate.py's mutants and verdicts (the copy of HEAD's scripts in ./scripts, so that an
edit of the tree's scripts cannot change them), run on the Viper with the bodies of the other methods removed (abstract methods; lines kept, so
the map holds; a contract clause keeps its callers' bodies).  Results: mut/<queue>.jsonl, one line per run as it comes; a mutant recorded
anywhere in mut/ or (with the same row text) by session 3's lane is not run again.
Use: driver.py <queue name> <seconds> <spec>...   spec = <test file name>[:drop|:weak|:all]  ;  `--list` as the name prints the queue only."""
import concurrent.futures, collections, json, os, pathlib, re, sys, threading, time

M = pathlib.Path(__file__).resolve().parent
S = M.parent
W = S.parent.parent.parent
P3 = W / 'internal/pending/m4.5e3/s3/lane'
sys.path.insert(0, str(M / 'scripts'))
import viper_mutate as vm  # noqa: E402

rt = vm.rt
rt.ROOT = pathlib.Path(os.environ.get('LANE_ROOT', W))
rt.install_stop_handlers()

DROP = frozenset({'assert-dropped', 'clause-dropped', 'conjunct-dropped', 'exhale-dropped', 'amount-raised'})
WEAK = frozenset({'bound-widened', 'guard-true'})
TMP = M / 'tmp'
work = TMP / 'work'
work.mkdir(parents=True, exist_ok=True)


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


def dead(case, n):
    """Whether the body row at line n stands behind a `goto` with no `label` between (never executed)."""
    for m in case.ms:
        if m.open and m.open < n <= m.close:
            stack = [False]
            for t in (x.strip() for x in case.lines[m.open - 1:n - 1]):
                if t.endswith('{') and t != '{':
                    stack.append(stack[-1])
                if t.startswith('}') and len(stack) > 1:
                    stack.pop()
                if re.match(r'goto \w+', t):
                    stack[-1] = True
                if re.match(r'label \w+', t):
                    stack[-1] = False
            return stack[-1]
    return False


def message(case, n):
    for r in case.rows:
        if r.vpr_line == n:
            return (r.category, re.sub(r'\d+', 'N', re.sub(r'`[^`]*`', '_', r.message)), r.line)
    return ('-', '-', 0)


cases = {}


def load(name):
    if name not in cases:
        if name.startswith('pos:'):
            rel = 'tests/memory/' + name[4:]
            base = M / 'vpr' / f'{rel}.c23.vpr'
            text, map_text = base.read_text(), pathlib.Path(str(base) + '.map').read_text()
            case = vm.Case(rel, 'c23', text.split('\n'), map_text, vm.parse_map(map_text), vm.Counts())
        else:
            case = vm.load_case(rt.ROOT / 'tests/memory/negative' / name, M / 'vpr', DROP | WEAK)
        if isinstance(case, str):
            print('SKIPPED', name, case, flush=True)
            cases[name] = None
        else:
            case.ms = methods(case.lines)
            cases[name] = case
    return cases[name]


def recorded():
    # keys are (test file's base name, class, line, description)
    done = set()
    for f in (M / 'mut').glob('*.jsonl'):
        for l in open(f):
            r = json.loads(l)
            if r['cls'] != 'base':
                done.add((os.path.basename(r['test']), r['cls'], r['line'], r['desc']))
    stale = 0
    for f in P3.glob('*.jsonl'):
        for l in open(f):
            r = json.loads(l)
            if r['cls'] == 'base':
                continue
            name = os.path.basename(r['test'])
            case = load(name)
            if case and r['line'] <= len(case.lines) and case.lines[r['line'] - 1].strip() == r.get('text', r.get('row')):
                done.add((name, r['cls'], r['line'], r['desc']))
            else:
                stale += 1
    return done, stale


def wf_lines(case):
    return [n for m in case.ms if m.name.endswith('__wf') for n in range(m.head, m.close + 1)]


def facts(case):
    """Every `requires` of an `f__wf` method that speaks of a quantifier's ghost (range, tie, keep), dropped: class `fact-dropped`."""
    return [vm.lm.Mutant('fact-dropped', n, f'line {n}: the ghost fact of `f__wf` dropped', drops={n})
            for n in wf_lines(case) if case.lines[n - 1].strip().startswith('requires ') and ('hvq_' in case.lines[n - 1] or 'hva_' in case.lines[n - 1])]


def mutants(name, classes, which=''):
    case = load(name)
    if case is None:
        return []
    if which == 'facts':
        return [(name, i, mut) for i, mut in enumerate(facts(case))]
    targets, measures = vm.row_targets(case, classes, 'expected')
    if which == 'wf':
        every = set(wf_lines(case))
        targets = sorted(set(targets) | {n for n in vm.check_rows(case.lines, case.rows, None, case.test) if n in every})
    out = []
    for i, mut in enumerate(vm.generate(case.lines, targets, classes, measures=measures, positive=not case.expected)):
        row = case.lines[mut.line - 1].strip()
        if mut.cls == 'amount-raised' and row.startswith('assert '):
            continue
        if dead(case, mut.line):
            continue
        out.append((name, i, mut))
    return out


def queue(specs):
    done, stale = recorded()
    items = []
    for spec in specs:
        if spec.startswith('@'):
            for name, cls, line, desc in json.loads(open(spec[1:]).read()):
                if (name, cls, line, desc) not in done:
                    items += [x for x in mutants(name, DROP | WEAK) if (x[2].cls, x[2].line, x[2].desc) == (cls, line, desc)]
            continue
        name, which = (spec.rsplit(':', 1) if spec.endswith((':drop', ':noex', ':ex', ':weak', ':all', ':wf', ':facts')) else (spec, ''))
        if name.startswith('pos') and which != 'facts':
            raise SystemExit('a `pos:` file takes :facts only')
        classes = {'drop': DROP, 'noex': DROP - {'exhale-dropped'}, 'ex': frozenset({'exhale-dropped'}), 'weak': WEAK, '': DROP,
                   'all': DROP | WEAK, 'wf': DROP - {'exhale-dropped'}, 'facts': frozenset()}[which]
        ms = [x for x in mutants(name, classes, which) if (os.path.basename(cases[name].test), x[2].cls, x[2].line, x[2].desc) not in done]
        # one mutant of each family of row first, so that a cut run holds every family of the file
        rank = collections.Counter()
        keyed = []
        for x in ms:
            fam = message(cases[name], x[2].line)[:2] + (x[2].cls,)
            rank[fam] += 1
            keyed.append((rank[fam], len(keyed), x))
        items += [x for _r, _n, x in sorted(keyed)]
    if any(x.endswith(':wf') for x in specs):
        # `f__wf` rows and ghost facts first, then the rows that hold a quantifier or a ghost, then the rest
        def tier(x):
            case = cases[x[0]]
            meth, _keep = keepset(case, x[2])
            row = case.lines[x[2].line - 1]
            if x[2].cls == 'fact-dropped' or (meth and meth.name.endswith('__wf')):
                return 0
            return 1 if re.search(r'hvq_|hva_|forall q', row) else 2
        items.sort(key=tier)
    return items, stale


def pruned(case, lines, keep):
    t = list(lines)
    for m in case.ms:
        if m.open and m.name not in keep:
            for n in range(m.open, m.close + 1):
                t[n - 1] = ''
    return '\n'.join(t)


def keepset(case, mut):
    for m in case.ms:
        if m.head <= mut.line <= m.close:
            keep = {m.name}
            if m.open is None or mut.line < m.open:
                pat = re.compile(r'\b' + m.name + r'\(')
                keep |= {o.name for o in case.ms if o.open and any(pat.search(case.lines[n]) for n in range(o.open, o.close))}
            return m, frozenset(keep)
    return None, frozenset(m.name for m in case.ms)


class Runner:
    def __init__(self, qname, seconds):
        self.out = M / 'mut' / f'{qname}.jsonl'
        self.lock = threading.Lock()
        self.end = time.time() + seconds
        self.bases, self.base_locks = {}, collections.defaultdict(threading.Lock)
        self.env = vm.silicon_env()
        self.env['TMPDIR'] = str(TMP)
        self.env['CERASTES_JAVA'] = str(M / 'java-capped')
        self.jvm = [*vm.JVM_OPTS, '-Xmx4g', '-XX:-UsePerfData', f'-Djava.io.tmpdir={TMP}']
        self.qname = qname
        self.count = collections.Counter()

    def record(self, **k):
        with self.lock, open(self.out, 'a') as f:
            f.write(json.dumps(k) + '\n')

    def silicon(self, text, tag):
        p = work / f'{self.qname}_{tag}.vpr'
        p.write_text(text)
        run = vm.run_silicon(p, self.env, timeout=900, jvm_opts=self.jvm)
        p.unlink()
        return run

    def base_of(self, name, keep):
        case = cases[name]
        k = (name, keep)
        with self.base_locks[k]:
            if k not in self.bases:
                run = self.silicon(pruned(case, case.lines, keep), f'base{len(self.bases)}_{threading.get_ident()}')
                mapped, problems = vm.map_errors(run.errors, case.rows)
                bad = run.problem if run.problem and not run.errors else ('; '.join(problems) if problems else
                      f'pruned base reports more than expected: {sorted((mapped - case.expected).elements())}' if mapped - case.expected else '')
                self.bases[k] = (mapped, bad, frozenset(e.line for e in run.errors))
                self.record(test=case.test, mode=case.mode, cls='base', line=0, desc='pruned base ' + ','.join(sorted(keep)),
                            kind='invalid' if bad else 'same', cpu=run.cpu, wall=run.wall,
                            detail=bad or str(sorted((c, n) for c, _f, n in mapped.elements())), text='', method='')
            return self.bases[k]

    def one(self, it):
        name, mi, mut = it
        if time.time() > self.end or (M / 'STOP').exists() or (mut.cls == 'exhale-dropped' and (M / 'SKIP_EXHALE').exists()):
            return
        case = cases[name]
        meth, keep = keepset(case, mut)
        mapped, bad, failing = self.base_of(name, keep)
        cat, msg, cline = message(case, mut.line)
        common = dict(test=case.test, mode=case.mode, cls=mut.cls, line=mut.line, desc=mut.desc, text=case.lines[mut.line - 1].strip(),
                      method=meth.name if meth else '', cat=cat, msg=msg, cline=cline)
        if bad:
            self.record(kind='invalid', detail='pruned base: ' + bad, cpu=0, wall=0, **common)
            return
        body = meth is not None and meth.open is not None and mut.line > meth.open
        if not mapped and body and mut.cls in ('assert-dropped', 'amount-raised', 'bound-widened', 'guard-true'):
            self.record(kind='trivial', detail='the method has no error in the base', cpu=0, wall=0, **common)
            return
        row = case.lines[mut.line - 1].strip()
        if body and row.startswith('assert ') and mut.line not in failing and mut.cls in ('assert-dropped', 'conjunct-dropped', 'bound-widened'):
            # an `assert` statement that passes: dropping or weakening it can only take an assumption from what follows, never an expected error
            self.record(kind='passing', detail='the row passes in the base: not run', cpu=0, wall=0, **common)
            return
        text, _map = vm.apply_mutant(case.lines, case.map_text, mut)
        run = self.silicon(pruned(case, text.split('\n'), keep), f'{name}_{mi}')
        kind, detail = vm.judge(mapped, run, case.rows)
        if kind == 'verified':
            (M / 'out' / f'VERIFIED_{name}_{mi}.vpr').write_text(pruned(case, text.split('\n'), keep))
        self.record(kind=kind, detail=detail, cpu=run.cpu, wall=run.wall, **common)


if __name__ == '__main__':
    qname, seconds, specs = sys.argv[1], float(sys.argv[2]), sys.argv[3:]
    items, stale = queue(specs)
    print('queue', len(items), 'stale session-3 records', stale, flush=True)
    by = collections.Counter((i[0], i[2].cls) for i in items)
    for k, n in sorted(by.items()):
        print('  ', k, n)
    if qname == '--list':
        sys.exit(0)
    r = Runner(qname, seconds)
    with concurrent.futures.ThreadPoolExecutor(max_workers=int(os.environ.get('LANE_RUNS', '2'))) as pool:
        for f in [pool.submit(r.one, it) for it in items]:
            f.result()
    print('done', flush=True)
