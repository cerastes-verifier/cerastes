import subprocess, pathlib, re, sys, os, json
W='/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10'
S = pathlib.Path(W+'/build/s10/eval/A6/mac')
mode = sys.argv[1] if len(sys.argv) > 1 else 'c23'
cat = json.load(open(S/'cat.json'))
env = dict(os.environ, S10_SHARE='A6', S10_RUNS='2')
hdr = (S/'hdrs.c').read_text()
todo = []
for k, v in cat.items():
    if k != '(True, True, True)':
        todo += [(n, k) for n in v]
src = hdr.split('\n')
linemap = {}
for n, k in todo:
    src.append(f'#ifdef {n}')
    linemap[len(src)] = (n, k)
    src.append('#endif')
src.append('int main(void)\n{\n    return 0;\n}')
f = S/f'gate-{mode}.c'
f.write_text('\n'.join(src)+'\n')
r = subprocess.run([W+'/build/s10/s1/tools/memrun', W+'/build/s10/frozen/eval/cerastes','verify',str(f),'--std='+mode],capture_output=True,text=True,env=env)
txt = r.stdout + r.stderr
open(S/f'gate-{mode}.out','w').write(txt)
gated = {}
for m in re.finditer(r'line (\d+): (error|warning) #([\w-]+)', txt):
    ln = int(m.group(1))
    if ln in linemap: gated.setdefault(linemap[ln][0], set()).add(m.group(3))
print('status', r.returncode, 'tested', len(todo), 'with a message', len(gated))
kinds = {}
for n, s in gated.items():
    for x in s: kinds[x] = kinds.get(x, 0) + 1
print(kinds)
ung = {}
for n, k in todo:
    if n not in gated: ung.setdefault(k, []).append(n)
json.dump(ung, open(S/f'ungated-{mode}.json','w'))
for k in sorted(ung): print('UNGATED tool,gcc,clang =', k, len(ung[k]), ' '.join(ung[k])[:2500])
