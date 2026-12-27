# Reads the lane's results (mut/*.jsonl) with each test's Viper and map, and sorts the survivors by the row they mutate.
import glob, json, os, re, sys, collections
M = sys.argv[1]
W = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3'
maps, vprs = {}, {}

def load(test, mode):
    k = (test, mode)
    if k not in maps:
        base = f'{M}/mvpr/{test}.{mode}.vpr'
        vprs[k] = open(base).read().split('\n')
        mp = {}
        for l in open(base + '.map'):
            p = l.rstrip('\n').split('\t')
            mp.setdefault(int(p[0].split(':')[-1]), p)
        maps[k] = mp
    return vprs[k], maps[k]

def kind_of(test, mode, line):
    L, mp = load(test, mode)
    p = mp.get(line)
    if p is None:
        return ('?', '?', '?', '?')
    desc = re.sub(r'`[^`]*`', '_', p[6])
    desc = re.sub(r'\d+', 'N', desc)
    head = next((L[i] for i in range(line - 1, -1, -1) if L[i].startswith(('method ', 'function '))), '')
    where = 'wf' if '__wf(' in head else 'method'
    row = L[line - 1].strip()
    q = 'forall' if re.match(r'(assert|requires|ensures|invariant) .*\bforall q\d', row) else 'flat'
    return (p[2], desc[:80], where, q)

res = []
for f in sorted(glob.glob(M + '/mut/*.jsonl')):
    res += [json.loads(l) for l in open(f)]
res = [r for r in res if r['cls'] != 'base']
killed_kinds = collections.defaultdict(set)      # row kind -> tests that kill a mutant of it
killed_cls = collections.defaultdict(set)        # (class, row kind)
failing = set()                                  # (test, mode, line): a row whose removal loses an expected report
for r in res:
    k = kind_of(r['test'], r['mode'], r['line'])
    r['k'] = k
    if r['kind'] in ('lost', 'verified'):
        killed_kinds[k].add(os.path.basename(r['test']))
        killed_cls[(r['cls'], k)].add(os.path.basename(r['test']))
        if r['cls'] in ('assert-dropped', 'clause-dropped') and r['kind'] in ('lost', 'verified'):
            failing.add((r['test'], r['mode'], r['line']))
per = collections.defaultdict(lambda: collections.Counter())
groups = collections.defaultdict(list)
for r in res:
    t = os.path.basename(r['test'])
    per[t]['mutants'] += 1
    if r['kind'] == 'invalid':
        per[t]['invalid'] += 1
        continue
    if r['kind'] != 'same':
        per[t]['killed'] += 1
        continue
    per[t]['survivors'] += 1
    on_failing = (r['test'], r['mode'], r['line']) in failing
    if on_failing:
        c = 'A-failing-row-made-stronger-or-unchanged' if r['cls'] in ('guard-true', 'bound-widened') else 'A2-failing-row-other'
    elif killed_cls.get((r['cls'], r['k'])):
        c = 'B-same-class-and-row-kind-killed-elsewhere'
    elif killed_kinds.get(r['k']):
        c = 'C-row-kind-killed-elsewhere-other-class'
    else:
        c = 'D-row-kind-killed-nowhere-in-the-run'
    per[t][c[0]] += 1
    groups[c].append(r)
for t, c in per.items():
    print(t, dict(c))
for c in sorted(groups):
    print('\n###', c, len(groups[c]))
    by = collections.defaultdict(list)
    for r in groups[c]:
        by[r['k']].append(r)
    for k, rs in sorted(by.items(), key=lambda x: -len(x[1])):
        cl = collections.Counter(r['cls'] for r in rs)
        tests = sorted({os.path.basename(r['test']).replace('forall_struct_', '').split('.')[0] for r in rs})
        killers = sorted({x.replace('forall_struct_', '').split('.')[0] for x in killed_kinds.get(k, ())})
        print(f'  {len(rs):4d} {k[0]} | {k[2]} {k[3]} | {k[1]} | {dict(cl)} | in {tests} | killed in {killers[:4]}')
