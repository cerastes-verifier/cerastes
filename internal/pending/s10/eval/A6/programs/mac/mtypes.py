import subprocess, pathlib, re, sys, os, json, concurrent.futures
W='/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10'
S = pathlib.Path(W+'/build/s10/eval/A6/mac')
GCC=['/opt/homebrew/bin/gcc-16']; CLANG=['/Library/Developer/CommandLineTools/usr/bin/clang','-isysroot','/Library/Developer/CommandLineTools/SDKs/MacOSX27.2.sdk']
hdr = (S/'hdrs.c').read_text()
v = json.load(open(S/'vals.json')); gv, cv = v['gcc'], v['clang']
t = set(open(S/'tool-defined-c23.txt').read().split())
names = sorted(n for n in (set(gv) & set(cv)) if n in t)
TY = ['bool', 'char', 'signed char', 'unsigned char', 'short', 'unsigned short', 'int', 'unsigned', 'long', 'unsigned long', 'long long', 'unsigned long long', '__int128', 'unsigned __int128']
gen = '_Generic((X), ' + ', '.join(f'{ty}: {i}' for i, ty in enumerate(TY)) + ', default: 99)'
def native(cc, tag):
    src = hdr + '#include <stdio.h>\n#define TC(X) ' + gen + '\nint main(void){\n' + ''.join(f'printf("{n} %d\\n", TC({n}));\n' for n in names) + 'return 0;}\n'
    f = S/f'ty-{tag}.c'; f.write_text(src)
    r = subprocess.run(cc+['-std=c23','-w','-o',str(S/f'ty-{tag}.exe'),str(f)],capture_output=True,text=True)
    if r.returncode: print(tag, 'build failed', r.stderr[:600]); return {}
    out = subprocess.run([str(S/f'ty-{tag}.exe')],capture_output=True,text=True).stdout
    return {l.split()[0]: int(l.split()[1]) for l in out.split('\n') if l}
g = native(GCC, 'gcc'); c = native(CLANG, 'clang')
d = [n for n in names if g.get(n) != c.get(n)]
print(len(names), 'names; type differs gcc/clang:', len(d), ' '.join(f'{n}:{TY[g[n]] if g[n] < 99 else "?"}/{TY[c[n]] if c[n] < 99 else "?"}' for n in d)[:1500])
json.dump({'gcc': g, 'clang': c, 'TY': TY}, open(S/'types.json','w'))
if len(sys.argv) > 1 and sys.argv[1] == 'tool':
    env = dict(os.environ, S10_SHARE='A6', S10_RUNS='2')
    def run(k):
        chunk = names[k:k+80]
        src = hdr
        for n in chunk:
            conds = ' || '.join(f'__builtin_types_compatible_p(__typeof__({n}), {TY[x]})' for x in dict.fromkeys([g[n], c[n]]) if x < 99) or '1'
            src += f'static_assert({conds}, "Y:{n}");\n'
        f = S/'chunks'/f'y{k}.c'; f.write_text(src)
        r = subprocess.run([W+'/build/s10/s1/tools/memrun', W+'/build/s10/frozen/eval/cerastes','verify',str(f),'--std=c23'],capture_output=True,text=True,env=env)
        return set(re.findall(r'static assertion failed with "Y:(\w+)"', r.stdout + r.stderr))
    bad = set()
    with concurrent.futures.ThreadPoolExecutor(2) as ex:
        for b in ex.map(run, range(0, len(names), 80)): bad |= b
    print('tool type differs from both gcc and clang:', len(bad), ' '.join(f'{n}:{TY[g[n]]}' for n in sorted(bad))[:2500])
