#!/usr/bin/env python3
"""Walker corpus: the walker listing and diagnostics of every .c/.cpp under tests/ (from internal/pending/m4.5f3/s2/tools/fork/cmpfe3.py).

usage:  cmpwalk.py capture <bin-dir> <out-dir> [-j N]   run <bin-dir>/cerastes-fe.sh on every file, store results in <out-dir>/walk.json
        cmpwalk.py compare <bin-dir> <base-dir> <out-file> [-j N]   run it again and compare with <base-dir>/walk.json
Each file runs with the worktree root as cwd (relative names), --c23 (.c) or --c++20 (.cpp), --cerastes_walk, plus the vlibc include dir.
Files are the sorted tests/**/*.c and tests/**/*.cpp of the working tree when the tool runs; compare uses the base's file list and
reports files added or removed since.  No Silicon is started; -j defaults to 8.
"""
import subprocess, os, sys, glob, json
from concurrent.futures import ThreadPoolExecutor

ROOT = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3'
VLIBC = ROOT + '/third_party/vlibc/include'


def run(wrapper, f):
    mode = '--c23' if f.endswith('.c') else '--c++20'
    try:
        p = subprocess.run([wrapper, '--sys_include=' + VLIBC, mode, '--cerastes_walk', f],
                           capture_output=True, text=True, timeout=120, cwd=ROOT, errors='replace')
        return [p.returncode, p.stdout + p.stderr]
    except subprocess.TimeoutExpired:
        return [-9, 'TIMEOUT']


def files_now():
    os.chdir(ROOT)
    return sorted(glob.glob('tests/**/*.c', recursive=True) + glob.glob('tests/**/*.cpp', recursive=True))


def runall(wrapper, files, jobs):
    res = {}
    with ThreadPoolExecutor(max_workers=jobs) as ex:
        for f, r in zip(files, ex.map(lambda f: run(wrapper, f), files)):
            res[f] = r
    return res


def main():
    a = sys.argv[1:]
    jobs = 8
    if '-j' in a:
        i = a.index('-j')
        jobs = int(a[i + 1])
        del a[i:i + 2]
    mode = a[0]
    wrapper = os.path.join(a[1], 'cerastes-fe.sh')
    if mode == 'capture':
        out = a[2]
        os.makedirs(out, exist_ok=True)
        files = files_now()
        res = runall(wrapper, files, jobs)
        with open(os.path.join(out, 'walk.json'), 'w') as fh:
            json.dump(res, fh, sort_keys=True)
        rcs = {}
        for r in res.values():
            rcs[r[0]] = rcs.get(r[0], 0) + 1
        print('captured %d files; exit codes %s' % (len(res), sorted(rcs.items())))
    elif mode == 'compare':
        with open(os.path.join(a[2], 'walk.json')) as fh:
            base = json.load(fh)
        now = files_now()
        files = sorted(base)
        res = runall(wrapper, [f for f in files if os.path.exists(f)], jobs)
        nd = 0
        with open(a[3], 'w') as out:
            for f in files:
                if f not in res:
                    out.write('REMOVED %s\n' % f)
                    nd += 1
                elif res[f] != base[f]:
                    nd += 1
                    out.write('DIFF %s\n  base rc %s: %s\n  new  rc %s: %s\n' % (
                        f, base[f][0], base[f][1][:300].replace('\n', ' / '), res[f][0], res[f][1][:300].replace('\n', ' / ')))
            added = [f for f in now if f not in base]
            for f in added:
                out.write('ADDED (not compared) %s\n' % f)
            out.write('ran %d files, %d differ, %d added since the base\n' % (len(res), nd, len(added)))
        print('ran %d files, %d differ, %d added since the base' % (len(res), nd, len(added)))
        sys.exit(1 if nd else 0)


main()
