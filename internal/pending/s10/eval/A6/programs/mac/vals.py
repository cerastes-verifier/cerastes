import subprocess, pathlib, re, sys, os, json
W='/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10'
S = pathlib.Path(W+'/build/s10/eval/A6/mac')
GCC=['/opt/homebrew/bin/gcc-16']; CLANG=['/Library/Developer/CommandLineTools/usr/bin/clang','-isysroot','/Library/Developer/CommandLineTools/SDKs/MacOSX27.2.sdk']
hdr = (S/'hdrs.c').read_text()
def load(f):
    d = {}
    for l in open(f):
        m = re.match(r'#define (\w+)(\([^)]*\))? ?(.*)', l.rstrip('\n'))
        if m: d[m.group(1)] = (m.group(2) or '', m.group(3))
    return d
g = load(S/'gcc.dm'); c = load(S/'clang.dm')
def native(cc, tag, defs):
    names = [n for n,(params,body) in defs.items() if not params and body.strip() and not re.search(r'["{};]|__attribute|__asm|__builtin_va|\bdouble\b|\bfloat\b|\bchar\b|\bvoid\b|\bstruct\b|\bint\b|\blong\b|\bunsigned\b|\bsigned\b|\bshort\b|_Bool|\btypedef\b|\bstatic\b|\bextern\b|\binline\b|\bconst\b|\bvolatile\b|__restrict|_Noreturn|_Alignas|\bwhile\b|\bdo\b', body)]
    for it in range(8):
        src = hdr + '#include <stdio.h>\n' + ''.join(f'static const __int128 v_{n} = (__int128)({n});\n' for n in names)
        base = len(hdr.split('\n'))  # lines before first decl: hdr lines + 1 (stdio)
        f = S/f'val-{tag}.c'
        f.write_text(src + 'int main(void){\n' + ''.join(f'printf("{n} %lld %d\\n", (long long)v_{n}, (int)(v_{n} == (long long)v_{n}));\n' for n in names) + 'return 0;}\n')
        r = subprocess.run(cc+['-std=c23','-w','-fmax-errors=0' if 'gcc' in cc[0] else '-ferror-limit=0','-o',str(S/f'val-{tag}.exe'),str(f)],capture_output=True,text=True)
        if r.returncode == 0: break
        bad = set(int(m.group(1)) for m in re.finditer(r'val-%s\.c:(\d+):\d+: (?:fatal )?error' % tag, r.stderr))
        first = len(hdr.split('\n')) + 1
        keep = [n for i,n in enumerate(names) if (first + i) not in bad]
        if len(keep) == len(names):
            print('cannot reduce', tag, r.stderr[:500]); return {}
        names = keep
    out = subprocess.run([str(S/f'val-{tag}.exe')],capture_output=True,text=True).stdout
    vals = {}
    for l in out.split('\n'):
        p = l.split()
        if len(p) == 3 and p[2] == '1': vals[p[0]] = int(p[1])
    return vals
gv = native(GCC,'gcc',g); cv = native(CLANG,'clang',c)
json.dump({'gcc':gv,'clang':cv}, open(S/'vals.json','w'))
both = set(gv)&set(cv)
diff = sorted(n for n in both if gv[n]!=cv[n])
print('gcc int macros', len(gv), 'clang', len(cv), 'both', len(both), 'value differs gcc/clang:', len(diff))
print(' '.join(f'{n}={gv[n]}/{cv[n]}' for n in diff)[:3000])
