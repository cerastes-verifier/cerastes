#!/usr/bin/env python3
# wild.py <out> <seed0> <n> [lib]: n header files (system headers, so not "verified"), each of 24 namespaces of 9 random classes with the shapes that the
# builder's fuzz2.py does not make; sizeof/alignof by g++-16, g++-15, clang++-21; the front end's by static_assert; j3's verdict on each sizeof.
import os, random, re, subprocess, sys, pathlib, collections, concurrent.futures as cf
S='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3'
out=pathlib.Path(sys.argv[1]).resolve(); out.mkdir(exist_ok=True); s0=int(sys.argv[2]); n=int(sys.argv[3]); LIB=sys.argv[4] if len(sys.argv)>4 else 'libstdc++'
VB=float(os.environ.get('VB','0')); JOBS=int(os.environ.get('JOBS','4')); WEIRD=float(os.environ.get('WEIRD','1'))
DRV=os.environ.get('DRV',S+'/frozen/j3/cerastes'); G=24; K=9
LEAF=['char','short','int','long','int*','double','long double','__int128','bool','decltype(nullptr)','int (*%s)()','float','char16_t','long long','unsigned','int %s[3]','char %s[3]','short %s[2][2]','char %s[1]','char %s[5]']
WLEAF=['int D::*%s','int (D::*%s)()','_Complex float','_Complex long double','V16','V8','LI','LL2','EN','EC','int& %s','char %s[0]','HI']
PRE='''typedef int LI __attribute__((aligned(2))); typedef long LL2 __attribute__((aligned(1))); typedef int HI __attribute__((aligned(16)));
typedef float V16 __attribute__((vector_size(16))); typedef short V8 __attribute__((vector_size(8)));
enum EN { en0, en1 }; enum class EC : unsigned char { a, b };'''
SPEC=['D() = default;','D(const D&) = default;','D(const D&) = delete; D() = default;','D& operator=(const D&) = delete;','~D() = default;','D() {}','D(int);','template<class T> D(T) {}','D& operator=(D&&) = default;','~D() {}','void f() {}','explicit D(int, int) {}','constexpr D() noexcept = default;',
 'D(D&&) = default; D& operator=(D&&) = default;','virtual void vf() {}','static int sm;','D() noexcept; ~D();','virtual ~D() = default;','~D() = delete;','D(D&) = default;','template<class T> D& operator=(T) { return *this; }','D& operator=(int) { return *this; }','D(const D&); D& operator=(const D&);','friend struct Q;','using value_type = int; typedef int t;']
def decl(t,x): return (t%x) if '%s' in t else t+' '+x
def gen(rnd):
    cls=[]; txt=[]; w=WEIRD
    ne=rnd.choice([1,2,2,3])
    for k in range(K):
        nm='D%d'%k; prev=cls; E=[c for c in cls if c['e']]
        if k<ne:
            t=rnd.choices(['struct D {};','struct alignas(%d) D {};'%rnd.choice([2,4,8,16]),'union D {};','struct D { int : 0; };','struct D { int : %d; };'%rnd.choice([3,8,20]),'struct D final {};','class D { public: D() {} };','struct D { ~D() {} };','struct D { D() = default; D(const D&) = delete; };','struct D { using X = int; static int s; void f(); };','template<class T> struct TD {}; struct D : TD<int> {};','struct D { char z[0]; };','struct D { struct I {}; [[no_unique_address]] I i; };','struct D { struct I {}; };'],[8,2*w,1,1*w,1*w,.6,1,1,.7,1,1,.5*w,1,1])[0]
            txt.append(re.sub(r'\bD\b',nm,t).replace('TD','T%d'%k)); cls.append({'n':nm,'fin':'final' in t,'u':t.startswith('union'),'e':True}); continue
        isu=rnd.random()<.09
        bases=[]; seen=set()
        if not isu and rnd.random()<.62:
            for j in range(rnd.choice([1,1,1,2,2,3])):
                c=rnd.choice(E) if E and rnd.random()<.4 else rnd.choice(prev[-4:])
                if c['fin'] or c['u'] or c['n'] in seen: continue
                seen.add(c['n']); bases.append(('virtual ' if rnd.random()<VB else '')+rnd.choice(['','','','private ','protected '])+c['n'])
        mem=[]
        def cl(): return (rnd.choice(E) if rnd.random()<.72 else rnd.choice(prev))['n']
        def un(d,x):
            b=[]
            for q in range(rnd.choice([1,2,2,3])):
                y='%s%s'%(x,'abc'[q]); r=rnd.random()
                if r<.5: b.append('%s %s%s;'%(cl(),y,rnd.choice(['','','','[2]'])))
                elif r<.68 and d<2: b.append(un(d+1,y)[:-1]+(rnd.choice([' ',' ',' '+y])) +';')
                elif r<.78 and d<2: b.append('struct { %s %s1; %s; } %s;'%(cl(),y,decl(rnd.choice(LEAF),y+'2'),rnd.choice(['',y])))
                elif r<.83: b.append('[[no_unique_address]] %s %s;'%(cl(),y))
                elif r<.88: b.append('int %s : %d;'%(y,rnd.randint(1,20)))
                else: b.append(decl(rnd.choice(LEAF),y)+';')
            return 'union { %s };'%' '.join(b)
        for j in range(0 if rnd.random()<.1 else rnd.choice([1,1,2,2,3,4])):
            r=rnd.random(); x='m%d'%j
            nua='[[no_unique_address]] ' if rnd.random()<.65 else ''
            al='alignas(%d) '%rnd.choice([1,2,4,8,16,32]) if rnd.random()<.05*w else ''
            pk=' __attribute__((packed))' if rnd.random()<.02*w else ''
            if r<.55: m=nua+al+cl()+' '+x+rnd.choice(['','','','','[2]','[1]','[2][2]' if rnd.random()<.4 else ''])+pk+';'
            elif r<.72: m=un(0,x) if rnd.random()<.6 else nua+un(0,x)[:-1]+' '+x+';'
            elif r<.80:
                t=rnd.choice(['int','char','long','bool','unsigned','short','EN','EC','__int128' if rnd.random()<.5 else 'int']); mx={'int':32,'char':8,'long':64,'bool':1,'unsigned':32,'short':16,'EN':32,'EC':8,'__int128':128}[t]
                b=rnd.randint(1,mx) if rnd.random()<.8 or w<1 else mx+rnd.choice([1,4,30])
                m='%s%s : %d;'%(t,' '+x,b)
                if rnd.random()<.12: m+=' %s : 0;'%rnd.choice(['int','char','long'])
                if rnd.random()<.1: m+=' int : %d;'%rnd.choice([1,3,9,20])
            elif r<.84: m='struct { %s %sb; %s } %s;'%(cl(),x,decl(rnd.choice(LEAF),x+'c')+';',x)
            else: m=nua+al+decl(rnd.choice(WLEAF if rnd.random()<.18*w else LEAF),x)+pk+';'
            if rnd.random()<.04 and '(' not in m and '&' not in m and 'union' not in m and ':' not in m: m=m[:-1]+' {};'
            if rnd.random()<.09: m=rnd.choice(['private: ','protected: ','public: '])+m+rnd.choice([' public:',''])
            mem.append(m)
        sp=rnd.choice(SPEC) if rnd.random()<.42 and not isu else ('D() {} ~D() {}' if isu and rnd.random()<.75 else '')
        at=''
        if rnd.random()<.05*w: at=rnd.choice(['__attribute__((packed)) ','__attribute__((aligned(8))) ','alignas(16) ','__attribute__((packed, aligned(2))) ','alignas(1) ','alignas(4) '])
        fin=rnd.random()<.03
        parts=mem[:]; parts.insert(rnd.randint(0,len(parts)),'public: '+sp if any('private: ' in p or 'protected: ' in p for p in mem) else sp)
        t='%s %sD%s%s { %s };'%('union' if isu else 'struct',at,' final' if fin else '',(' : '+', '.join(bases)) if bases else '',' '.join(p for p in parts if p))
        if rnd.random()<.03*w: t='#pragma pack(push, %d)\n'%rnd.choice([1,2,4])+t+'\n#pragma pack(pop)'
        t=re.sub(r'\bD\b',nm,t)
        if rnd.random()<.12 and '#pragma' not in t: t='template<class T> '+t.replace(nm,'T'+nm)+' using %s = T%s<int>;'%(nm,nm)
        txt.append(t); cls.append({'n':nm,'fin':fin,'u':isu,'e':not mem and not bases and 'virtual' not in sp})
    return txt
CC={'g16':['g++-16'],'g15':['g++-15'],'cl':['clang++-21']} if LIB=='libstdc++' else {'cl':['clang++-21','-stdlib=libc++']}
def body(gs): return PRE+'\n'+'\n'.join('namespace g%d {\n%s\n}'%(g,'\n'.join(t)) for g,t in gs.items())+'\n'
def one(seed):
    rnd=random.Random(seed); gs={}
    for g in range(G):
        for t in range(60):
            txt=gen(rnd); src='#include <utility>\n'+PRE+'\nnamespace g0 {\n'+'\n'.join(txt)+'\n}\n'+'\n'.join('int a%d[sizeof(std::pair<g0::D%d, char>)];'%(k,k) for k in range(K))
            if all(subprocess.run(cc+['-std=c++20','-w','-fsyntax-only','-x','c++','-'],input=src,capture_output=True,text=True).returncode==0 for cc in ([['clang++-21'],['g++-16']] if LIB=='libstdc++' else [['clang++-21']])): gs[g]=txt; break
    hd=out/('h%d.h'%seed); keys=[(g,k) for g in gs for k in range(K)]
    def write(gs): hd.write_text('#pragma once\n#include <utility>\n'+body(gs))
    write(gs); v={}
    for c,cc in CC.items():
        m=out/('m%d_%s.cpp'%(seed,c)); e=out/('m%d_%s'%(seed,c))
        m.write_text('#include "h%d.h"\nextern "C" int printf(const char*, ...);\nint main() {\n'%seed+'\n'.join('printf("%d %d %%zu %%zu %%zu\\n", sizeof(g%d::D%d), alignof(g%d::D%d), sizeof(std::pair<g%d::D%d, char>));'%(g,k,g,k,g,k,g,k) for g,k in keys)+'\n}\n')
        p=subprocess.run(cc+['-std=c++20','-w',str(m),'-o',str(e)],capture_output=True,text=True)
        if p.returncode: return seed,'compile %s %s'%(c,p.stderr[:300])
        q=subprocess.run([str(e)],capture_output=True,text=True); e.unlink(); m.unlink()
        v[c]={(int(a),int(b)):(int(x),int(y),int(z)) for a,b,x,y,z in (l.split() for l in q.stdout.split('\n') if l)}
    opt=['--stdlib=libc++'] if LIB!='libstdc++' else []
    r={}; fe=set(); inv=set()
    for attempt in range(12): # drop the groups that the front end itself rejects
        (out/('c%d.cpp'%seed)).write_text('#include <cerastes.h>\n#include "h%d.h"\n'%seed)
        p=subprocess.run([DRV,'verify',*opt,'--cerastes_verify_selftest=silicon_timeout',str(out/('c%d.cpp'%seed))],capture_output=True,text=True); T=p.stdout+p.stderr
        ln=hd.read_text().split('\n'); own={}; cur=None
        for i,l in enumerate(ln,1):
            m=re.match(r'namespace g(\d+) \{',l)
            if m: cur=int(m.group(1))
            own[i]=cur
        bad={own.get(int(m.group(2))) for m in re.finditer(r'"([^"]*)", line (\d+): (?:catastrophic )?error #\d',T) if m.group(1).endswith(hd.name)}
        if not bad:
            if re.search(r'line \d+: (?:catastrophic )?error #\d',T): inv.add('HEADER '+T[-300:])
            break
        for b in bad: gs.pop(b,None)
        write(gs)
    (out/('c%d.cpp'%seed)).unlink(); keys=[x for x in keys if x[0] in gs]
    for kind in ('q','s'):
        for ch in range(0,len(keys),80):
            L=['#include <cerastes.h>'] if kind=='q' else []
            L+=['#include "h%d.h"'%seed]; wh={}
            for g,k in keys[ch:ch+80]:
                L.append('unsigned long f%d_%d() { return sizeof(std::pair<g%d::D%d, char>); }'%(g,k,g,k) if kind=='q' else 'static_assert(sizeof(g%d::D%d) == %d && alignof(g%d::D%d) == %d && sizeof(std::pair<g%d::D%d, char>) == %d, "");'%(g,k,v['cl'][g,k][0],g,k,v['cl'][g,k][1],g,k,v['cl'][g,k][2])); wh[len(L)]=(g,k)
            f=out/('%s%d_%d.cpp'%(kind,seed,ch)); f.write_text('\n'.join(L)+'\n')
            p=subprocess.run([DRV,'verify',*opt,'--cerastes_verify_selftest=silicon_timeout',str(f)],capture_output=True,text=True); T=p.stdout+p.stderr
            for m in re.finditer(r'"([^"]*)", line (\d+): ((?:catastrophic )?error[^\n]*)',T):
                l=int(m.group(2)); x=m.group(3)
                if m.group(1).endswith(f.name) and l in wh:
                    if kind=='s': fe.add(wh[l])
                    else: r.setdefault(wh[l],x)
                elif '#cerastes' not in x: inv.add(x[:150]+' @'+m.group(1)[-12:]+':'+m.group(2))
            if kind=='q' and not ('did not finish' in T or '#cerastes' in T): inv.add('NOVERDICT '+T[-200:])
            f.unlink()
    return seed,(gs,v,r,fe,keys,inv)
C=collections.Counter()
def show(gs,g,k):
    txt=gs[g]; need={k}
    for j in range(k,-1,-1):
        if j in need: need|={int(x) for x in re.findall(r'\bT?D(\d+)\b',txt[j])}
    return '\n'.join('    '+txt[j] for j in sorted(need))
with cf.ThreadPoolExecutor(JOBS) as ex:
    for seed,x in ex.map(one,range(s0,s0+n)):
        if isinstance(x,str): C['skipped']+=1; print(seed,x,flush=True); continue
        gs,v,r,fe,keys,inv=x
        for i in list(inv)[:2]: print('INVALID',seed,i); C['invalid']+=1
        for g,k in keys:
            a={c:v[c].get((g,k)) for c in v}; diff=len(set(a.values()))>1; m=r.get((g,k)); acc=m is None
            C['differ' if diff else 'same','accepted' if acc else '(f)' if 'compute differently' in m else 'other '+m[:60],'fe!=clang' if (g,k) in fe else 'fe=clang']+=1
            if acc and (diff or (g,k) in fe) and not inv:
                print('ACCEPTED',seed,'g%d::D%d'%(g,k),a,'FE!=CLANG' if (g,k) in fe else '',flush=True); print(show(gs,g,k),flush=True)
for k,x in C.most_common(30): print(x,k)
