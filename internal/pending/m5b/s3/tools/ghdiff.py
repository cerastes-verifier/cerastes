#!/usr/bin/env python3
# usage: ghdiff.py <edg tree> <old bin dir> <new bin dir> [cpfe|cpfe-cp]: every case of every tests/tests/changes/GH-*.sft.c[pp]
# of the tree, run by both binaries (the harness's way, as tools/sft2.py), the outputs and exit codes compared; and whether
# each case meets its header's expectation under the new binary.  Two cpfe processes at once at most.
import glob, os, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
tree, old, new = sys.argv[1:4]
exe = sys.argv[4] if len(sys.argv) > 4 else 'cpfe'
env = dict(os.environ, EDG_BASE=tree + '/bases/docker/dev-env/gcc')
jobs = []
for f in sorted(glob.glob(tree + '/tests/tests/changes/GH-*.sft.c*')):
    hd, rx = {}, []
    for line in open(f, errors='replace').read().split('\n')[:60]:
        m = re.match(r'//(\w+):(.*)', line)
        if m:
            if m.group(1) == 'match_regex':
                rx.append(m.group(2))
            else:
                hd.setdefault(m.group(1), m.group(2).strip())
    entries = hd['options'].split(':') if 'options' in hd else []
    cases = max(int(hd.get('cases', 1)), len(entries))
    for n in range(1, cases + 1):
        opts = (entries[n - 1].split() if n <= len(entries) else []) + hd.get('options_all', '').split()
        jobs.append((f, n, opts, hd.get('type'), rx))
def run(b, f, opts, n):
    cmd = [os.path.join(b, exe), '--no_wrap_diagnostics'] + ([] if '--il_display' in opts else ['--no_code_gen']) + opts + ['-DTEST_NUMBER=%d' % n, f]
    with tempfile.TemporaryDirectory() as td:
        p = subprocess.run(cmd, capture_output=True, text=True, errors='replace', timeout=300, cwd=td, env=env)
    return p.returncode, re.sub(r'0x[0-9a-f]+|@[0-9a-f]{3,}', 'ADDR', p.stdout + p.stderr)
def one(j):
    f, n, opts, ty, rx = j
    a = run(old, f, opts, n)
    b = run(new, f, opts, n)
    bad = None
    if ty in ('fn', 'fp'):
        if (b[0] != 0) != (ty == 'fn'):
            bad = 'rc %d' % b[0]
        elif any(not re.search(r, b[1], re.M) for r in rx):
            bad = 'regex'
    return os.path.basename(f), n, a != b, bad, ty
with ThreadPoolExecutor(2) as ex:
    res = list(ex.map(one, jobs))
files = sorted({r[0] for r in res})
print('%s: test files %d, cases %d' % (exe, len(files), len(res)))
for f in files:
    d = [r[1] for r in res if r[0] == f and r[2]]
    if d:
        print('  differs  %-52s cases %s' % (f, ' '.join(map(str, d))))
for r in res:
    if r[3]:
        print('  not met under the new binary (%s): %s case %d: %s' % (r[4], r[0], r[1], r[3]))
