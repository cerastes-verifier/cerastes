#!/usr/bin/env python3
# Compare the walker listing and diagnostics of the base cerastes-fe (the pin) with the series' cerastes-fe
# over the test corpus of the repository (the FP regression preview of F4).  At most 3 processes at a time.
import subprocess, os, sys, glob, hashlib
from concurrent.futures import ThreadPoolExecutor
M = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3'
E = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-edg'
F = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork'
BASE = M + '/build/cerastes-fe'
NEW = E + '/build/override/cerastes-fe'
CINC = '/usr/lib/llvm-21/lib/clang/21/include:/usr/local/include:/usr/include/x86_64-linux-gnu:/usr/include'
CXXINC = '/usr/lib/llvm-21/include/c++/v1:' + CINC
def run(binp, base_dir, f, incdir):
    # the base tree's EDG_BASE (predefined macros) is the pin's; the same content
    env = dict(os.environ, EDG_BASE=base_dir + '/bases/docker/dev-env/clang')
    inc = CINC if f.endswith('.c') else CXXINC
    args = ['--sys_include=' + d for d in inc.split(':')] + ['--sys_include=' + incdir + '/include', '--sys_include=' + M + '/third_party/vlibc/include']
    mode = '--c23' if f.endswith('.c') else '--c++20'
    try:
        p = subprocess.run([binp, '--clang_version=210108'] + args + [mode, '--cerastes_walk', f], capture_output=True, text=True, timeout=120, env=env, cwd=M)
        return (p.returncode, p.stdout + p.stderr)
    except subprocess.TimeoutExpired:
        return (-9, 'TIMEOUT')
def one(f):
    a = run(BASE, M + '/third_party/edg', f, M)
    b = run(NEW, F, f, E)
    return f, a, b
files = sorted(glob.glob(M + '/tests/**/*.c', recursive=True) + glob.glob(M + '/tests/**/*.cpp', recursive=True))
step = int(sys.argv[1]) if len(sys.argv) > 1 else 1
files = files[::step]
nd = 0
out = open(sys.argv[2] if len(sys.argv) > 2 else 'cmpfe.out', 'w')
with ThreadPoolExecutor(max_workers=3) as ex:
    for i, (f, a, b) in enumerate(ex.map(one, files)):
        if a != b:
            nd += 1
            out.write('DIFF %s\n  base rc %s: %s\n  new  rc %s: %s\n' % (f, a[0], a[1][:300].replace('\n', ' / '), b[0], b[1][:300].replace('\n', ' / ')))
            out.flush()
        if i % 500 == 0:
            out.write('# %d/%d done, %d differ\n' % (i, len(files), nd)); out.flush()
out.write('ran %d files, %d differ\n' % (len(files), nd))
out.close()
