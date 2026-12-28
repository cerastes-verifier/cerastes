#!/usr/bin/env python3
"""Every run of a T-I list by the pin's and the tip's cerastes-fe, no IL display, with the diagnostic options the driver
passes (--cerastes_print_edg_command): exit status and the whole output (addresses, time and date blanked).
usage: msgs.py --list LIST --out TSV [--jobs N]; a run that differs writes msgs/<n>.txt."""
import argparse, os, re, subprocess, sys, hashlib
from multiprocessing import Pool
D = os.path.dirname(os.path.abspath(__file__))
S = os.path.dirname(D)
sys.path.insert(0, D + '/tools')
import tv2, ti

DRV = ['--display_error_number', '--no_wrap_diagnostics', '--no_colors',
       '--diag_suppress=61,62,63,39,179,68,69,188,546,940,1305,2803', '--no_use_before_set_warnings',
       '--diag_error=161,1675', '--diag_error=1665', '--diag_error=1422,1654,26,3255', '--diag_error=144,167',
       '--diag_error=175', '--diag_error=pp_value_wraps']
PIN = S + '/pin/cerastes-fe'
TIP = D + '/s4/out/cerastes-fe'
PINC = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/include'
TINC = S + '/il-analyst-3/cerastes/include'


def one(fe, path, mode, extra):
    cmd = tv2.fe_command(path, mode, extra, fe)
    i = cmd.index('--il_display')
    cmd[i:i + 1] = DRV
    cmd.insert(cmd.index('--' + mode), '--sys_include=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/include')
    if fe == PIN:
        cmd = [x.replace(TINC, PINC) for x in cmd]
    env = dict(os.environ, EDG_BASE=S + '/pin/edg-base')
    p = subprocess.run(['timeout', '300'] + cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=env,
                       cwd=D + '/tmp/cwd')
    out = ti.DATE.sub('DATE', ti.TIME.sub('T', ti.ADDR.sub('@X', p.stdout.decode(errors='replace'))))
    return p.returncode, out.replace(PINC, 'CINC').replace(TINC, 'CINC')


def run(job):
    path, mode, extra = job
    a = one(PIN, path, mode, extra)
    b = one(TIP, path, mode, extra)
    name = ''
    if a != b:
        name = hashlib.sha1((path + mode + extra).encode()).hexdigest()[:10] + '.txt'
        with open(D + '/msgs2/' + name, 'w') as f:
            f.write('%s %s %s\n== pin exit=%d\n%s\n== tip exit=%d\n%s' % (path, mode, extra, a[0], a[1][:20000], b[0], b[1][:20000]))
    return path, mode, a[0], b[0], a == b, name


if __name__ == '__main__':
    ap = argparse.ArgumentParser()
    ap.add_argument('--list', required=True)
    ap.add_argument('--out', required=True)
    ap.add_argument('--jobs', type=int, default=6)
    a = ap.parse_args()
    os.makedirs(D + '/msgs2', exist_ok=True)
    jobs = []
    for line in open(a.list):
        line = line.rstrip('\n')
        if line:
            p, m, x = (line.split('\t') + ['', ''])[:3]
            jobs.append((p, m, x))
    n = 0
    with Pool(a.jobs) as pool, open(a.out, 'w') as out:
        for path, mode, ea, eb, same, name in pool.imap_unordered(run, jobs, chunksize=4):
            out.write('%s\t%s\t%d\t%d\t%s\t%s\n' % (path, mode, ea, eb, 'SAME' if same else 'DIFF', name))
            out.flush()
            n += 1
            if n % 3000 == 0:
                print(n, '/', len(jobs), file=sys.stderr, flush=True)
    print('done', n, file=sys.stderr)
