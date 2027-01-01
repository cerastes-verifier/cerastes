# compares sizes, alignments, signs and offsets of types between the frozen front end (static_assert) and gcc-16 and Apple clang
import subprocess,re,os,sys
W='/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10'; D=W+'/build/s10/confirm/A6/ty'
SDK='/Library/Developer/CommandLineTools/SDKs/MacOSX27.2.sdk'
mode=sys.argv[1]
H='''#include <assert.h>
#include <complex.h>
#include <fenv.h>
#include <float.h>
#include <inttypes.h>
#include <limits.h>
#include <locale.h>
#include <math.h>
#include <setjmp.h>
#include <signal.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <wchar.h>
#include <wctype.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <termios.h>
#include <unistd.h>
'''
if mode=='c++20': H=H.replace('#include <complex.h>\n','')
T='''FILE|fpos_t|div_t|ldiv_t|lldiv_t|imaxdiv_t|mbstate_t|time_t|clock_t|struct tm|struct lconv|jmp_buf|sigjmp_buf|sig_atomic_t|wctype_t|wctrans_t|struct timespec|struct timeval|size_t|ptrdiff_t|wchar_t|wint_t|char8_t|char16_t|char32_t|max_align_t|va_list|__builtin_va_list|nullptr_t|intmax_t|uintmax_t|intptr_t|fenv_t|fexcept_t|sigset_t|struct sigaction|siginfo_t|stack_t|pthread_t|pthread_mutex_t|pthread_cond_t|pthread_once_t|struct stat|off_t|mode_t|dev_t|ino_t|struct sockaddr_in|struct sockaddr_storage|struct termios|float_t|double_t|_Float16|__fp16|__float128|_Float32|_Float64|_Float128|_Float32x|_Float64x|long double|double|float|__int128|unsigned __int128|long long|long|char|bool|int_fast8_t|int_fast16_t|int_fast32_t|int_fast64_t|uint_fast16_t|uint_fast32_t'''.split('|')
# structures: name -> definition
S={'s_va':'struct s_va { char c; va_list v; };','s_max':'struct s_max { char c; max_align_t m; };','s_ld':'struct s_ld { char c; long double d; };','s_i128':'struct s_i128 { char c; __int128 d; };',
's_bf1':'struct s_bf1 { int a : 3; char b; int c : 7; };','s_bf2':'struct s_bf2 { char a; int b : 30; int c : 3; };','s_bf3':'struct s_bf3 { char a : 4; int b : 12; short c : 9; };','s_bf4':'struct s_bf4 { int a : 1; int : 0; char b; };','s_bf5':'struct s_bf5 { char a; int : 0; char b; };','s_bf6':'struct s_bf6 { char a; long long b : 40; char c; };','s_bf7':'struct s_bf7 { bool a : 1; unsigned char b : 7; unsigned short c : 9; };','s_bf8':'struct s_bf8 { char a; int : 5; char b; };','s_bf9':'struct s_bf9 { char a; long long : 0; char b; };',
'u_bf':'union u_bf { char a; int b : 3; };','s_empty_arr':'struct s_empty_arr { int n; char t[]; };','e_small':'enum e_small { E1, E2 };','e_neg':'enum e_neg { N1 = -1, N2 };','e_u':'enum e_u { U1 = 0xffffffffu };','e_ll':'enum e_ll { L1 = 0x1ffffffffLL };','e_fix':'enum e_fix : short { F1 };','e_fixb':'enum e_fixb : bool { B1 };'}
BI=[1,7,8,9,16,17,32,33,64,65,128]
V=[]
def sz(t): V.append(f'sizeof({t})'); V.append(f'alignof({t})')
for t in T: sz(t)
for n,d in S.items(): sz(' '.join(d.split()[:2]))
for n in ('s_va','s_max','s_ld','s_i128'): V.append(f'offsetof(struct {n}, {"vmdd"[("s_va","s_max","s_ld","s_i128").index(n)]})')
for n in ('s_bf1',): V.append(f'offsetof(struct {n}, b)')
for n in ('s_bf5','s_bf4','s_bf8','s_bf9'): V.append(f'offsetof(struct {n}, b)')
V.append('offsetof(struct s_bf6, c)')
for t in ('char','wchar_t','wint_t','time_t','clock_t','sig_atomic_t','wctype_t','off_t','mode_t','dev_t','ino_t','int_fast16_t','char8_t','char16_t'): V.append(f'(({t})-1 < 0)')
if mode=='c23':
    for n in BI: sz(f'_BitInt({n})' if n>1 else 'unsigned _BitInt(1)')
    for t in ('_Atomic char','_Atomic int','_Atomic long long','_Atomic __int128','_Atomic(struct timespec)','_Atomic(struct at3)','float _Complex','double _Complex','long double _Complex'): sz(t)
    for e in ("'a'",'true','nullptr','U1','L1','E1',"u8'a'","L'a'"): V.append(f'sizeof({e})')
    S['at3']='struct at3 { char a[3]; };'
V+=['sizeof(struct tm*)','offsetof(struct tm, tm_zone)','offsetof(struct stat, st_size)','offsetof(struct sockaddr_in, sin_addr)','offsetof(struct lconv, int_frac_digits)']
defs='\n'.join(S.values())+'\n'
def nat(cc):
    vals=dict()
    ask=list(V)
    for it in range(12):
        src=H+defs+''.join(f'static const long long v{i} = (long long)({e});\n' for i,e in enumerate(ask))+'int main(void){\n'+''.join(f'printf("%d %lld\\n", {i}, v{i});\n' for i in range(len(ask)))+'}\n'
        ext='c' if mode=='c23' else 'cpp'
        f=f'{D}/n-{os.path.basename(cc[0])}.{ext}'; open(f,'w').write(src)
        r=subprocess.run(cc+['-std='+mode,'-w',*(['-fmax-errors=0'] if 'gcc' in cc[0] or 'g++' in cc[0] else ['-ferror-limit=0']),f,'-o',f+'.exe'],capture_output=True,text=True)
        if r.returncode==0: break
        base=(H+defs).count('\n')
        bad={int(m[1])-base-1 for m in re.finditer(r'\.(?:c|cpp):(\d+):\d+: (?:fatal )?error',r.stderr)}
        if not any(0<=b<len(ask) for b in bad): print(cc[0],r.stderr[:1500]); sys.exit(1)
        ask=[e for i,e in enumerate(ask) if i not in bad]
    o=subprocess.run([f+'.exe'],capture_output=True,text=True).stdout
    return {ask[int(a)]:int(b) for a,b in (l.split() for l in o.splitlines())}
g=nat(['/opt/homebrew/bin/gcc-16' if mode=='c23' else '/opt/homebrew/bin/g++-16'])
c=nat(['/Library/Developer/CommandLineTools/usr/bin/clang' if mode=='c23' else '/Library/Developer/CommandLineTools/usr/bin/clang++','-isysroot',SDK])
ext='c' if mode=='c23' else 'cpp'
def fe(vals,tag):
    ks=list(vals); f=f'{D}/fe-{tag}.{ext}'
    src=H+defs+''.join(f'static_assert(({k}) == {vals[k]}, "x");\n' for k in ks)
    open(f,'w').write(src); base=(H+defs).count('\n')
    r=subprocess.run([W+'/build/s10/s1/tools/memrun',W+'/build/s10/frozen/eval/cerastes','verify',f,'--std='+mode],capture_output=True,text=True,env=dict(os.environ,S10_SHARE='confirm6',S10_RUNS='2'))
    out=r.stdout+r.stderr; open(f+'.out','w').write(out)
    res={}
    for m in re.finditer(r'line (\d+): error #([\w-]+): ([^\n]*)',out):
        i=int(m[1])-base-1
        res.setdefault(ks[i] if 0<=i<len(ks) else f'line {m[1]}',(m[2],m[3][:90]))
    print(tag,'asked',len(ks),'status',r.returncode,'errors',len(res)); return res
rg=fe(g,'gcc'); rc=fe(c,'clang')
print('unknown to gcc:',[v for v in V if v not in g]); print('unknown to clang:',[v for v in V if v not in c])
for k in V:
    a=rg.get(k); b=rc.get(k); dg=k in g and k in c and g[k]!=c[k]
    if a or b or dg: print(f'{k:38} gcc={g.get(k)} clang={c.get(k)}  fe-vs-gcc={a}  fe-vs-clang={b}')
for r in (rg,rc):
    for k,v in r.items():
        if k.startswith('line'): print(k,v)
