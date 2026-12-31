import sys, pickle, collections, time, re
import trial
from cands import ALL
def tmpl_of(expr):
    return expr[:expr.index('<')]
oks = {lib: pickle.load(open(f'ok1-{lib}.pkl', 'rb')) for lib in ('s16', 's15', 'libcxx')}
# the argument lists kept per template: the first two that compile in every library that has the template (the special
# lists of ALL: every one)
chosen = {}
for form in ('tmpl', 'tmplv'):
    have = collections.defaultdict(lambda: collections.defaultdict(list))
    for lib, rows in oks.items():
        for n, h, f, e in rows:
            if f == form:
                have[n][lib].append(e)
    for n, bylib in have.items():
        common = None
        for lib, es in bylib.items():
            common = set(es) if common is None else common & set(es)
        order = [e for e in bylib[next(iter(bylib))] if e in common]
        chosen[n] = order if n in ALL else order[:2]
        for lib, es in bylib.items():
            rest = [e for e in es if e not in common]
            if len(order) < 1:
                chosen[n] += rest[:2]
chosen = {n: set(v) for n, v in chosen.items()}
for lib, rows in oks.items():
    cands = [l.rstrip('\n').split('\t') for l in open(f'cands-{lib}.tsv')]
    keep = [r for r in rows if r[2] not in ('tmpl', 'tmplv') or r[3] in chosen.get(r[0], ())]
    mem = []
    for n, h, f, e in cands:
        if f in ('malias', 'mvalue'):
            base = e
            # the specialization the member is taken from
            depth = 0
            for i, c in enumerate(e):
                depth += c == '<'
                depth -= c == '>'
                if c == '>' and depth == 0:
                    base = e[:i + 1]
                    break
            if base in chosen.get(n, ()):
                mem.append([n, h, f, e])
    lines = [trial.line_of(r[2], r[3], k) for k, r in enumerate(mem)]
    ok = trial.trial(lines, 'clang-' + lib, 'p2')
    res = keep + [mem[i] for i in sorted(ok)]
    print(lib, 'members', len(mem), 'ok', len(ok), 'total', len(res), collections.Counter(r[2] for r in res))
    pickle.dump(res, open(f'ok2-{lib}.pkl', 'wb'))
