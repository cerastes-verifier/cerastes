#!/usr/bin/env python3
# Run every //type:fn style test of the fork's tests/tests/changes (and the attribute-related others) with the
# unmodified stock cpfe (the pin) and the FP cpfe; report differing output.  Usage: diffrun.py <glob> ...
import sys, re, subprocess, glob, os, tempfile
D = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s1/edg-fork'
F = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork'
M = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3'
BASE = os.environ.get('BASE_BIN', D + '/bins/c0/cpfe')
NEW = os.environ.get('NEW_BIN', D + '/stock/bin/cpfe')
env = dict(os.environ, EDG_BASE=F + '/bases/docker/dev-env/clang')
def run(binp, path, opts, defs, cwd):
    cmd = [binp, '--clang_version=210108', '--no_code_gen'] + opts + defs + [path]
    try:
        p = subprocess.run(cmd, capture_output=True, text=True, timeout=60, cwd=cwd, env=env)
        return p.returncode, p.stdout + p.stderr
    except subprocess.TimeoutExpired:
        return -1, 'TIMEOUT'
files = []
for g in sys.argv[1:]:
    files += sorted(glob.glob(F + '/tests/tests/' + g))
nd = nt = 0
for f in files:
    head = open(f, errors='replace').read().split('\n')[:30]
    hd = {}
    for l in head:
        m = re.match(r'//(\w+):(.*)', l)
        if m: hd[m.group(1)] = m.group(2).strip()
    if hd.get('type') != 'fn': continue
    opts = (hd.get('options_all','') + ' ' + hd.get('options','')).split()
    opts = [o for o in opts if not o.startswith('--no_code_gen')]
    cases = int(hd.get('cases', '1') or 1)
    for n in range(1, cases + 1):
        defs = ['-DTEST_NUMBER=%d' % n]
        with tempfile.TemporaryDirectory(dir=D + '/scratch') as td:
            a = run(BASE, f, opts, defs, td); b = run(NEW, f, opts, defs, td)
        nt += 1
        if a != b:
            nd += 1
            print('DIFF', os.path.basename(f), 'case', n, opts)
            print('  base rc', a[0], '|', a[1][:300].replace('\n', ' / '))
            print('  new  rc', b[0], '|', b[1][:300].replace('\n', ' / '))
print('ran', nt, 'cases in', len(files), 'files;', nd, 'differ')
