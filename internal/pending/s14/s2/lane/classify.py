# joins the failing row of every must-fail walk test with the verdicts of its walk mutants
import json, re, sys, pathlib, collections
sys.path.insert(0, str(pathlib.Path(__file__).parent))
import analyze as a
W = pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14')
def cls_of(test, mode, vline, row):
    code = a.vpr(test, mode)
    i = vline - 1
    # is the row inside a step or a give-back block?
    inside = None
    for k in range(i, -1, -1):
        s = code[k]
        if re.match(r'\s*if \(\w+ != w_p_\d+\) \{$', s) and a.end_of(code, k) >= i:
            inside = 'step'; break
        if re.match(r'\s*if \(w_r_\d+ && .*--\*', s) and a.end_of(code, k) >= i:
            inside = 'giveback'; break
        if s.startswith('method '):
            break
    if re.match(r'assert \(w_p_\d+ != null\) && \(', row):
        return 'LINK row (5.2)'
    if inside == 'step':
        return 'step row (5.1/5.3/5.4)'
    if inside == 'giveback':
        return 'give-back row (7)'
    if re.match(r'assert w_r_\d+ ==> \(perm\(', row):
        return 'item 6 K2 row'
    if re.match(r'package ', row):
        return 'package (entry)'
    if re.match(r'assert forperm .*--\*.*:: \(a == ', row):
        return 'item 6 own-shape row'
    if re.match(r'assert forperm .*--\*.*:: false', row):
        return 'item 6 wand backstop'
    if re.match(r'assert forperm x: Ref \[PW', row):
        return 'item 6 wrapper row'
    if re.match(r'assert \(\(w_h_\d+ != null\) && ', row):
        return 'item 6 K1 row'
    return 'other'
res = [json.loads(x) for x in (a.L / 'failing-rows.jsonl').read_text().splitlines()]
base = {r['test']: r for r in a.bases}
out = []
for r in res:
    mode = base[r['test']]['mode']
    kinds = [(cls_of(r['test'], mode, e['vline'], e['row']), e) for e in r['errors']]
    ms = [m for m in a.muts if m['test'] == r['test']]
    out.append((a.short(r['test']), kinds, ms, r['problem']))
if __name__ == '__main__':
    by = collections.defaultdict(list)
    for name, kinds, ms, prob in out:
        for k in sorted({k for k, _ in kinds}):
            by[k].append(name)
    for k, v in sorted(by.items()):
        print(f'== {k} ({len(v)}): ' + ', '.join(n.replace('negative/own_walk_', '').replace('negative/', '') for n in v))
    print()
    for name, kinds, ms, prob in out:
        k = sorted({k for k, _ in kinds})
        sm = collections.Counter(f"{m['cls'][5:]}:{m['verdict'][0]}" for m in ms)
        print(name.replace('negative/', ''), '|', '; '.join(k), '|', ','.join(sorted({c for _, e in kinds for c in e['cat']})), '|', dict(sm), prob or '')
