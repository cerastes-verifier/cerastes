#!/usr/bin/env python3
"""ticlass.py TSV...: the DIFF rows of ti4.py grouped by cause."""
import collections, re, sys, ast
rows = []
for p in sys.argv[1:]:
    for l in open(p, errors='replace'):
        f = l.rstrip('\n').split('\t')
        rows.append(f)
status = collections.Counter(r[2] for r in rows)
print('runs', len(rows), dict(status))
W = 'm5b-keep-written/'
def short(p):
    return p.split(W, 1)[-1]
groups = collections.defaultdict(list)
for r in rows:
    if r[2] != 'DIFF':
        continue
    sig, inv = r[3], r[4]
    copies, rest = sig.split('|', 1)
    m = re.match(r'pairs=(.*);gone=(\{.*?\});came=(\{.*\})$', rest)
    pairs, gone, came = m.group(1), ast.literal_eval(m.group(2)), ast.literal_eval(m.group(3))
    keys = set()
    for pm in re.finditer(r'([a-z0-9\-]+~?)\{([^}]*)\}x\d+', pairs):
        keys.add(pm.group(1) + '{' + pm.group(2) + '}')
    kind = []
    if copies:
        ck = set(re.findall(r"(\+|-)copies \{([^}]*)\}", copies))
        kind.append('copies:' + ';'.join(sorted(a + ' ' + re.sub(r': \d+', '', b) for a, b in ck)))
    if keys:
        kind.append('pairs:' + ' '.join(sorted(keys)))
    if gone:
        kind.append('gone:' + ','.join(sorted(gone)))
    if came:
        kind.append('came:' + ','.join(sorted(came)))
    if inv:
        kind.append('INV:' + ' '.join(sorted(set(re.findall(r'[A-Z][A-Z-]+(?=[= ])|own-nodes\+', inv)))))
    groups[' | '.join(kind)].append((short(r[0]), r[1], r[5]))
print(len(groups), 'groups')
for k, v in sorted(groups.items(), key=lambda kv: -len(kv[1])):
    print('-', len(v), k[:700])
    for e in v[:3]:
        print('     ', e[0], e[1], e[2])
