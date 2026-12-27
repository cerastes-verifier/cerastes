#!/usr/bin/env python3
# usage: CPFE_DIR=<build dir>/bin EDG_TREE=<edg worktree> [CG=1] [CPP=1] [V=1] [EXTRA='..'] sft2.py file...
# harness-like run of fn/fp tests (gcc base; fn: rc != 0 and the regexes; fp: rc == 0 and the regexes), one summary line
# per file, the failing cases listed.  CG=1: with code generation (no --no_code_gen); CPP=1: cpfe-cp.
# (this session's copy of internal/pending/m4.5f3/s2/tools/fork/sft2.py; the paths come from the environment)
import sys, re, subprocess, os, tempfile
F = os.environ['EDG_TREE']
binp = os.path.join(os.environ['CPFE_DIR'], 'cpfe-cp' if os.environ.get('CPP') else 'cpfe')
env = dict(os.environ, EDG_BASE=F + '/bases/docker/dev-env/gcc')
cg = bool(os.environ.get('CG'))
tot = 0
for f in sys.argv[1:]:
    f = os.path.abspath(f)
    text = open(f).read()
    hd = {}; rx = []
    for l in text.split('\n')[:60]:
        m = re.match(r'//(\w+):(.*)', l)
        if m:
            if m.group(1) == 'match_regex': rx.append(m.group(2))
            else: hd.setdefault(m.group(1), m.group(2).strip())
    # the harness's way (edgtest/runtest, traverse_cases): each //options: entry is a case of its own, TEST_NUMBER is
    # its position; further cases have no options; //options_all: goes to every case.
    entries = hd['options'].split(':') if 'options' in hd else []
    cases = max(int(hd['cases']) if 'cases' in hd else 1, len(entries))
    oall = hd.get('options_all', '').split()
    ok = 0; bad = []
    if True:
        for n in range(1, cases + 1):
            opts = (entries[n - 1].split() if n <= len(entries) else []) + oall
            cmd = [binp, '--no_wrap_diagnostics'] + os.environ.get('EXTRA', '').split() + ([] if cg or '--il_display' in opts else ['--no_code_gen']) + opts + ['-DTEST_NUMBER=%d' % n, f]
            with tempfile.TemporaryDirectory() as td:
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
