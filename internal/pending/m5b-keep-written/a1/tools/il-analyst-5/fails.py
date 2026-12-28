#!/usr/bin/env python3
"""The runs ti4 could not complete (the front end ends before the display): exit status and whole output of both
binaries (addresses, time and date blanked). usage: fails.py TSV..."""
import os, sys, subprocess, re
from multiprocessing import Pool
D = os.path.dirname(os.path.abspath(__file__))
S = os.path.dirname(D)
sys.path.insert(0, D + '/tools')
import tv2, ti


def run(job):
    path, mode, extra = job
    res = []
    for fe in (ti.PINFE, ti.NEWFE):
        env = dict(os.environ, EDG_BASE=S + '/pin/edg-base')
        p = subprocess.run(['nice', '-n', '10', 'timeout', '300'] + tv2.fe_command(path, mode, extra, fe),
                           stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=env)
        out = ti.DATE.sub('DATE', ti.TIME.sub('T', ti.ADDR.sub('@X', ti.DROP.sub('', p.stdout.decode(errors='replace')))))
        res.append((p.returncode, out))
    return job, res[0][0], res[1][0], res[0][1] == res[1][1], res[0][1][-400:], res[1][1][-400:]


if __name__ == '__main__':
    lst = {}
    for l in open(D + '/ti.list'):
        p, m, x = (l.rstrip('\n').split('\t') + ['', ''])[:3]
        lst[(p, m)] = (p, m, x)
    jobs = []
    for f in sys.argv[1:]:
        for l in open(f):
            r = l.rstrip('\n').split('\t')
            if r[2] == 'FAIL':
                jobs.append(lst[(r[0], r[1])])
    n = same = 0
    with Pool(4) as pool, open(D + '/fails.tsv', 'w') as o:
        for job, a, b, eq, ta, tb in pool.imap_unordered(run, jobs):
            n += 1
            same += a == b and eq
            o.write('%s\t%s\t%d\t%d\t%s\n' % (job[0], job[1], a, b, eq))
            if not (a == b and eq):
                print('DIFF', job[0], job[1], a, b, '\n  old:', ta[-300:], '\n  new:', tb[-300:])
    print('failed runs', n, 'same exit and output', same)
