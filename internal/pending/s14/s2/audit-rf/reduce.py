#!/usr/bin/env python3
# reduce.py DIR LOG LIMIT: shrink each clause that ends in the backstop's internal error
import sys, re, json, pathlib, subprocess, os, concurrent.futures as cf
sys.argv, args = ['fuzz.py', '0', '0', '/tmp/claude-1000/s/679871887615/scratchpad/x'], sys.argv[1:]
sys.path.insert(0, str(pathlib.Path(__file__).parent))
from fuzz import *
A = pathlib.Path(__file__).parent; D = pathlib.Path(args[0]); T = A / 'red'; T.mkdir(exist_ok=True)
W = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14'
def fires(tag, w, t):
    f = T / f'{tag}.c'; f.write_text(head + FUN % (0, c(w), c(t)))
    r = subprocess.run(['bash', '-c', f'. {W}/build/env.sh; nice -n 10 {S}/tools/memrun timeout -k 5 120 {S}/frozen/f2/cerastes verify {f} --keep-vpr={T}/{tag}.vpr --cerastes_verify_selftest=silicon_timeout'], capture_output=True, text=True)
    return 'is not one ghost' in r.stdout + r.stderr
isb = lambda e: e[0] in ('<','<=','>','>=','==','!=','&&','||','!','t','f') or (e[0] == '?' and isb(e[2]))
def shrinks(e):
    subs = [x for x in e[1:] if isinstance(x, list)]
    for x in subs:
        if isb(x) == isb(e): yield x
    if size(e) > 1 and holds(e) and not isb(e): yield ['g']
    for i, x in enumerate(e):
        if isinstance(x, list):
            for y in shrinks(x): yield e[:i] + [y] + e[i+1:]
def red(tag, w, t):
    e, side = None, None
    if fires(tag, w, ['t']): e, mk = w, (lambda x: (x, ['t']))
    elif fires(tag, ['t'], t): e, mk = t, (lambda x: (['t'], x))
    else: return tag, 'neither side alone'
    go = True
    while go:
        go = False
        for x in sorted(shrinks(e), key=size):
            if holds(x) and size(x) < size(e) and fires(tag, *mk(x)): e, go = x, True; break
    return tag, ('when ' if mk(e)[0] is e else 'then ') + c(e)
jobs = []
for l in open(args[1]):
    m = re.match(r'(f\d+) rc=3', l)
    if not m: continue
    cl = json.loads((D / (m.group(1) + '.json')).read_text())
    for ln in set(int(x) for x in re.findall(r'line (\d+): error #cerastes-internal', l)):
        jobs.append((f'{m.group(1)}_{(ln - 25) // 16}', *cl[(ln - 25) // 16]))
with cf.ThreadPoolExecutor(4) as ex:
    for r in ex.map(lambda j: red(*j), jobs[:int(args[2])]): print(*r, flush=True)
