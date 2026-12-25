# sorts the lane's results by walk mutant: class, place of the unit in the Viper, verdict
import json, re, sys, pathlib, collections
L = pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1/test-mutator-d/lane')
rows = [json.loads(x) for x in (L / 'walk-mutants.jsonl').read_text().splitlines() if x.strip()]
cache = {}
def vpr(test, mode):
    k = (test, mode)
    if k not in cache:
        cache[k] = [re.sub(r'\s*//.*$', '', s).rstrip() for s in (L / 'vpr' / f'{test}.{mode}.vpr').read_text().split('\n')]
    return cache[k]
def end_of(code, i):
    d = 0
    for j in range(i, len(code)):
        d += code[j].count('{') - code[j].count('}')
        if d <= 0 and '{' in code[i]:
            return j
    return i
def place(r):
    code = vpr(r['test'], r['mode'])
    i = r['line'] - 1
    if r['cls'] == 'walk-linkrow-dropped':
        while i > 0 and not re.match(r'\s*if \(\w+ != w_p_\d+\) \{$', code[i]):
            i -= 1
    j = i if r['cls'] == 'walk-wc-dropped' else end_of(code, i)
    nxt = [s.strip() for s in code[j + 1:j + 60] if s.strip()]
    lab = None
    for k in range(i, -1, -1):
        s = code[k].strip()
        if s.startswith('label '):
            lab = s.split()[1]; break
        if s.startswith('goto ') or s.startswith('method ') or s.startswith('while '):
            break
    if lab and lab.startswith('l_ret'):
        return 'return landing'
    follow = []
    for s in nxt:
        follow.append(s)
        if s.startswith('goto '):
            return 'before ' + ('return' if 'l_ret' in s else 'break' if 'l_brk' in s else 'continue' if 'l_cont' in s else s.split()[1]) + ' jump'
        if not (re.match(r'w_c_\d+ := ', s) or s.startswith('var ') or re.match(r'if \(w_r_\d+ &&', s)):
            break
    if r['cls'] in ('walk-step-dropped', 'walk-linkrow-dropped', 'walk-wc-dropped'):
        return 'back edge / own block'
    return 'in the flow'
def walk_no(r):
    m = re.findall(r'w_[pc]_(\d+)', r['row'])
    return m[0] if m else '?'
short = lambda t: t.split('/lane/t/tests/memory/')[1][:-2]
muts = [r for r in rows if r['cls'] != 'base']
bases = [r for r in rows if r['cls'] == 'base']
for r in muts:
    r['place'] = place(r)
    r['verdict'] = 'invalid' if r['kind'] == 'invalid' else 'survivor' if r['kind'] == 'same' else 'killed'
if __name__ == '__main__':
    print('tests', len(bases), 'mutants', len(muts), dict(collections.Counter(r['verdict'] for r in muts)))
    print('bases invalid:', [(short(r['test']), r['detail']) for r in bases if r['kind'] == 'invalid'])
    t = collections.defaultdict(collections.Counter)
    for r in muts:
        t[(r['cls'], r['place'])][r['verdict'] + ('+' if 'negative' in r['test'] else '')] += 1
    print('class | place | killed(pos/neg) survived(pos/neg) invalid')
    for k, c in sorted(t.items()):
        print(f"{k[0]:22s} {k[1]:24s} killed {c['killed']}/{c['killed+']}  survived {c['survivor']}/{c['survivor+']}  invalid {c['invalid'] + c['invalid+']}")
    print('SURVIVORS')
    for r in muts:
        if r['verdict'] != 'killed':
            print(f"{r['verdict']:8s} {short(r['test'])} {r['cls'][5:]} walk{walk_no(r)} [{r['place']}] V{r['line']} {r['detail'][:80]}")
