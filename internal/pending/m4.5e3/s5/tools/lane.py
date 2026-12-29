"""Mutation lane of Commit 7 (a count read from memory), after S/mutator-lane/driver.py, re-pointed.
viper_mutate's mutants and verdicts (./scripts, a copy of W's), plus the `check`'s local mutants (local-*).
A method's bodies other than the mutated one are removed (lines kept, so the map holds).
Use: lane.py base                      whole-file base of every file (mode c23): bases.json
     lane.py list <queue>              print a queue
     lane.py run <queue> [seconds]     run it, mut/<queue>.jsonl; queues: drop, local, weak, facts
     STOP file ends a run; recorded mutants are skipped."""
import collections, concurrent.futures, json, os, pathlib, random, re, sys, threading, time

M = pathlib.Path(__file__).resolve().parent
S = M.parent
W = S.parent.parent.parent
sys.path.insert(0, str(M / 'scripts'))
import viper_mutate as vm  # noqa: E402

rt = vm.rt
rt.ROOT = W
rt.install_stop_handlers()

DROP = frozenset({'assert-dropped', 'clause-dropped', 'conjunct-dropped', 'exhale-dropped', 'amount-raised'})
WEAK = frozenset({'bound-widened', 'guard-true'})
TMP = M / 'tmp'
work = TMP / 'work'
work.mkdir(parents=True, exist_ok=True)
(M / 'mut').mkdir(exist_ok=True)
(M / 'out').mkdir(exist_ok=True)

FILES = [pathlib.Path(x) for x in (M / 'files.txt').read_text().split() if 'reject' not in x]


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


def short(path):
    return path.name[:-2].replace('forall_argument_reads_', '').replace('forall_', '')


cases = {}


def load(path):
    name = path.name
    if name not in cases:
        rel = str(path.relative_to(W))
        base = M / 'vpr' / f'{rel}.c23.vpr'
        text, map_text = base.read_text(), pathlib.Path(str(base) + '.map').read_text()
        exp = rt.read_header(path)
        expected = vm.expected_mapped(exp, rel) if exp.kind == 'error' else vm.Counts()
        case = vm.Case(rel, 'c23', text.split('\n'), map_text, vm.parse_map(map_text), expected)
        case.ms = methods(case.lines)
        case.path = path
        case.positive = exp.kind != 'error'
        case.locs = count_locs(case)
        cases[name] = case
    return cases[name]


def term_before(s, i):
    """the term that ends just before position i (an identifier, or a call with balanced parentheses)"""
    j = i
    if j and s[j - 1] == ')':
        depth = 0
        while j:
            j -= 1
            depth += s[j] == ')'
            depth -= s[j] == '('
            if depth == 0:
                break
    while j and (s[j - 1].isalnum() or s[j - 1] == '_'):
        j -= 1
    return s[j:i]


def count_locs(case):
    """per method: the binder-free locations read on a quantifier line, or bound to a local that stands on one"""
    res = collections.defaultdict(set)
    for m in case.ms:
        body = case.lines[m.head - 1:m.close]
        qlines = [l for l in body if 'forall q' in l]
        texts = list(qlines)
        for k, l in enumerate(body):
            a = re.match(r'\s*(t__\d+) := (.*)$', l)
            if a and any(re.search(r'\b%s\b' % a.group(1), q) for q in body[k + 1:] if 'forall q' in q):
                texts.append(a.group(2))
        for t in texts:
            for x in re.finditer(r'\.(v|d)_\w+', t):
                term = term_before(t, x.start())
                if term and not re.search(r'\bq\d', term):
                    res[m.name].add(term)
    for m in case.ms:
        if m.name.endswith('__wf'):
            res[m.name] |= res.get(m.name[:-4], set())
    return res


def meth_of(case, n):
    for m in case.ms:
        if m.head <= n <= m.close:
            return m


def of_count(case, n):
    """whether the row at line n is a row of a binder-free read that a quantifier line also has"""
    m = meth_of(case, n)
    if not m:
        return False
    row = case.lines[n - 1]
    if 'forall ' in row:
        return False
    return any((l + '.') in row or ('perm(' + l + '.') in row for l in case.locs.get(m.name, ()))


def clause_of_count(case, n):
    m = meth_of(case, n)
    return bool(m) and any((l + '.v_') in case.lines[n - 1] for l in case.locs.get(m.name, ()))


def message(case, n):
    for r in case.rows:
        if r.vpr_line == n:
            return (r.category, re.sub(r'\d+', 'N', re.sub(r'`[^`]*`', '_', r.message)), r.line)
    return ('-', '-', 0)


def dead(case, n):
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


class Move(vm.MoveMutant):
    pass


def local_mutants(case):
    """the `check`'s local: dropped, a constant, off by one, another local's or read's value, moved early and late"""
    out = []
    L = case.lines
    for m in case.ms:
        if not m.open or m.name.endswith('__wf'):
            continue
        locs = []
        for n in range(m.open, m.close + 1):
            a = re.match(r'(\s*)(t__\d+) := (.*)$', L[n - 1])
            if not a or '.v_' not in a.group(3):
                continue
            used = [j for j in range(n + 1, m.close + 1) if 'forall q' in L[j - 1] and re.search(r'\b%s\b' % a.group(2), L[j - 1])]
            if not used:
                continue
            locs.append((n, a.group(1), a.group(2), a.group(3), used))
        for k, (n, ind, t, rhs, used) in enumerate(locs):
            def edit(cls, what, new):
                out.append(vm.lm.Mutant(cls, n, f'line {n}: {t} {what}', edits={n: f'{ind}{t} := {new}'}))
            out.append(vm.lm.Mutant('local-dropped', n, f'line {n}: the assignment of {t} dropped', drops={n}))
            isbool = '.v_bool' in rhs
            edit('local-zero', 'is a constant zero', 'false' if isbool else '0')
            if not isbool:
                edit('local-less', 'is one less', f'({rhs}) - 1')
                edit('local-more', 'is one more', f'({rhs}) + 1')
                edit('local-four', 'is the array length', '4')
            for n2, _i2, t2, rhs2, _u2 in locs[:k]:
                if rhs2 != rhs or n2 != n:
                    edit('local-stale', f'is the earlier local {t2}', t2)
                    break
            for n2, _i2, t2, rhs2, _u2 in locs:
                if rhs2 != rhs and ('.v_bool' in rhs2) == isbool:
                    edit('local-other', f'is the read of {t2}', rhs2)
                    break
            # late: below the last row that uses it
            out.append(Move('local-late', n, f'line {n}: {t} assigned below its last row', move=(n, n, max(used))))
            # early: above the nearest statement that stores to the heap, assigns a name the value reads, or calls
            names = set(re.findall(r'\b(v_\w+)\b', rhs))
            for j in range(n - 1, m.open, -1):
                st = L[j - 1].strip()
                a2 = re.match(r'(.+?) := ', st)
                store = a2 and ('.v_' in a2.group(1) or a2.group(1) in names)
                call = re.match(r'(?:[\w, ]+ := )?f_\w+\(', st)
                if store or call or st.startswith('exhale ') or st.startswith('havoc '):
                    if L[j - 1].startswith(ind) and not L[j - 1][len(ind):].startswith(' '):
                        out.append(Move('local-early', n, f'line {n}: {t} assigned above `{st[:60]}` (line {j})', move=(j, n - 1, n)))
                    break
    return out


def facts(case):
    wf = [n for m in case.ms if m.name.endswith('__wf') for n in range(m.head, m.close + 1)]
    return [vm.lm.Mutant('fact-dropped', n, f'line {n}: the ghost fact of `f__wf` dropped', drops={n})
            for n in wf if case.lines[n - 1].strip().startswith('requires ') and ('hvq_' in case.lines[n - 1] or 'hva_' in case.lines[n - 1])]


def generated(case, classes):
    targets = vm.check_rows(case.lines, case.rows, None, case.test)
    out = []
    for mut in vm.generate(case.lines, targets, classes, exhales=[], positive=case.positive):
        row = case.lines[mut.line - 1].strip()
        if mut.cls == 'amount-raised' and row.startswith('assert '):
            continue
        if dead(case, mut.line):
            continue
        out.append(mut)
    return out


OBO = [(r'2147483647 < ', '2147483648 < '), (r'< \(-2147483648\)', '< (-2147483649)'), (r'4294967295 < ', '4294967296 < '),
       (r'\(len\((block_of\([^()]*\)|member\([^()]*(?:\([^()]*\))?[^()]*\))\) <= ', None), (r' < 0\)', ' < (-1))')]


def off_by_one(case, n):
    """the bound of a failing row's negated disjunct loosened by one in the direction that weakens the row (viper_mutate's
    `bound-widened` is textual and strengthens a comparison inside a negation)"""
    row = case.lines[n - 1]
    cut = row.rfind('==> (!(')
    cut = cut + 4 if cut >= 0 else (row.find('assert !(') + 7 if row.strip().startswith('assert !(') else -1)
    if cut < 0:
        return []
    head, tail = row[:cut], row[cut:]
    out = []
    for pat, new in OBO:
        for k, m in enumerate(re.finditer(pat, tail)):
            rep = m.group(0).replace(' <= ', ' < ') if new is None else new
            line = head + tail[:m.start()] + rep + tail[m.end():]
            out.append(vm.lm.Mutant('off-by-one', n, f'line {n}: `{m.group(0)}` loosened to `{rep}` (site {k})', edits={n: line}))
    return out


def rowkind(case, mut):
    m = meth_of(case, mut.line)
    cat, msg, _c = message(case, mut.line)
    return ('wf' if m and m.name.endswith('__wf') else 'body', mut.cls, cat, msg)


def bases():
    return json.loads((M / 'bases.json').read_text())


def tier(case, mut):
    m = meth_of(case, mut.line)
    if of_count(case, mut.line) or clause_of_count(case, mut.line):
        return 0
    return 1 if m and m.name.endswith('__wf') else 2


def queue(q):
    items = []
    if q == 'facts':
        for p in FILES:
            case = load(p)
            if case.positive:
                items += [(p, mut) for mut in facts(case)]
        return items
    b = bases()
    if q == 'local':
        # must-fail files first, then the positives (there a mutant that turns the file red is killed)
        # must-fail files: the faults that can lose an expected error; positives: the faults that can only turn them red, sampled
        for p in FILES:
            if not load(p).positive:
                items += [(p, mut) for mut in local_mutants(load(p)) if mut.cls in ('local-early', 'local-stale', 'local-zero', 'local-less', 'local-other')]
        order = ['local-early', 'local-stale', 'local-other', 'local-zero', 'local-less']
        rank, keyed = collections.Counter(), []
        for p, mut in items:
            rank[mut.cls] += 1
            keyed.append((rank[mut.cls], order.index(mut.cls), len(keyed), (p, mut)))
        items = [x[-1] for x in sorted(keyed, key=lambda x: x[:3])]
        rng = random.Random(8)
        for cls in ('local-dropped', 'local-late', 'local-more', 'local-four'):
            v = [(p, mut) for p in FILES if load(p).positive for mut in local_mutants(load(p)) if mut.cls == cls]
            items += rng.sample(v, min(5, len(v)))
        return items
    if q == 'obo':
        out = []
        for p in FILES:
            case = load(p)
            if not case.positive:
                out += [(p, m) for n in b[p.name]['failing'] for m in off_by_one(case, n)]
        return out
    if q == 'own':
        import kinds_own
        return [(p, m) for p, m in queue('drop') if kinds_own.own(sys.modules[__name__], load(p), p, m.line)]
    if q in ('drop01', 'drop2'):
        return [(p, m) for p, m in queue('drop') if (tier(load(p), m) == 2) == (q == 'drop2')]
    if q == 'drop':
        for p in FILES:
            case = load(p)
            if case.positive:
                continue
            failing = set(b[p.name]['failing'])
            for mut in generated(case, DROP):
                row = case.lines[mut.line - 1].strip()
                if row.startswith('assert ') and mut.line not in failing:
                    continue
                items.append((p, mut))
        items.sort(key=lambda i: tier(load(i[0]), i[1]))
        # one mutant of each kind first inside a tier, so that a cut run holds every kind
        rank, keyed = collections.Counter(), []
        for p, mut in items:
            k = rowkind(load(p), mut)
            rank[k] += 1
            keyed.append((tier(load(p), mut), rank[k], len(keyed), (p, mut)))
        return [x[-1] for x in sorted(keyed, key=lambda x: x[:3])]
    if q == 'weak':
        by = collections.defaultdict(list)
        for p in FILES:
            case = load(p)
            if case.positive:
                continue
            failing = set(b[p.name]['failing'])
            for mut in generated(case, WEAK):
                row = case.lines[mut.line - 1].strip()
                if row.startswith('assert ') and mut.line not in failing:
                    continue
                by[rowkind(case, mut)].append((p, mut))
        rng = random.Random(8)
        picked = []
        for k, v in sorted(by.items()):
            v = rng.sample(v, min(8, len(v)))
            picked += [(tier(load(p), mut), i, len(picked), (p, mut)) for i, (p, mut) in enumerate(v)]
        return [x[-1] for x in sorted(picked, key=lambda x: x[:2])]
    raise SystemExit('no such queue')


def pruned(case, lines, keep):
    t = list(lines)
    for m in case.ms:
        if m.open and m.name not in keep:
            for n in range(m.open, m.close + 1):
                t[n - 1] = ''
    return '\n'.join(t)


def keepset(case, mut):
    m = meth_of(case, mut.line)
    if m is None:
        return None, frozenset(x.name for x in case.ms)
    keep = {m.name}
    if m.open is None or mut.line < m.open:
        pat = re.compile(r'\b' + m.name + r'\(')
        keep |= {o.name for o in case.ms if o.open and any(pat.search(case.lines[n]) for n in range(o.open, o.close))}
    return m, frozenset(keep)


class Killed(Exception):
    pass


env = vm.silicon_env()
env['TMPDIR'] = str(TMP)
env['CERASTES_JAVA'] = str(M / 'java-capped')
jvm = [*vm.JVM_OPTS, '-Xmx3g', '-XX:-UsePerfData', f'-Djava.io.tmpdir={TMP}']


def silicon(text, tag):
    p = work / f'{tag}.vpr'
    p.write_text(text)
    for attempt in range(4):
        run = vm.run_silicon(p, env, timeout=600, jvm_opts=jvm)
        if not (run.problem and run.problem.startswith('timed out') and run.wall < 550):
            break
        print('KILLED (memory)', tag, round(run.wall), 'attempt', attempt, flush=True)
        if attempt == 3 or (M / 'STOP').exists():
            p.unlink()
            raise Killed(tag)
        time.sleep(30)
    p.unlink()
    return run


def run_base():
    out = bases() if (M / 'bases.json').exists() else {}
    lock = threading.Lock()

    def one(p):
        case = load(p)
        if p.name in out or (M / 'STOP').exists():
            return
        run = silicon('\n'.join(case.lines), 'base_' + short(p) + ('' if case.positive else '_neg'))
        mapped, problems = vm.map_errors(run.errors, case.rows)
        ok = not problems and not run.problem if case.positive else mapped == case.expected and not problems
        with lock:
            out[p.name] = dict(asexpected=bool(ok and (mapped == case.expected)), failing=sorted({e.line for e in run.errors}),
                               mapped=sorted((c, n) for c, _f, n in mapped.elements()), problems=problems, problem=run.problem, wall=round(run.wall))
            (M / 'bases.json').write_text(json.dumps(out, indent=1))
        print(p.name, out[p.name]['asexpected'], out[p.name]['wall'], problems, run.problem, flush=True)

    with concurrent.futures.ThreadPoolExecutor(max_workers=int(os.environ.get('LANE_RUNS', '2'))) as pool:
        list(pool.map(one, FILES))


class Runner:
    def __init__(self, qname, seconds):
        self.out = M / 'mut' / f'{qname}.jsonl'
        self.lock = threading.Lock()
        self.end = time.time() + seconds
        self.bases, self.base_locks = {}, collections.defaultdict(threading.Lock)
        self.qname = qname
        self.seq = 0
        self.whole = bases()

    def record(self, **k):
        with self.lock, open(self.out, 'a') as f:
            f.write(json.dumps(k) + '\n')

    def base_of(self, p, keep):
        """derived from the whole-file base (Viper methods are verified one by one): the expected reports that a failing line in a kept
        method (or outside every method) has"""
        case = load(p)
        failing = set(self.whole[p.name]['failing'])
        kept = set()
        for n in failing:
            m = meth_of(case, n)
            if m is None or m.name in keep:
                kept.add(n)
        mapped = vm.Counts()
        for rep, count in case.expected.items():
            if any(r.vpr_line in kept and (r.category, r.file or case.test, r.line) == rep for r in case.rows):
                mapped[rep] = count
        return mapped, '', frozenset(kept)

    def one(self, it):
        try:
            self.one_(*it)
        except Killed:
            pass

    def one_(self, p, mut):
        if time.time() > self.end or (M / 'STOP').exists():
            return
        case = load(p)
        meth, keep = keepset(case, mut)
        cat, msg, cline = message(case, mut.line)
        common = dict(test=p.name, positive=case.positive, cls=mut.cls, line=mut.line, desc=mut.desc, text=case.lines[mut.line - 1].strip(),
                      method=meth.name if meth else '', cat=cat, msg=msg, cline=cline, count=of_count(case, mut.line) or clause_of_count(case, mut.line))
        mapped, bad, failing = self.base_of(p, keep)
        if bad:
            self.record(kind='invalid', detail='pruned base: ' + bad, wall=0, **common)
            return
        if not case.positive and not mapped:
            self.record(kind='trivial', detail='no expected report in the kept methods: nothing to lose, not run', wall=0, **common)
            return
        row = case.lines[mut.line - 1].strip()
        if (mut.cls in ('clause-dropped', 'conjunct-dropped', 'bound-widened', 'guard-true') and row.startswith(('invariant ', 'ensures '))
                and mut.line not in self.whole[p.name]['failing']):
            self.record(kind='passing', detail='an invariant or ensures row that passes: nothing to lose, not run', wall=0, **common)
            return
        text, _map = vm.apply_mutant(case.lines, case.map_text, mut)
        with self.lock:
            self.seq += 1
            seq = self.seq
        run = silicon(pruned(case, text.split('\n'), keep), f'{self.qname}_{seq}')
        kind, detail = vm.judge(mapped, run, vm.parse_map(_map))
        if not mapped and run.verified:
            kind = 'same'
        if kind == 'verified':
            (M / 'out' / f'VERIFIED_{self.qname}_{short(p)}_{mut.cls}_{mut.line}.vpr').write_text(pruned(case, text.split('\n'), keep))
        self.record(kind=kind, detail=detail[:300], wall=round(run.wall), **common)


def key(r):
    return (r['test'], r['cls'], r['line'], r['desc'])


if __name__ == '__main__':
    cmd = sys.argv[1]
    if cmd == 'base':
        run_base()
    else:
        q = sys.argv[2]
        items = queue(q)
        done = set()
        for f in (M / 'mut').glob('*.jsonl'):
            done |= {key(r) for r in map(json.loads, open(f))}
        items = [(p, m) for p, m in items if (p.name, m.cls, m.line, m.desc) not in done]
        print('queue', q, len(items), flush=True)
        if cmd == 'list':
            by = collections.Counter((short(p), m.cls) for p, m in items)
            for k, n in sorted(by.items()):
                print('  ', k, n)
            print('tiers', collections.Counter(tier(load(p), m) for p, m in items))
        else:
            r = Runner(q, float(sys.argv[3]) if len(sys.argv) > 3 else 36000)
            with concurrent.futures.ThreadPoolExecutor(max_workers=int(os.environ.get('LANE_RUNS', '2'))) as pool:
                for f in [pool.submit(r.one, it) for it in items]:
                    f.result()
    print('done', cmd, time.strftime('%H:%M:%SZ', time.gmtime()), flush=True)
