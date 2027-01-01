import subprocess, pathlib, re, sys, os, json, concurrent.futures
W='/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10'
S = pathlib.Path(W+'/build/s10/eval/A6/mac')
ung = json.load(open(S/'ungated-c23.json'))
names = ung.get('(False, True, True)', []) + ung.get('(True, False, False)', [])
hdr = (S/'hdrs.c').read_text()
env = dict(os.environ, S10_SHARE='A6', S10_RUNS='2')
(S/'single').mkdir(exist_ok=True)
def run(n):
    f = S/'single'/f's_{n}.c'
    f.write_text(hdr + f'int main(void)\n{{\n    int r = 0;\n#ifdef {n}\n    r = 1;\n#endif\n    return r;\n}}\n')
    r = subprocess.run([W+'/build/s10/s1/tools/memrun', '/usr/bin/timeout', '300', W+'/build/s10/frozen/eval/cerastes','verify',str(f),'--std=c23'],capture_output=True,text=True,errors='replace',env=env)
    txt = r.stdout + r.stderr
    m = re.search(r'error #([\w-]+)', txt)
    return n, r.returncode, (m.group(1) if m else '')
res = []
with concurrent.futures.ThreadPoolExecutor(2) as ex:
    for n, rc, why in ex.map(run, names):
        res.append((n, rc, why))
        print(n, rc, why, flush=True)
json.dump(res, open(S/'single.json', 'w'))
v = [n for n, rc, why in res if rc == 0]
print('VERIFIED (not refused alone):', len(v), 'of', len(res))
