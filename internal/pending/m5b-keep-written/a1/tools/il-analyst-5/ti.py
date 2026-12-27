#!/usr/bin/env python3
"""T-I: the completed IL display of every file by the pin's cerastes-fe and by the new one, compared.

usage: ti.py --list LIST --out TSV [--jobs N] [--new BIN]
Addresses are numbered by first appearance, the `origin:` lines and the line of the compilation time are removed.
Output: path mode SAME|DIFF|FAIL n-diff-lines; a unified diff (addresses blanked; if that is empty, numbered) of every
DIFF is written to DIFFS/.
"""
import argparse, difflib, hashlib, os, re, shlex, shutil, subprocess, sys, tempfile
from multiprocessing import Pool
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import tv2

A3 = tv2.A3
PINFE = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/a1/il-analyst-4/s4/out/cerastes-fe'  # T-I part 5: the old side is kw-snap-4
NEWFE = os.path.join(A3, 's4', 'out', 'cerastes-fe')
DIFFS = os.path.join(A3, 'ti-diffs')
ADDR = re.compile(r'@([0-9a-f]+)')


DROP = re.compile(r'^(?:origin:|time_of_compilation:)[^\n]*\n', re.M)
TIME = re.compile(r'\d\d:\d\d:\d\d')
DATE = re.compile(r'(?:Jan|Feb|Mar|Apr|May|Jun|Jul|Aug|Sep|Oct|Nov|Dec) [ 0-9]\d \d{4}')


def normalize(text):
    """The display with addresses numbered by first appearance, without the field's lines and the run's time (the
    compilation time, __TIME__, __DATE__, __TIMESTAMP__: the two front ends run at different moments)."""
    ids = {}

    def num(m):
        return '@' + ids.setdefault(m.group(1), str(len(ids)))

    return ADDR.sub(num, DATE.sub('DATE', TIME.sub('HH:MM:SS', DROP.sub('', text))))


def gdb_batch(tmp, fe, batch, tag):
    names = {}
    jobs = os.path.join(tmp, 'jobs' + tag)
    with open(jobs, 'w') as jf:
        for i, (path, mode, extra) in enumerate(batch):
            out = os.path.join(tmp, '%s%d.il' % (tag, i))
            names[out] = i
            jf.write(out + '\t' + ' '.join(shlex.quote(x) for x in tv2.fe_command(path, mode, extra, fe)[1:]) + '\n')
    env = dict(os.environ, EDG_BASE=os.path.join(tv2.PIN, 'edg-base'), JOBS=jobs)
    p = subprocess.run(['nice', '-n', '10', 'gdb', '-batch', '-nx', '-x', os.path.join(HERE, 'gdbcomplete.py'), fe],
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=env, text=True, errors='replace')
    status = {}
    for line in p.stdout.splitlines():
        if line.startswith('DONE\t'):
            _, out, st = line.split('\t', 2)
            status[names[out]] = (out, st)
    return status


def run_batch(batch):
    tmp = tempfile.mkdtemp(prefix='ti', dir=tv2.TMP)
    res = []
    try:
        olds = gdb_batch(tmp, PINFE, batch, 'o')
        news = gdb_batch(tmp, NEWFE_G, batch, 'n')
        for i, (path, mode, extra) in enumerate(batch):
            o, n = olds.get(i), news.get(i)
            if o is None or n is None or not o[1].startswith('added=') or not n[1].startswith('added='):
                res.append([path, mode, 'FAIL', 'old=%s new=%s' % (o and o[1], n and n[1])])
                continue
            a = normalize(open(o[0], errors='replace').read())
            b = normalize(open(n[0], errors='replace').read())
            os.unlink(o[0])
            os.unlink(n[0])
            if a == b:
                res.append([path, mode, 'SAME', str(len(a))])
                continue
            # the system's diff: difflib is quadratic on a display of 400,000 lines
            fa, fb = os.path.join(tmp, 'a'), os.path.join(tmp, 'b')
            kind = 'blank'
            for blank in (True, False):
                with open(fa, 'w') as f:
                    f.write(ADDR.sub('@X', a) if blank else a)
                with open(fb, 'w') as f:
                    f.write(ADDR.sub('@X', b) if blank else b)
                d = subprocess.run(['diff', '-U8', fa, fb], stdout=subprocess.PIPE, text=True,
                                   errors='replace').stdout.split('\n')
                if len(d) > 1:
                    break
                kind = 'numbered-only'
            h = hashlib.sha1((path + mode).encode()).hexdigest()[:10]
            name = os.path.basename(path) + '.' + mode + '.' + h + '.diff'
            with open(os.path.join(DIFFS, name), 'w') as f:
                f.write('\n'.join(d[:4000]) + '\n')
            res.append([path, mode, 'DIFF', '%s %d %s' % (kind, len(d), name)])
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    return len(batch), res


def init(fe):
    global NEWFE_G
    NEWFE_G = fe


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--list', required=True)
    ap.add_argument('--out', required=True)
    ap.add_argument('--jobs', type=int, default=4)
    ap.add_argument('--new', default=NEWFE)
    a = ap.parse_args()
    os.makedirs(DIFFS, exist_ok=True)
    os.makedirs(tv2.TMP, exist_ok=True)
    jobs = []
    for line in open(a.list):
        line = line.rstrip('\n')
        if line:
            p, m, x = (line.split('\t') + ['', ''])[:3]
            jobs.append((p, m, x))
    batches = [jobs[i:i + 6] for i in range(0, len(jobs), 6)]
    done = 0
    mark = 0
    with Pool(a.jobs, initializer=init, initargs=(a.new,), maxtasksperchild=20) as pool, open(a.out, 'w') as out:
        for n, res in pool.imap_unordered(run_batch, batches, chunksize=1):
            for r in res:
                out.write('\t'.join(r) + '\n')
            out.flush()
            done += n
            if done // 1000 > mark:
                mark = done // 1000
                print(done, '/', len(jobs), file=sys.stderr, flush=True)
    print('done', done, file=sys.stderr)


if __name__ == '__main__':
    main()
