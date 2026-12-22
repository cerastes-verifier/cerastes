#!/usr/bin/env python3
"""drv.py files...: c1's hook on each file first, then the three compile-mode markers; prints what c1 lets through and diverges."""
import sys, os, re, subprocess, tempfile, threading
from multiprocessing.pool import ThreadPool
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import oracle
B = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11'
def c1(path, tmp):
    r = subprocess.run([B + '/frozen/c1/cerastes', 'verify', path, '--std=' + ('c++20' if path.endswith('.cpp') else 'c23'),
                        '--cerastes_verify_selftest=silicon_timeout'], capture_output=True, timeout=60, cwd=tmp)
    o = (r.stdout + r.stderr).decode('utf-8', 'replace')
    if 'Silicon did not finish within 0 seconds' in o: return 'THROUGH', o
    tags = re.findall(r'#cerastes-(\w+)', o)
    if tags: return ','.join(sorted(set(tags))), o
    if 'nothing to verify' in o: return 'nothing', o
    m = re.findall(r'error #(\d+)', o)
    if m: return 'fe#' + m[0], o
    return 'other', o

TOK = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|[A-Za-z_0-9]+|\S')
def toks(text):
    return TOK.findall('\n'.join(l for l in text.split('\n') if not l.lstrip().startswith('#')))
def etokens(path, tmp):
    """(edg, gcc, clang) token lists of -E output, None where rejected"""
    cpp = path.endswith('.cpp'); env = oracle.env
    inc = env['EDG_CLANG_INCL_SCRAPE' if cpp else 'EDG_CLANG_CINCL_SCRAPE'].split(':')
    def run(cmd, **kw):
        try: r = subprocess.run(cmd, capture_output=True, timeout=20, cwd=tmp, **kw)
        except subprocess.TimeoutExpired: return None
        if r.returncode != 0: return None
        return toks(r.stdout.decode('utf-8', 'replace'))
    e = run([env['CPFE'], '--clang_version=' + env['EDG_CLANG_VER_SCRAPE']] + ['--sys_include=' + d for d in inc] +
            ['-I', oracle.W + '/include', '--c++20' if cpp else '--c23', '-E', path], env=dict(os.environ, EDG_BASE=env['EDG_BASE']))
    if e is None: return (None, None, None)
    std = '-std=c++20' if cpp else '-std=c23'
    return (e, run([env['CERASTES_GCC_CXX' if cpp else 'CERASTES_GCC_CC'], std, '-I', oracle.W + '/include', '-E', '-P', path]),
            run([env['CERASTES_CLANG_CXX' if cpp else 'CERASTES_CLANG_CC'], std, '-I', oracle.W + '/include', '-E', '-P', path]))
