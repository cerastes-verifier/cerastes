import subprocess, pathlib, re, sys, os, concurrent.futures
W='/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10'
S = pathlib.Path(W+'/build/s10/eval/A6/mac')
mode = sys.argv[1] if len(sys.argv) > 1 else 'c23'
names = [n for n in (S/'names.txt').read_text().split('\n') if n]
hdr = (S/'hdrs.c').read_text()
env = dict(os.environ, S10_SHARE='A6', S10_RUNS='2')
(S/'chunks').mkdir(exist_ok=True)
def run(k):
    chunk = names[k:k+80]
    src = hdr + ''.join(f'#ifdef {n}\nstatic_assert(0, "D:{n}");\n#endif\n' for n in chunk)
    f = S/'chunks'/f'd{k}.c'
    f.write_text(src)
    r = subprocess.run([W+'/build/s10/s1/tools/memrun', W+'/build/s10/frozen/eval/cerastes','verify',str(f),'--std='+mode],capture_output=True,text=True,env=env)
    txt = r.stdout + r.stderr
    d = set(re.findall(r'static assertion failed with "D:(\w+)"', txt))
    other = [l for l in txt.split('\n') if ('error' in l and 'static assertion failed' not in l and 'errors detected' not in l and 'error detected' not in l)]
    return chunk, d, other, r.returncode
defined = set(); others = []
with concurrent.futures.ThreadPoolExecutor(2) as ex:
    for chunk, d, other, rc in ex.map(run, range(0, len(names), 80)):
        defined |= d; others += other
        if rc not in (2,): others.append(f'rc {rc} at chunk {chunk[0]}')
(S/f'tool-defined-{mode}.txt').write_text('\n'.join(sorted(defined))+'\n')
print(len(names), 'names;', len(defined), 'defined in the tool; other messages:', len(others))
for o in others[:15]: print('  ', o[-200:])
