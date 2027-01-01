#!/usr/bin/env python3
"""qq.py <files> : probe existing files (no rewrite), both modes, one line each (same line format as mk.py)."""
import sys, subprocess, pathlib, re, os, concurrent.futures
W='/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10'
S = pathlib.Path(W+'/build/s10/eval/R1')
env = dict(os.environ, S10_SHARE='R1', S10_RUNS='3')
modes = os.environ.get('QMODES', 'c23 c++20').split()
opts = os.environ.get('QOPTS', '').split()
jobs = [(pathlib.Path(f), m) for f in sys.argv[1:] for m in (['c++20'] if f.endswith('.cpp') else modes)]
def run(job):
    f, m = job
    r = subprocess.run([W+'/build/s10/s1/tools/memrun', '/usr/bin/timeout', '300', W+'/build/s10/frozen/eval/cerastes','verify',str(f),'--std='+m, f'--keep-vpr={S}/vpr/{f.name}-{m}.vpr'] + opts,capture_output=True,text=True,errors='replace',env=env)
    txt = r.stdout + r.stderr
    msgs = []
    for mm in re.finditer(r'line (\d+): (error|warning) #([\w-]+): ([^\n]*)', txt):
        if mm.group(2) == 'error' or os.environ.get('MKWARN'): msgs.append(f'L{mm.group(1)} {mm.group(2)[0]}#{mm.group(3)} {mm.group(4)[:int(os.environ.get("MKW", "90"))]}')
    for mm in re.finditer(r'\.c(?:pp)?:(\d+): error: ([\w-]+): ([^\n]*)', txt): msgs.append(f'L{mm.group(1)} {mm.group(2)}: {mm.group(3)[:50]}')
    v = 'VERIFIED' if (r.returncode == 0 and 'verified' in txt) else {1: 'error', 2: 'refused'}.get(r.returncode, f'STATUS {r.returncode}')
    if r.returncode not in (0, 1, 2) or (r.returncode == 2 and not msgs): msgs.append(txt[-220:].replace('\n', ' '))
    return f'{f.name:28s} {m:6s} {v:9s} ' + ' | '.join(msgs[:4])
with concurrent.futures.ThreadPoolExecutor(3) as ex:
    for line in ex.map(run, jobs): print(line)
