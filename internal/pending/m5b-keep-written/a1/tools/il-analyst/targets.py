#!/usr/bin/env python3
"""targets.py LIST: for every `ck_string` of literal kind "not a literal" held as an address target, whether each address
constant that names it has an expression (C1 (a) covers it)."""
import collections, os, shlex, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import tv, ildisp
from multiprocessing import Pool


def one(job):
    path, mode, extra = job
    with tempfile.TemporaryDirectory(dir=tv.TMP) as tmp:
        out = os.path.join(tmp, 'o.il')
        with open(os.path.join(tmp, 'jobs'), 'w') as jf:
            jf.write(out + '\t' + ' '.join(shlex.quote(x) for x in tv.fe_command(path, mode, extra, tv.FE)[1:]) + '\n')
        env = dict(os.environ, EDG_BASE=os.path.join(tv.PIN, 'edg-base'), JOBS=os.path.join(tmp, 'jobs'))
        subprocess.run(['nice', '-n', '10', 'gdb', '-batch', '-nx', '-x', os.path.join(HERE, 'gdbcomplete.py'), tv.FE],
                       env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        recs = ildisp.parse(open(out, errors='replace'))
    reached, refby, _ = ildisp.Unit(recs).walk()
    res = collections.Counter()
    for a in reached:
        c = recs.get(a)
        if c is None or c.kind != 'constant' or c.a.get('ck') != 'ck_string' or \
                c.a.get('literal_kind') != 'not a literal' or 'has.expr' in c.a:
            continue
        for ref, p in refby.get(a, []):
            r = recs.get(ref)
            if r is not None and r.kind == 'constant':
                res['address constant ' + ('with' if 'has.expr' in r.a else 'WITHOUT') + ' an expression'] += 1
    return res


if __name__ == '__main__':
    jobs = [tuple((l.rstrip('\n').split('\t') + ['', ''])[:3]) for l in open(sys.argv[1])]
    total = collections.Counter()
    with Pool(4) as pool:
        for r in pool.imap_unordered(one, jobs):
            total.update(r)
    print(len(jobs), 'runs:', dict(total))
