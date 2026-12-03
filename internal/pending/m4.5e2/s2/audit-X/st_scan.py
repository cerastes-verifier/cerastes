#!/usr/bin/env python3
# st_scan.py <selftest dir>: over the self-test's output, count the Part X rows and bindings, and list the older cases in which a Part X row shares
# its source line with another `permission` row that the case's header expects to fail (the cases whose message-less expectation the exclusion touches)
import glob, os, re, sys
PHRASE = 'which may point outside the structures this function holds'
d = sys.argv[1]
tot_rows = 0; tot_cases = 0; tot_bind = 0; bind_cases = 0
shared = []; internal_x = 0; cats = {}
for mp in sorted(glob.glob(os.path.join(d, '*.vpr.map'))):
    name = os.path.basename(mp)[:-8]
    rows = [l.split('\t') for l in open(mp).read().split('\n') if l]
    x = [r for r in rows if len(r) > 6 and PHRASE in r[6]]
    if not x:
        continue
    tot_rows += len(x); tot_cases += 1
    for r in x:
        cats[r[2]] = cats.get(r[2], 0) + 1
    vpr = open(mp[:-4]).read().split('\n')
    nb = sum(1 for t in vpr if re.match(r'\s*b__\d+ := ', t))
    tot_bind += nb; bind_cases += 1 if nb else 0
    exp = set()
    for t in vpr[:60]:
        m = re.match(r'// expect: error \S+ @ L(\d+)', t)
        if m:
            exp.add(int(m.group(1)))
    xlines = {r[4] for r in x}
    xvpr = {int(r[0]) for r in x}
    others = [r for r in rows if r[2] == 'permission' and r[4] in xlines and int(r[0]) not in xvpr]
    hit = [r for r in others if int(r[0]) in exp]
    xexp = [r for r in x if int(r[0]) in exp]
    if hit or xexp:
        shared.append((name, len(x), len(hit), len(xexp)))
print('cases with Part X rows: %d; rows: %d; categories: %s; bindings: %d in %d cases' % (tot_cases, tot_rows, cats, tot_bind, bind_cases))
print('cases where a Part X row shares its source line with an EXPECTED-failing permission row, or is itself expected (name, X rows, other expected permission rows at the line, expected X rows):')
for s in shared:
    print('  %s x=%d other_expected=%d x_expected=%d' % s)
