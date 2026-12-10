#!/usr/bin/env python3
# Run every //type:fp and //type:fn test of the fork's tests/tests/<dirs> with two cpfe binaries and report differing output
# (addresses normalized).  usage: fpdiff.py BASE_BIN NEW_BIN dir...   (at most 3 processes)
import sys, re, subprocess, glob, os, tempfile
from concurrent.futures import ThreadPoolExecutor
D = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s1/edg-fork'
F = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork'
env = dict(os.environ, EDG_BASE=F + '/bases/docker/dev-env/clang')
base, new = os.path.abspath(sys.argv[1]), os.path.abspath(sys.argv[2])
def run(binp, path, opts, defs, cwd):
    cmd = [binp, '--clang_version=210108'] + (['--no_code_gen'] if '--il_display' not in opts else []) + opts + defs + [path]
    try:
        p = subprocess.run(cmd, capture_output=True, text=True, timeout=120, cwd=cwd, env=env)
        out = re.sub(r'@[0-9a-f]{3,}', '@X', p.stdout + p.stderr)
        out = re.sub(r'(time_of_compilation|IL BUILD TIME).*', '', out)
        return p.returncode, out
    except subprocess.TimeoutExpired:
        return -1, 'TIMEOUT'
jobs = []
for g in sys.argv[3:]:
    for f in sorted(glob.glob(F + '/tests/tests/' + g + '/*') + glob.glob(F + '/tests/tests/' + g)):
        if os.path.isdir(f) or '.rto' in f: continue
        try: head = open(f, errors='replace').read().split('\n')[:40]
        except Exception: continue
        hd = {}
        for l in head:
            m = re.match(r'//(\w+):(.*)', l)
            if m: hd[m.group(1)] = m.group(2).strip()
        if hd.get('type') not in ('fp', 'fn'): continue
        opts = (hd.get('options_all', '') + ' ' + hd.get('options', '')).split()
        opts = [o for o in opts if not o.startswith('--no_code_gen')]
        if ':' in ' '.join(opts): opts = [o for o in ' '.join(opts).split(':')[0].split()]
        cases = int(hd.get('cases', '1') or 1) if hd.get('type') == 'fn' else 1
        for n in range(1, cases + 1):
            jobs.append((f, opts, ['-DTEST_NUMBER=%d' % n] if hd.get('type') == 'fn' else []))
def one(j):
    f, opts, defs = j
    with tempfile.TemporaryDirectory(dir=D + '/scratch') as td:
        return j, run(base, f, opts, defs, td), run(new, f, opts, defs, td)
nd = 0
with ThreadPoolExecutor(max_workers=3) as ex:
    for j, a, b in ex.map(one, jobs):
        if a != b:
            nd += 1
            print('DIFF', os.path.basename(j[0]), j[2], 'rc', a[0], b[0])
            if nd <= 5:
                import difflib
                for l in list(difflib.unified_diff(a[1].split('\n'), b[1].split('\n'), lineterm='', n=0))[:12]: print('   ', l[:200])
print('ran', len(jobs), 'cases; differ', nd)
