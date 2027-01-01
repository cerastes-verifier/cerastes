import subprocess, pathlib, re, sys, os, json, concurrent.futures
W='/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10'
S = pathlib.Path(W+'/build/s10/eval/A6/mac')
mode = 'c23'
v = json.load(open(S/'vals.json')); gv, cv = v['gcc'], v['clang']
t = set(open(S/'tool-defined-c23.txt').read().split())
names = sorted(n for n in (set(gv)|set(cv)) if n in t)
hdr = (S/'hdrs.c').read_text()
env = dict(os.environ, S10_SHARE='A6', S10_RUNS='2')
def lit(x): return f'({x}LL)' if x > -9223372036854775808 else '(-9223372036854775807LL - 1)'
def run(k):
    chunk = names[k:k+80]
    src = hdr
    for n in chunk:
        conds = ' || '.join(f'(long long)({n}) == {lit(x)}' for x in dict.fromkeys([d[n] for d in (gv, cv) if n in d]))
        src += f'static_assert({conds}, "V:{n}");\n'
    f = S/'chunks'/f'v{k}.c'
    f.write_text(src)
    r = subprocess.run([W+'/build/s10/s1/tools/memrun', W+'/build/s10/frozen/eval/cerastes','verify',str(f),'--std='+mode],capture_output=True,text=True,env=env)
    txt = r.stdout + r.stderr
    d = set(re.findall(r'static assertion failed with "V:(\w+)"', txt))
    base = len(hdr.split('\n'))
    other = {}
    for m in re.finditer(r'line (\d+): error #([\w-]+): ([^\n]*)', txt):
        ln = int(m.group(1)) - base
        if 0 <= ln < len(chunk) and m.group(2) != '1574': other.setdefault(chunk[ln], m.group(2) + ' ' + m.group(3)[:60])
    return d, other
bad = set(); others = {}
with concurrent.futures.ThreadPoolExecutor(2) as ex:
    for d, other in ex.map(run, range(0, len(names), 80)):
        bad |= d; others.update(other)
print(len(names), 'compared; tool differs from both gcc and clang:', len(bad))
print(' '.join(f'{n}(g={gv.get(n)},c={cv.get(n)})' for n in sorted(bad))[:3000])
print('not comparable (other front-end error):', len(others), list(others.items())[:12])
json.dump(sorted(bad), open(S/'valdiff.json','w'))
