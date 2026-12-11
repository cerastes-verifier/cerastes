#!/usr/bin/env python3
# usage: cfe_tests.py files... : the series' tests through the cerastes front end (cerastes-fe.sh of m4.5f3-edg built against the series, with the probe row
# {"ghost","(D)","r|v|s"} and cerastes.h's probe): edg::r_ghost -> cerastes::ghost, edg::r_pre -> cerastes::requires, GNU modes dropped (the wrapper is clang mode).
import sys, re, subprocess, os, tempfile
E = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-edg'
D = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s2/edg-fork/cfe'
W = os.environ.get('CFE_W', E + '/build/override/cerastes-fe.sh')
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
    text2 = text.replace('edg::r_ghost', 'cerastes::ghost').replace('edg::r_pre', 'cerastes::requires')
    td = tempfile.mkdtemp(dir=D)
    g = os.path.join(td, os.path.basename(f))
    open(g, 'w').write(text2)
    opts = [o for o in hd.get('options_all', '').split() if o not in ('--g++', '--gcc')]
    cases = int(hd['cases']) if 'cases' in hd else 1
    ok = 0; bad = []
    for n in range(1, cases + 1):
        p = subprocess.run([W] + opts + ['-DTEST_NUMBER=%d' % n, g], capture_output=True, text=True, timeout=300, cwd=td)
        out = p.stdout + p.stderr
        out = out.replace('cerastes::ghost', 'edg::r_ghost').replace('cerastes::requires', 'edg::r_pre')
        flat = re.sub(r'[ ]*\n[ ]*', ' ', out)
        want_fail = hd.get('type') == 'fn'
        why = None
        if (p.returncode != 0) != want_fail: why = 'rc %d' % p.returncode
        else:
            for r in rx:
                if not (re.search(r, out, re.M) or re.search(r, flat, re.M)): why = 'regex'; break
        if why: bad.append((n, why, out))
        else: ok += 1
    tot += len(bad)
    print('%-48s %d ok %d FAIL %s' % (os.path.basename(f), ok, len(bad), ' '.join('%d(%s)' % (n, w) for n, w, _ in bad)))
    if os.environ.get('V'):
        for n, w, o in bad: print('  case', n, w, '|', o[:700].replace('\n', ' / '))
print('failures:', tot)
