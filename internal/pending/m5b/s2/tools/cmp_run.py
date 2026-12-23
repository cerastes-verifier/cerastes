#!/usr/bin/env python3
"""Compare an edgy run with the expectation files (the inheritance chain of the run's commit).
usage: cmp_run.py <tree> <run-timestamp-dir> <config> <commit> [suite ...]"""
import sys, os, glob, json
import subprocess
tree, run, cfg, commit = sys.argv[1:5]
suites = sys.argv[5:] or ['changes','regressions','imported','edg','cwg','stdlib']
def lines_of(p):
    if p.startswith('git:'):
        r = subprocess.run(['git','-C',tree,'show',commit+':'+p[4:]],capture_output=True)
        return r.stdout.decode(errors='replace').splitlines() if r.returncode==0 else []
    return open(p, errors='replace').read().splitlines() if os.path.exists(p) else []
def read(p):
    d = {}
    for l in lines_of(p):
        l = l.rstrip('\n')
        if not l: continue
        f = l.split(':', 4)
        if len(f) < 4: continue
        d[tuple(f[:3])] = (f[3], f[4] if len(f) > 4 else '')
    return d
def chain_of(cfg):
    # Which expectation files a configuration inherits, nearest first, as tests/.edgy/config.json of the run's commit
    # says (upstream's e9ab5f8d5f: default_config and inheritance); before that, every configuration other than
    # edg_x86_64 inherits edg_x86_64.
    r = subprocess.run(['git','-C',tree,'show',commit+':tests/.edgy/config.json'],capture_output=True)
    data = json.loads(r.stdout)
    default = data.get('default_config')
    if default is None:
        return [cfg] if cfg == 'edg_x86_64' else [cfg, 'edg_x86_64']
    parents = data.get('inheritance', {})
    chain = [cfg]
    while chain[-1] != default:
        chain.append(parents.get(chain[-1], default))
    return chain
def expected(cfg, s):
    e = {}
    for name in reversed(chain_of(cfg)):
        for k, v in read(f'git:tests/expectations/{name}/{s}.log').items():
            if v[0] == 'PASS': e.pop(k, None)
            else: e[k] = v
    return e
print('chain', cfg, chain_of(cfg))
tot = 0
for s in suites:
    a = read(f'{tree}/tests/runs/{run}/{cfg}/suite-{s}.log')
    # elog may hold PASS lines? keep only non-PASS
    a = {k: v for k, v in a.items() if v[0] != 'PASS'}
    e = {k: v for k, v in expected(cfg, s).items() if v[0] != 'PASS'}
    new = sorted(set(a) - set(e)); gone = sorted(set(e) - set(a))
    chg = sorted(k for k in set(a) & set(e) if a[k][0] != e[k][0])
    print(f'== {cfg} {s}: actual non-PASS {len(a)}, expected non-PASS {len(e)}, new {len(new)}, vanished {len(gone)}, status-changed {len(chg)}')
    for k in new: print('  NEW     ', ':'.join(k), a[k])
    for k in gone: print('  VANISHED', ':'.join(k), e[k])
    for k in chg: print('  CHANGED ', ':'.join(k), e[k][0], '->', a[k][0])
    tot += len(new) + len(gone) + len(chg)
print('TOTAL differences:', tot)
