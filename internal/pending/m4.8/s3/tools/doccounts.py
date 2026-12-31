import subprocess, os, collections
# doccounts.py: every document but handoff and plan: each non-blank line of the join against base + each side's difference
T = os.path.dirname(os.path.abspath(__file__))
exec(open(os.path.join(T, 'lines.py')).read().split("print('files changed")[0])
docs = collections.defaultdict(list)
for n, r in sides.items():
    for f in git('diff', '--name-only', '--no-renames', bases[n], r).split('\n'):
        if f.startswith(('internal/', 'doc/')) and f.endswith(('.md', '.adoc')) and not f.startswith('internal/pending') and f != 'internal/handoff.md': docs[f].append(n)
for f, ns in sorted(docs.items()):
    if len(ns) < 2: continue
    delta = collections.Counter(); base0 = None
    for n in ns:
        base = collections.Counter((show(bases[n], f) or '').split('\n'))
        side = collections.Counter((show(sides[n], f) or '').split('\n'))
        for l in set(base) | set(side): delta[l] += side[l] - base[l]
    base0 = collections.Counter((show('6a648313a2', f) or '').split('\n'))
    m = collections.Counter((show('HEAD', f) or '').split('\n'))
    bad = [(l, base0[l] + delta[l], m[l]) for l in set(base0) | set(delta) | set(m) if m[l] != base0[l] + delta[l] and l.strip()]
    if bad:
        print(f, ns, len(bad))
        for l, e, g in sorted(bad)[:10]: print('     expected', e, 'got', g, '|', l[:150])
