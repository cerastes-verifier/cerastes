#!/usr/bin/env python3
# A minimal runner for the fork's //type:fn and //type:fp tests (the harness is edgy): runs the cpfe given by
# CPFE_BIN (default: the FP stock build) and checks the match_regex lines.  Usage: sftrun.py file...
import sys, re, subprocess, os, tempfile
D = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s1/edg-fork'
F = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork'
binp = os.environ.get('CPFE_BIN', D + '/stock/bin/cpfe')
env = dict(os.environ, EDG_BASE=F + '/bases/docker/dev-env/clang')
bad = 0
for f in sys.argv[1:]:
    text = open(f).read()
    hd = {}
    rx = []
    for l in text.split('\n')[:40]:
        m = re.match(r'//(\w+):(.*)', l)
        if m:
            if m.group(1) == 'match_regex': rx.append(m.group(2))
            else: hd[m.group(1)] = m.group(2).strip()
    opts = hd.get('options_all', '').split()
    cases = int(hd.get('cases', '1') or 1) if hd.get('type') == 'fn' else 1
    for n in range(1, cases + 1):
        defs = ['-DTEST_NUMBER=%d' % n] if hd.get('type') == 'fn' else []
        o2 = list(opts)
        cmd = [binp, '--clang_version=210108'] + (['--no_code_gen'] if '--il_display' not in o2 else []) + o2 + defs + [f]
        with tempfile.TemporaryDirectory(dir=D + '/scratch') as td:
            p = subprocess.run(cmd, capture_output=True, text=True, timeout=120, cwd=td, env=env)
        out = re.sub(r'@[0-9a-f]{3,}', '@XXXXXXXX', p.stdout + p.stderr)
        for r in rx:
            if not re.search(r, out, re.M):
                bad += 1
                print('FAIL', os.path.basename(f), 'case', n, 'regex', r[:90] + ('...' if len(r) > 90 else ''))
                if hd.get('type') == 'fn': print('   output:', out[:400].replace('\n', ' / '))
                break
        else:
            print('ok  ', os.path.basename(f), 'case', n)
print('failures:', bad)
