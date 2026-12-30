# classes: name, definition, want (refused by (f): R; accepted wanted: A)
C=[
('R','h1','struct I1{}; struct V1{ [[no_unique_address]] I1 i; virtual ~V1(); }; struct h1 : virtual V1 { long m; };'),
('R','h2','class E2{ public: E2(){} }; struct h2 { int a:27; [[no_unique_address]] E2 e; char b:4; };'),
('R','h3','template<class Z> struct T3 { int i; char c; ~T3() requires true = default; ~T3(){} }; struct h3 : T3<int> { char x; };'),
('R','a1','struct Ia{}; struct Va{ [[no_unique_address]] Ia i; virtual ~Va(); }; struct Wa : Va {}; struct a1 : virtual Wa { long m; };'),
('R','a2','struct Ib{}; struct Hb{ [[no_unique_address]] Ib i; }; struct Vb{ Hb h; virtual ~Vb(); }; struct a2 : virtual Vb { long m; };'),
('R','a3','struct Ic{}; struct Hc{ [[no_unique_address]] Ic i; }; struct Vc{ Hc h[2]; virtual ~Vc(); }; struct a3 : virtual Vc { long m; };'),
('R','a4','struct Id{}; struct Vd{ [[no_unique_address]] Id i; virtual ~Vd(); }; struct Nd : virtual Vd { long m; }; struct a4 { Nd n; char c; };'),
('R','a5','struct Ie{}; struct Ve{ [[no_unique_address]] Ie i; virtual ~Ve(); }; struct Ne : virtual Ve { long m; }; struct a5 : Ne { char c; };'),
('R','a6','struct If{}; struct Uf { union { struct { [[no_unique_address]] If i; int k; } s; long l; }; virtual ~Uf(); }; struct a6 : virtual Uf { long m; };'),
('R','a7','struct Ig{}; struct Vg{ [[no_unique_address]] Ig i[2]; virtual ~Vg(); }; struct a7 : virtual Vg { long m; };'),
('R','a8','struct Ih{}; struct V0h{ [[no_unique_address]] Ih i; virtual ~V0h(); }; struct V1h : virtual V0h {}; struct a8 : virtual V1h { long m; };'),
('R','a9','struct Ii{}; struct Vi{ [[no_unique_address]] Ii i; virtual ~Vi(); }; struct a9 : virtual Vi { long m; char q[3]; short s; };'),
('R','b1','class E3{ public: E3(){} }; struct b1 { int a:27; int:0; [[no_unique_address]] E3 e; char b:4; };'),
('R','b2','class E4{ public: E4(){} }; struct b2 { int a:3; long k; [[no_unique_address]] E4 e; char b:4; };'),
('R','b3','class E5{ public: E5(){} }; struct b3 { int a:3; [[no_unique_address]] E5 e[2]; char b:4; };'),
('R','b4','class E6{ public: E6(){} }; struct b4i { int a:27; [[no_unique_address]] E6 e; char b:4; }; struct b4 { char c; b4i i; };'),
('R','b5','class E7{ public: E7(){} }; struct b5i { int a:27; [[no_unique_address]] E7 e; char b:4; }; struct b5 : b5i { char c; };'),
('?','b6','class E8{ public: E8(){} }; struct b6 { union { int a:27; char q; }; [[no_unique_address]] E8 e; char b:4; };'),
('?','b7','class E9{ public: E9(){} }; struct b7 { struct { int a:27; }; [[no_unique_address]] E9 e; char b:4; };'),
('?','b8','class Ea{ public: Ea(){} }; struct b8p { int a:27; }; struct b8 : b8p { [[no_unique_address]] Ea e; char b:4; };'),
('?','b9','class Eb{ public: Eb(){} }; struct b9p { b9p(){} int a:27; }; struct b9 : b9p { [[no_unique_address]] Eb e; char b:4; };'),
('?','ba','class Ec{ public: Ec(){} }; class bap { public: bap(){} int a:27; }; struct ba { [[no_unique_address]] bap p; [[no_unique_address]] Ec e; char b:4; };'),
('?','bb','class Ed{ public: Ed(){} }; struct bb { [[no_unique_address]] Ed e; int a:27; char b:4; };'),
('?','bc','class Ee{ public: Ee(){} }; struct bc { int a:27; union { struct { [[no_unique_address]] Ee e; } s; char z; }; char b:4; };'),
('?','bd','struct bd { int a:27; [[no_unique_address]] char e; char b:4; };'),
('?','be','enum class Ef : char {}; struct be { int a:27; [[no_unique_address]] Ef e; char b:4; };'),
('R','c1','template<class Z> struct T4 { int i; char c; ~T4() requires (sizeof(Z)==4) = default; ~T4() requires (sizeof(Z)!=4) {} }; struct c1 : T4<int> { char x; };'),
('R','c2','template<class Z> struct T5 { int i; char c; ~T5(){} ~T5() requires true = default; }; struct c2 : T5<int> { char x; };'),
('R','c3','template<class Z> struct T6 { int i; char c; ~T6() requires true {} }; struct c3 : T6<int> { char x; };'),
('?','c4','struct T7 { int i; char c; ~T7(){} }; struct c4 : T7 { char x; };'),
('?','c5','struct T8 { int i; char c; T8(); }; struct c5 : T8 { char x; };'),
('?','c6','struct T9 { int i; char c; ~T9() = default; }; struct c6 : T9 { char x; };'),
('R','c7','template<class Z> struct Ta { int i; char c; ~Ta() requires true = default; ~Ta(){} }; struct c7i { Ta<int> t[2]; }; struct c7 : c7i { char x; };'),
('R','c8','template<class Z> struct Tb { int i; char c; ~Tb() requires true = default; ~Tb(){} }; struct c8 { [[no_unique_address]] Tb<int> t; char x; };'),
('?','c9','template<class Z> struct Tc { int i; char c; Tc() requires true = default; Tc(){} }; struct c9 : Tc<int> { char x; };'),
('?','ca','template<class Z> struct Td { int i; char c; Td() requires false; }; struct ca : Td<int> { char x; };'),
('?','cb','template<class Z> struct Te { int i; char c; Te(int) requires false; Te() = default; }; struct cb : Te<int> { char x; };'),
('?','d1','template<class Z> struct Ua { int i; char c; ~Ua() requires true = default; ~Ua(){} }; struct d1i { Ua<int> t; }; struct d1 : d1i { char x; };'),
('?','d2','template<class Z> struct Ub { int i; char c; ~Ub() requires true = default; ~Ub(){} }; struct d2 { [[no_unique_address]] struct { Ub<int> t; } q; char x; };'),
('?','d3','template<class Z> struct Uc { int i; char c; ~Uc() requires true = default; ~Uc(){} }; struct d3i { int z; Uc<int> t; }; struct d3 { [[no_unique_address]] d3i q; char x; };'),
('?','d4','template<class Z> struct Ud { int i; char c; ~Ud() requires true = default; ~Ud(){} }; struct d4i : Ud<int> { }; struct d4 : d4i { char x; };'),
('?','d5','struct Ue { int i; char c; Ue(const Ue&) = default; Ue() = default; Ue& operator=(const Ue&) = default; }; struct d5i { Ue t; }; struct d5 : d5i { char x; };'),
('?','d6','struct Ug { int i; char c; ~Ug() = default; }; struct d6i { Ug t; }; struct d6 : d6i { char x; };'),
('?','d7','struct Uh { int i; char c; ~Uh(){} }; struct d7i { Uh t; }; struct d7 : d7i { char x; };'),
('?','d8','struct Ui { int i; char c; private: int k; char z; }; struct d8i { Ui t; }; struct d8 : d8i { char x; };'),
]
import sys,re,subprocess,os
from concurrent.futures import ThreadPoolExecutor
S='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3'; A=S+'/audit-RX3/s'
defs='\n'.join(d for _,_,d in C)
def comp(c):
    f=f'{A}/all_{c.replace("+","x").split()[0].replace("-","")}{"_x" if "libc" in c else ""}.cpp'
    open(f,'w').write('#include <utility>\n#include <cstdio>\n#include <variant>\n'+defs+'\nint main(){\n'+''.join(f'std::printf("{n} %d %d\\n",(int)sizeof({n}),(int)sizeof(std::pair<{n},char>));\n' for _,n,_ in C)+'}\n')
    x=f[:-4]; r=subprocess.run(c.split()+['-std=c++20','-w',f,'-o',x],capture_output=True,text=True)
    if r.returncode: return {'ERR':r.stderr[:600]}
    return {l.split()[0]:l.split()[1:] for l in subprocess.run([x],capture_output=True,text=True).stdout.split('\n') if l}
src='#include <utility>\n#include <cerastes.h>\n'+defs+'\n'
lines={}
for _,n,_ in C:
    lines[src.count('\n')+1]=n; src+=f'int q_{n}() {{ return (int)sizeof(std::pair<{n}, char>); }}\n'
f=A+'/ask.cpp'; open(f,'w').write(src)
def ask(a):
    d,o=a; t=subprocess.run([f'{S}/frozen/{d}/cerastes','verify',*o,'--cerastes_verify_selftest=silicon_timeout',f],capture_output=True,text=True); t=t.stdout+t.stderr
    open(f'{A}/ask.{d}{"x" if o else ""}.out','w').write(t); g={}
    for m in re.finditer(r'"%s", line (\d+): (?:catastrophic )?error([^\n]*)'%re.escape(f),t):
        if int(m.group(1)) in lines: g.setdefault(lines[int(m.group(1))],m.group(2))
        elif re.match(r' #\d',m.group(2)): g['FE']=m.group(0)[-160:]
    return g
with ThreadPoolExecutor(8) as ex:
    cs=['g++-16','g++-15','clang++-21','clang++-21 -stdlib=libc++']; R=list(ex.map(comp,cs)); ks=[('j3',[]),('j4',[]),('j3',['--stdlib=libc++']),('j4',['--stdlib=libc++']),('base',[])]; Q=list(ex.map(ask,ks))
for c,r in zip(cs,R):
    if 'ERR' in r: print(c,r['ERR'])
for q,k in zip(Q,ks):
    if 'FE' in q: print(k,q['FE'])
def v(s): return 'acc' if s is None else ('(f)' if 'laid out' in s or '(f)' in s or 'place' in s else 'ref')
for w,n,_ in C:
    sz=[r.get(n,['?','?'])[1] for r in R]
    print(w,n.ljust(3),'sizes',' '.join(sz),'DIFF' if len(set(sz))>1 else '    ','j3',v(Q[0].get(n)),'j4',v(Q[1].get(n)),'| libc++ j3',v(Q[2].get(n)),'j4',v(Q[3].get(n)),'| base',v(Q[4].get(n)),'<<<' if w=='R' and (Q[1].get(n) is None or Q[3].get(n) is None) else '')

cl=R[2]
f2=A+'/fe.cpp'; open(f2,'w').write('#include <utility>\n#include <cerastes.h>\n'+defs+'\n'+''.join(f'static_assert(sizeof({n}) == {cl[n][0]} && sizeof(std::pair<{n}, char>) == {cl[n][1]}, "FE_{n}");\n' for _,n,_ in C)+'int f(int n) { return n; }\n')
for o in ([],['--stdlib=libc++']):
    t=subprocess.run([f'{S}/frozen/j4/cerastes','verify',*o,'--cerastes_verify_selftest=silicon_timeout',f2],capture_output=True,text=True); t=t.stdout+t.stderr
    open(A+'/fe.out','w').write(t)
    print('front end differs from clang on:',sorted(set(re.findall(r'FE_(\w+)',t))), [l for l in t.split('\n') if 'error #' in l and 'cerastes-' not in l and 'FE_' not in l][:3])
