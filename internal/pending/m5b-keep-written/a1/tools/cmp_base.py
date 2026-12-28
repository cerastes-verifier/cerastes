#!/usr/bin/env python3
# usage: cmp_base.py <run dir with <config>/suite-*.log> [base dir]  -- the status changes of a run against the base
# run of 9a224d16f2 (S/suites/base): per case (file, type, options), NEW / VANISHED / CHANGED.
import sys, os, glob
run = sys.argv[1]
base = sys.argv[2] if len(sys.argv) > 2 else os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'suites', 'base')
def read(p):
    d = {}
    if os.path.exists(p):
        for l in open(p, errors='replace'):
            f = l.rstrip('\n').split(':', 4)
            if len(f) >= 4 and f[3] != 'PASS':
                d[tuple(f[:3])] = f[3]
    return d
tot = 0
for cfg in ('edg_x86_64', 'edg_x86_64_cp'):
    for s in ('changes', 'regressions', 'imported', 'edg', 'cwg', 'stdlib'):
        a = read('%s/%s/suite-%s.log' % (run, cfg, s)); b = read('%s/%s/suite-%s.log' % (base, cfg, s))
        for k in sorted(set(a) | set(b)):
            if a.get(k) != b.get(k):
                tot += 1
                print('%s %s %s: %s -> %s' % (cfg, s, ':'.join(k), b.get(k, 'PASS'), a.get(k, 'PASS')))
print('differences from the base:', tot)
