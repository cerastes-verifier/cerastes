#!/usr/bin/env python3
import subprocess, pathlib, re, sys, os, json, time
W='/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10'
S = pathlib.Path(W+'/build/s10/eval/A6/int')
tag = sys.argv[1]; mode = sys.argv[2] if len(sys.argv) > 2 else 'c23'
meta = json.load(open(S/f'{tag}.json'))
lines = {int(k): v for k, v in meta['lines'].items()}
env = dict(os.environ, S10_SHARE='A6', S10_RUNS='2')
t0 = time.time()
r = subprocess.run([W+'/build/s10/s1/tools/memrun', '/usr/bin/timeout', '900', W+'/build/s10/frozen/eval/cerastes','verify',str(S/f'{tag}.c'),'--std='+mode, '--timeout=800'],capture_output=True,text=True,env=env)
txt = r.stdout + r.stderr
open(S/f'{tag}.{mode}.out','w').write(txt)
ref = {}; err = {}
for m in re.finditer(r'line (\d+): error #([\w-]+): ([^\n]*)', txt):
    ref.setdefault(int(m.group(1)), (m.group(2), m.group(3)[:150]))
for m in re.finditer(r'\.c:(\d+): error: ([\w-]+)', txt):
    err.setdefault(int(m.group(1)), set()).add(m.group(2))
print(f'{tag} [{mode}] status {r.returncode} in {time.time()-t0:.0f}s; functions {len(lines)}; refused lines {len(ref)}; lines with errors {len(err)}')
if ref:
    kinds = {}
    for ln, (num, msg) in ref.items(): kinds.setdefault(num + ' ' + msg[:110], []).append(lines.get(ln))
    for k, v in sorted(kinds.items(), key=lambda kv: -len(kv[1]))[:12]: print('  REFUSED', len(v), k, 'e.g. case', v[:3])
else:
    cats = {}
    for ln, s in err.items():
        for c in s: cats[c] = cats.get(c, 0) + 1
    print('  categories', cats)
    clean = [(ln, i) for ln, i in sorted(lines.items()) if ln not in err]
    print('  FUNCTIONS WITHOUT AN ERROR:', len(clean))
    src = (S/f'{tag}.c').read_text().split('\n')
    for ln, i in clean[:25]: print('   ', i, 'UB' if i in meta['ub'] else '', src[ln-1][:230])
    if r.returncode not in (0, 1): print('  tail:', txt[-400:])
