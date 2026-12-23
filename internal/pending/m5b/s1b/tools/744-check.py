#!/usr/bin/env python3
# usage: check.py <cpfe> [file...] -- per case of the fn tests: exactly one error, on the expected line
import json, os, re, subprocess, sys, tempfile
T = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork-744/tests/tests/changes'
F = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork-744'
expect = json.load(open(os.path.dirname(os.path.abspath(__file__)) + '/expect.json'))
env = dict(os.environ, EDG_BASE=F + '/bases/docker/dev-env/gcc')
for name, cases in expect.items():
    if len(sys.argv) > 2 and name not in sys.argv[2:]: continue
    std = [l for l in open(T + '/' + name).read().split('\n') if l.startswith('//options_all:')][0].split(':', 1)[1].split()
    good, bad = 0, []
    for n, line in cases.items():
        with tempfile.TemporaryDirectory() as td:
            p = subprocess.run([sys.argv[1], '--no_wrap_diagnostics', '--no_code_gen', '-DTEST_NUMBER=%s' % n] + std + [T + '/' + name], capture_output=True, text=True, cwd=td, env=env, timeout=60)
        errs = [int(x) for x in re.findall(r'line (\d+): error', p.stdout + p.stderr)]
        notes = [int(x) for x in re.findall(r'the other declaration is at line (\d+)', p.stdout + p.stderr)]
        errs = errs + notes
        if errs == line: good += 1
        else: bad.append((int(n), line, errs))
    print('%-40s %d of %d exact; otherwise (case, expected, got): %s' % (name, good, len(cases), bad))
