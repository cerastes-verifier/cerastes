#!/usr/bin/env python3
"""usage: measure_cmp.py <commit> <fork-tests.txt> <out dir>: for runs/M-<v>, compare the GH tests of changes/ with the
expectation chain of each configuration and dump, for every differing case, its metadata and runtime-archive files."""
import sys, os, json, subprocess, tarfile, collections, glob
commit, ftests, outdir = sys.argv[1:4]
ROOT = os.path.expanduser('~/cerastes-m5b/edg-suites')
tree = ROOT + '/tree'
fork = set(open(ftests).read().split())
os.makedirs(outdir, exist_ok=True)
def git_lines(p):
    r = subprocess.run(['git', '-C', tree, 'show', commit + ':' + p], capture_output=True)
    return r.stdout.decode(errors='replace').splitlines() if r.returncode == 0 else []
def read(lines):
    d = {}
    for l in lines:
        f = l.rstrip('\n').split(':', 4)
        if len(f) >= 4:
            d[tuple(f[:3])] = (f[3], f[4] if len(f) > 4 else '')
    return d
conf = json.loads('\n'.join(git_lines('tests/.edgy/config.json')))
def chain_of(cfg):
    c = [cfg]
    while c[-1] != conf['default_config']:
        c.append(conf['inheritance'].get(c[-1], conf['default_config']))
    return c
def expected(cfg):
    e = {}
    for name in reversed(chain_of(cfg)):
        for k, v in read(git_lines(f'tests/expectations/{name}/changes.log')).items():
            if v[0] == 'PASS':
                e.pop(k, None)
            else:
                e[k] = v
    return {k: v for k, v in e.items() if k[0].startswith('GH')}
allrows = []
for v in ['32', 'macos-like', 'windows-like', 'variants', 'legacy']:
    run = f'{ROOT}/runs/M-{v}'
    base = 'edg_x86_32' if v == '32' else 'edg_' + v.replace('-', '_')
    for cfg in (base, base + '_cp'):
        a = read(open(f'{run}/results/{cfg}/suite-changes.log', errors='replace').read().splitlines())
        a = {k: x for k, x in a.items() if x[0] != 'PASS' and k[0].startswith('GH')}
        e = expected(cfg)
        new = sorted(set(a) - set(e)); gone = sorted(set(e) - set(a))
        chg = sorted(k for k in set(a) & set(e) if a[k][0] != e[k][0])
        plus = sum(1 for l in open(f'{run}/run.log', errors='replace') if l.startswith(f'+ ({cfg}) changes/GH'))
        minus = sum(1 for l in open(f'{run}/run.log', errors='replace') if l.startswith(f'- ({cfg}) changes/GH'))
        # cases run
        tot = collections.Counter(); ftot = collections.Counter(); nf = 0
        arch = {}
        for t in glob.glob(f'{run}/results/{cfg}/changes/GH*.rt.tar.gz'):
            with tarfile.open(t) as tf:
                md = json.load(tf.extractfile('metadata.json'))
                files = {m.name: tf.extractfile(m).read().decode(errors='replace')
                         for m in tf.getmembers() if m.isfile() and m.name != 'metadata.json'}
            name = os.path.basename(t)[:-len('.rt.tar.gz')]
            cands = [n for n in (name + '.cpp', name + '.c', name) if os.path.exists(f'{tree}/tests/tests/changes/{n}')]
            src = cands[0] if cands else name
            arch[src] = (md, files)
            for c in md['cases']:
                tot[c['status']['result']] += 1
                if src in fork:
                    ftot[c['status']['result']] += 1
            nf += src in fork
        print(f'== {cfg}: chain {chain_of(cfg)}: non-PASS GH actual {len(a)}, expected {len(e)}, new {len(new)}, '
              f'vanished {len(gone)}, status-changed {len(chg)}; edgy +{plus} -{minus}; fork tests with archive {nf}, '
              f'their cases {dict(ftot)}; all GH cases {sum(tot.values())}')
        for kind, keys in (('NEW', new), ('VANISHED', gone), ('CHANGED', chg)):
            for k in keys:
                allrows.append({'cfg': cfg, 'kind': kind, 'test': k[0], 'type': k[1], 'args': k[2],
                                'fork': k[0] in fork, 'actual': a.get(k, ('PASS', ''))[0],
                                'expected': e.get(k, ('PASS', ''))[0]})
        for r in allrows:
            if r['cfg'] != cfg or r['test'] not in arch:
                continue
            md, files = arch[r['test']]
            for i, c in enumerate(md['cases'], 1):
                if r['args'] == ' '.join(c.get('args', [])) or r['args'] == c.get('args'):
                    r['case'] = i
            r['meta'] = md['cases']
            r['files'] = files
json.dump(allrows, open(outdir + '/rows.json', 'w'))
print('rows', len(allrows), 'fork', sum(r['fork'] for r in allrows))
