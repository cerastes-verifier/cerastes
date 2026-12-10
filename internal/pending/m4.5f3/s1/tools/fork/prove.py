#!/usr/bin/env python3
# usage: prove.py <parent-bin> <self-bin> test... : runs sftrun with each binary; prints a one-line summary per test
import sys, subprocess, os, re
D = os.path.dirname(os.path.abspath(__file__))
par, slf = os.path.abspath(sys.argv[1]), os.path.abspath(sys.argv[2])
for t in sys.argv[3:]:
    res = []
    for b in (slf, par):
        p = subprocess.run(['python3', D + '/sftrun.py', t], capture_output=True, text=True, env=dict(os.environ, CPFE_BIN=b))
        ok = len(re.findall(r'^ok ', p.stdout, re.M)); bad = len(re.findall(r'^FAIL', p.stdout, re.M))
        res.append((ok, bad))
    print('%-45s self: %d ok %d fail | parent: %d ok %d fail' % (os.path.basename(t), res[0][0], res[0][1], res[1][0], res[1][1]))
