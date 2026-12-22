#!/usr/bin/env python3
"""Compile-mode markers of the three front ends.  EDG: stock cpfe's generated C (NOT -E: EDG's -E ends a raw string on a
directive line at the line's end, its compile mode does not).  gcc/clang: -S assembly symbols."""
import os, re, subprocess, sys
W = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6'
env = {}
for l in open(W + '/build/env.sh'):
    m = re.match(r'export (\w+)="(.*)"', l)
    if m: env[m.group(1)] = m.group(2)
def edg(path, cpp, tmp):
    inc = env['EDG_CLANG_INCL_SCRAPE' if cpp else 'EDG_CLANG_CINCL_SCRAPE'].split(':')
    out = os.path.join(tmp, 'edg.%d.int.c' % os.getpid())
    try: os.unlink(out)
    except FileNotFoundError: pass
    r = subprocess.run([env['CPFE'], '--clang_version=' + env['EDG_CLANG_VER_SCRAPE']] + ['--sys_include=' + d for d in inc] +
                       ['-I', W + '/include', '--c++20' if cpp else '--c23', '--gen_c_file_name=' + out, path], capture_output=True, timeout=20, cwd=tmp, env=dict(os.environ, EDG_BASE=env['EDG_BASE']))
    if r.returncode != 0 or not os.path.exists(out): return None, (r.stdout + r.stderr).decode('utf-8', 'replace')
    t = open(out, 'rb').read().decode('latin-1')
    return tuple(sorted(set(re.findall(r'\bint ([MU]_\d+) =', t)))), (r.stdout + r.stderr).decode('utf-8', 'replace')
def native(cc, path, cpp, tmp):
    r = subprocess.run([cc, '-std=c++20' if cpp else '-std=c23', '-I', W + '/include', '-S', '-o', '-', '-O0', path], capture_output=True, timeout=30, cwd=tmp)
    if r.returncode != 0: return None, r.stderr.decode('utf-8', 'replace')
    return tuple(sorted(set(re.findall(r'^([MU]_\d+):', r.stdout.decode('latin-1'), re.M)))), r.stderr.decode('utf-8', 'replace')
def three(path, tmp):
    cpp = path.endswith('.cpp')
    e = edg(path, cpp, tmp)[0]
    if e is None: return (None, None, None)
    return (e, native(env['CERASTES_GCC_CXX' if cpp else 'CERASTES_GCC_CC'], path, cpp, tmp)[0],
            native(env['CERASTES_CLANG_CXX' if cpp else 'CERASTES_CLANG_CC'], path, cpp, tmp)[0])
def divergent(t):
    e, g, c = t
    return e is not None and ((g is not None and g != e) or (c is not None and c != e))
if __name__ == '__main__':
    import tempfile
    d = tempfile.mkdtemp()
    for f in sys.argv[1:]:
        t = three(os.path.abspath(f), d)
        print(os.path.basename(f), 'edg=%s gcc=%s clang=%s' % tuple('rej' if x is None else ','.join(x) or '-' for x in t), 'DIVERGENT' if divergent(t) else '')
