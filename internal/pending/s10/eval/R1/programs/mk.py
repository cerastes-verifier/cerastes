#!/usr/bin/env python3
"""mk.py <spec> : blocks '=== name' + C text -> p/<name>.c (with #include <cerastes.h> first), then probe each in both modes, one line each."""
import sys, subprocess, pathlib, re, os, concurrent.futures
W='/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10'
S = pathlib.Path(W+'/build/s10/eval/R1'); P = S/'p'
spec = pathlib.Path(sys.argv[1]).read_text()
modes = sys.argv[2].split(',') if len(sys.argv) > 2 else ['c23', 'c++20']
blocks = re.split(r'^=== *(\S+)[^\n]*\n', spec, flags=re.M)[1:]
env = dict(os.environ, S10_SHARE='R1', S10_RUNS='3')
jobs = []
for name, text in zip(blocks[0::2], blocks[1::2]):
    f = P/(name if '.' in name else name + '.c')
    f.write_text(('' if text.startswith('//noinc') else '#include <cerastes.h>\n') + text)
    for m in (['c++20'] if f.suffix == '.cpp' else modes): jobs.append((f, m))
def run(job):
    f, m = job
    r = subprocess.run([W+'/build/s10/s1/tools/memrun', '/usr/bin/timeout', '300', W+'/build/s10/frozen/eval/cerastes','verify',str(f),'--std='+m, f'--keep-vpr={S}/vpr/{f.name}-{m}.vpr'],capture_output=True,text=True,errors='replace',env=env)
    txt = r.stdout + r.stderr
    msgs = []
    for mm in re.finditer(r'line (\d+): (error|warning) #([\w-]+): ([^\n]*)', txt):
        if mm.group(2) == 'error' or os.environ.get('MKWARN'): msgs.append(f'L{mm.group(1)} {mm.group(2)[0]}#{mm.group(3)} {mm.group(4)[:int(os.environ.get("MKW", "90"))]}')
    for mm in re.finditer(r'\.c(?:pp)?:(\d+): error: ([\w-]+): ([^\n]*)', txt): msgs.append(f'L{mm.group(1)} {mm.group(2)}: {mm.group(3)[:50]}')
    v = 'VERIFIED' if (r.returncode == 0 and 'verified' in txt) else {1: 'error', 2: 'refused'}.get(r.returncode, f'STATUS {r.returncode}')
    if r.returncode not in (0, 1, 2): msgs.append(txt[-200:].replace('\n', ' '))
    return f'{f.name:28s} {m:6s} {v:9s} ' + ' | '.join(msgs[:4])
(S/'vpr').mkdir(exist_ok=True)
with concurrent.futures.ThreadPoolExecutor(3) as ex:
    for line in ex.map(run, jobs): print(line)
