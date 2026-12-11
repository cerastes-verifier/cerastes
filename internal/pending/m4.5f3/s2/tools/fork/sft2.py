#!/usr/bin/env python3
# usage: [CPFE_BIN=..] [CG=1] [CPP=1] sft2.py file...   -- harness-like run of fn/fp tests (gcc base; fn: rc != 0 and the regexes; fp: rc == 0 and the regexes),
# one summary line per file, the failing cases listed.  CG=1: with code generation (no --no_code_gen); CPP=1: cpfe-cp.
import sys, re, subprocess, os, tempfile
D = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3'
F = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork'
binp = os.environ.get('CPFE_BIN', D + '/s1/edg-fork/stock/bin/' + ('cpfe-cp' if os.environ.get('CPP') else 'cpfe'))
env = dict(os.environ, EDG_BASE=F + '/bases/docker/dev-env/gcc')
cg = bool(os.environ.get('CG'))
tot = 0
for f in sys.argv[1:]:
    f = os.path.abspath(f)
    text = open(f).read()
    hd = {}; rx = []
    for l in text.split('\n')[:40]:
        m = re.match(r'//(\w+):(.*)', l)
        if m:
            if m.group(1) == 'match_regex': rx.append(m.group(2))
            else: hd[m.group(1)] = m.group(2).strip()
    opts = hd.get('options_all', '').split()
    cases = int(hd['cases']) if 'cases' in hd else 1
    ok = 0; bad = []
    for n in range(1, cases + 1):
        cmd = [binp] + os.environ.get('EXTRA', '').split() + ([] if cg or '--il_display' in opts else ['--no_code_gen']) + opts + ['-DTEST_NUMBER=%d' % n, f]
        with tempfile.TemporaryDirectory(dir=D + '/s2/edg-fork/w') as td:
            p = subprocess.run(cmd, capture_output=True, text=True, timeout=300, cwd=td, env=env)
        out = re.sub(r'@[0-9a-f]{3,}', '@XXXXXXXX', p.stdout + p.stderr)
        want_fail = hd.get('type') == 'fn'
        why = None
        if (p.returncode != 0) != want_fail: why = 'rc %d' % p.returncode
        else:
            for r in rx:
                if not re.search(r, out, re.M): why = 'regex'; break
        if why: bad.append((n, why, out))
        else: ok += 1
    tot += len(bad)
    print('%-48s %d ok %d FAIL %s' % (os.path.basename(f), ok, len(bad), ' '.join('%d(%s)' % (n, w) for n, w, _ in bad)))
    if os.environ.get('V'):
        for n, w, o in bad: print('  case', n, w, '|', o[:600].replace('\n', ' / '))
print('failures:', tot)
