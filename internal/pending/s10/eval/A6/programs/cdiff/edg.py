import subprocess, pathlib, re, sys
W='/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10'
S = pathlib.Path(W+'/build/s10/eval/A6/cdiff')
tag0 = sys.argv[1] if len(sys.argv) > 1 else 'exprs'
which = sys.argv[2] if len(sys.argv) > 2 else 'both'   # both | gcc | clang
mode = sys.argv[3] if len(sys.argv) > 3 else 'c23'
rows = [l.split('\t',3) for l in (S/f'{tag0}.native.tsv').read_text().split('\n') if l]
src = ['#include "prelude.h"']
linemap = {}
for i,g,c,e in rows:
    vals = []
    if which in ('both','gcc') and g != 'BUILD': vals.append(g)
    if which in ('both','clang') and c != 'BUILD': vals.append(c)
    if not vals: continue
    cond = ' || '.join(f'({e}) == {v}' + ('LL' if abs(int(v)) > 2147483647 else '') for v in dict.fromkeys(vals))
    src.append(f'void f{i}(void) {{ static_assert({cond}, "x"); }}')
    linemap[len(src)] = (i,g,c,e)
f = S/f'{tag0}.edg.{which}.c'
f.write_text('\n'.join(src)+'\n')
r = subprocess.run([W+'/build/s10/s1/tools/memrun', W+'/build/s10/frozen/eval/cerastes','verify',str(f),'--std='+mode],capture_output=True,text=True,env=dict(__import__('os').environ, S10_SHARE='A6', S10_RUNS='2'))
txt = r.stdout + r.stderr
print('status', r.returncode)
seen = {}
for m in re.finditer(r'line (\d+): (error|warning|remark) #?([\w-]+):? ([^\n]*)', txt):
    ln = int(m.group(1)); 
    if ln in linemap:
        seen.setdefault(ln, []).append((m.group(2), m.group(3), m.group(4)[:110]))
for ln in sorted(seen):
    i,g,c,e = linemap[ln]
    for kind,num,msg in seen[ln]:
        print(f'{i}\t{kind} {num}\tgcc={g} clang={c}\t{e[:70]}\t| {msg}')
print('lines without any message:', len(linemap)-len(seen), 'of', len(linemap))
