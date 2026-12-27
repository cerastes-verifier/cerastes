#!/usr/bin/env python3
"""The 62 wrong programs by the pin, kw-snap-4 and the final tip: exit status, diagnostics, and the IL display (plain;
addresses blanked, time and the include path of cerastes.h removed). usage: wp.py [jobs]"""
import os, re, subprocess, sys, tempfile, difflib
from multiprocessing import Pool
D = os.path.dirname(os.path.abspath(__file__))
S = os.path.dirname(D)
sys.path.insert(0, D + '/tools')
import ti
SIDES = {'pin': [S + '/pin/fe.sh', None], 'kw4': [D + '/fe.sh', S + '/il-analyst-4/s4/out/cerastes-fe'],
         'tip': [D + '/fe.sh', D + '/s4/out/cerastes-fe']}
INC = re.compile(r'/home/matt/Documents/cerastes/cerastes/\.claude/worktrees/m5b/include|' + re.escape(S) +
                 r'/il-analyst-3/cerastes/include')
VINC = re.compile(re.escape(S) + r'/(?:pin/vlibc-include)')
OUT = D + '/wp'


def run(job):
    n, name, path = job
    res = {}
    for side, (sh, fe) in SIDES.items():
        env = dict(os.environ)
        if fe:
            env['FE'] = fe
        o = D + '/tmp/wp%d.%s.out' % (n, side)
        with open(o, 'wb') as f:
            p = subprocess.run(['nice', '-n', '10', sh, '--c++20', path], stdout=f, stderr=subprocess.PIPE, env=env)
        err = INC.sub('CINC', p.stderr.decode(errors='replace'))
        text = ti.ADDR.sub('@X', ti.DATE.sub('DATE', ti.TIME.sub('HH:MM:SS', ti.DROP.sub('', INC.sub('CINC', open(o, errors='replace').read())))))
        with open(o, 'w') as f:
            f.write(text)
        res[side] = (p.returncode, err, o, len(text))
    cmpr = {}
    for side in ('pin', 'kw4'):
        a, b = res[side], res['tip']
        same_il = open(a[2]).read() == open(b[2]).read()
        cmpr[side] = (a[0], same_il)
        if not same_il:
            d = subprocess.run(['diff', '-U12', a[2], b[2]], stdout=subprocess.PIPE, text=True, errors='replace').stdout
            with open(OUT + '/%02d.%s-tip.diff' % (n, side), 'w') as f:
                f.write(d[:400000])
    with open(OUT + '/%02d.err' % n, 'w') as f:
        for side in SIDES:
            f.write('== %s exit=%d\n%s' % (side, res[side][0], res[side][1]))
    for side in SIDES:
        os.unlink(res[side][2])
    return (n, name, {s: res[s][0] for s in SIDES}, {s: res[s][3] for s in SIDES},
            res['pin'][1] == res['tip'][1], res['kw4'][1] == res['tip'][1], cmpr['pin'][1], cmpr['kw4'][1])


def main():
    os.makedirs(OUT, exist_ok=True)
    jobs = []
    for l in open(D + '/wp.rows'):
        n, name, path = l.rstrip('\n').split('\t')
        jobs.append((int(n), name, path))
    with Pool(int(sys.argv[1]) if len(sys.argv) > 1 else 2) as pool, open(D + '/wp.tsv', 'w') as out:
        out.write('n\tname\texit pin/kw4/tip\tsize pin/kw4/tip\tdiag pin=tip\tdiag kw4=tip\tIL pin=tip\tIL kw4=tip\n')
        for r in pool.imap(run, jobs):
            out.write('%d\t%s\t%d/%d/%d\t%d/%d/%d\t%s\t%s\t%s\t%s\n' % (r[0], r[1], r[2]['pin'], r[2]['kw4'], r[2]['tip'],
                      r[3]['pin'], r[3]['kw4'], r[3]['tip'], r[4], r[5], r[6], r[7]))
            out.flush()


if __name__ == '__main__':
    main()
