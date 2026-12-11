#!/usr/bin/env python3
# usage: mp_all.py <bindir> file... : each case of each fn/fp/rp test, full code generation, both generators, under CER_MPROT=1; reports crashes (rc >= 128)
import sys, re, subprocess, os, tempfile
F = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork'
env = dict(os.environ, EDG_BASE=F + '/bases/docker/dev-env/clang', CER_MPROT='1')
bd = sys.argv[1]
bad = n = 0
for f in sys.argv[2:]:
    text = open(f).read()
    hd = {}
    for l in text.split('\n')[:40]:
        m = re.match(r'//(\w+):(.*)', l)
        if m and m.group(1) != 'match_regex': hd[m.group(1)] = m.group(2).strip()
    opts = hd.get('options_all', '').split()
    cases = int(hd.get('cases', '1') or 1) if hd.get('type') == 'fn' else 1
    for k in range(1, cases + 1):
        defs = ['-DTEST_NUMBER=%d' % k] if hd.get('type') == 'fn' else []
        for exe, extra in (('cpfe', []), ('cpfe-cp', ['--gen_c_file_name=out.cpp'])):
            with tempfile.TemporaryDirectory(dir=os.path.dirname(os.path.abspath(__file__)) + '/mpscratch') as td:
                src = os.path.join(td, os.path.basename(f))
                open(src, 'w').write(text)
                p = subprocess.run([bd + '/' + exe, '--clang_version=210108'] + extra + opts + defs + [src], capture_output=True, text=True, timeout=120, cwd=td, env=env)
            n += 1
            if p.returncode >= 128 or p.returncode < 0:
                bad += 1
                print('CRASH', os.path.basename(f), 'case', k, exe, 'rc', p.returncode)
print('runs', n, 'crashes', bad)
