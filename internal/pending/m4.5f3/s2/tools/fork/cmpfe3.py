#!/usr/bin/env python3
# Compare the walker listing and diagnostics of cerastes-fe built against the pin with cerastes-fe built against the series,
# both from the same cerastes tree (.../m4.5f3-edg, fff1fa2f), over its tests/ corpus.  At most 3 processes at a time.
# usage: cmpfe2.py [step] [out]
import subprocess, os, sys, glob
from concurrent.futures import ThreadPoolExecutor
D = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s2/edg-fork/series'
E = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-edg'
F = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork'
BASE = E + '/build/override-pin/cerastes-fe'
NEW = E + '/build/override/cerastes-fe'
CINC = '/usr/lib/llvm-21/lib/clang/21/include:/usr/local/include:/usr/include/x86_64-linux-gnu:/usr/include'
CXXINC = '/usr/lib/llvm-21/include/c++/v1:' + CINC
def run(binp, f):
    env = dict(os.environ, EDG_BASE=F + '/bases/docker/dev-env/clang')
    inc = CINC if f.endswith('.c') else CXXINC
    args = ['--sys_include=' + d for d in inc.split(':')] + ['--sys_include=' + E + '/include', '--sys_include=' + '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/third_party/vlibc/include']
    mode = '--c23' if f.endswith('.c') else '--c++20'
    try:
        p = subprocess.run([binp, '--clang_version=210108'] + args + [mode, '--cerastes_walk', f], capture_output=True, text=True, timeout=120, env=env, cwd=E)
        return (p.returncode, p.stdout + p.stderr)
    except subprocess.TimeoutExpired:
        return (-9, 'TIMEOUT')
def one(f):
    return f, run(BASE, f), run(NEW, f)
files = sorted(glob.glob(E + '/tests/**/*.c', recursive=True) + glob.glob(E + '/tests/**/*.cpp', recursive=True))
step = int(sys.argv[1]) if len(sys.argv) > 1 else 1
files = files[::step]
nd = 0
out = open(sys.argv[2] if len(sys.argv) > 2 else D + '/cmpfe2.out', 'w')
with ThreadPoolExecutor(max_workers=2) as ex:
    for i, (f, a, b) in enumerate(ex.map(one, files)):
        if a != b:
            nd += 1
            out.write('DIFF %s\n  base rc %s: %s\n  new  rc %s: %s\n' % (f, a[0], a[1][:300].replace('\n', ' / '), b[0], b[1][:300].replace('\n', ' / ')))
            out.flush()
        if i % 500 == 0:
            out.write('# %d/%d done, %d differ\n' % (i, len(files), nd)); out.flush()
out.write('ran %d files, %d differ\n' % (len(files), nd))
out.close()
