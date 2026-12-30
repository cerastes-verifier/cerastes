#!/usr/bin/env python3
# fuzz.py <out> <seed0> <n>: n files of random classes D0..D13, each built of leaves and earlier classes as bases, [[no_unique_address]]
# members, members, arrays; sizeof/alignof of in_found_result<D>, tuple<D, char>, pair<D, char> by g++-16, g++-15 and clang,
# and s2's verdict on each; prints the accepted ones on which the compilers differ, and where the front end's value is not clang's.
import os, random, re, subprocess, sys, pathlib, concurrent.futures as cf, collections
S='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3'
out=pathlib.Path(sys.argv[1]).resolve(); out.mkdir(exist_ok=True); s0=int(sys.argv[2]); n=int(sys.argv[3])
DRV=os.environ.get('DRV',S+'/js-wt/build/cerastes'); K=14
SPEC=['D() = default;','D(const D&) = default;','D(const D&) = delete; D() = default;','D& operator=(const D&) = delete;','~D() = default;','D() {}','D(int);','template<class T> D(T) {}',
      'template<class T> D(T) = delete;','D& operator=(D&&) = default;','~D() {}','void f() {}','explicit D(int, int) {}','constexpr D() noexcept = default;','D(D&&) = default; D& operator=(D&&) = default;','bool operator==(const D&) const = default;','virtual void vf() {}','static int sm;','using X = int; enum { q };']
WT=[4,3,3,3,3,6,2,3,1,2,3,2,1,2,2,2,1,1,1]
LEAF=['char','short','int','long','int*','double','long double','char[3]','int[2]','bool']
def gen(rnd):
    cls=[]; txt=[]
    for k in range(K):
        nm='D%d'%k; isu=rnd.random()<.07; fin=rnd.random()<.03
        if k<3:
            txt.append(['struct D0 {};','struct alignas(%d) D1 {};'%rnd.choice([1,2,4]),rnd.choice(['union D2 {};','struct D2 : D0 {};','struct D2 { [[no_unique_address]] D0 e; };'])][k])
            cls.append({'n':nm,'fin':False,'u':txt[-1].startswith('union'),'dc':True,'eb':k==2,'e':True}); continue
        empties=[c for c in cls if c['e']]
        bases=[]
        prev=[c for c in cls]
        if not isu and prev and rnd.random()<.55:
            picked=rnd.sample(prev,min(len(prev),rnd.choice([1,1,2])))
            if rnd.random()<.55: picked=picked[:1]+[rnd.choice(empties)]
            seen=set()
            for b in picked:
                if not b['fin'] and not b['u'] and b['n'] not in seen: seen.add(b['n']); bases.append(('virtual ' if rnd.random()<.05 else '')+rnd.choice(['','','public ','private '])+b['n'])
        mem=[]; empty=rnd.random()<.12
        for j in range(0 if empty else rnd.choice([1,1,2,2,3,4])):
            r=rnd.random(); x='m%d'%j
            nua='[[no_unique_address]] ' if rnd.random()<.4 else ''
            al='alignas(%d) '%rnd.choice([8,16]) if rnd.random()<.06 else ''
            acc=rnd.choice(['private: ','protected: ','public: ']) if rnd.random()<.08 else ''
            u=rnd.random()
            if u<.16 and prev:
                c=rnd.choice([c for c in prev if c['eb']] or prev) if rnd.random()<.7 else rnd.choice(empties)
                other=rnd.choice(['char %sn','int %sn','char %sn[2]',rnd.choice(prev)['n']+' %sn'])%x
                body='%s %sx; %s;'%(c['n'],x,other)
                if rnd.random()<.5: body='; '.join(reversed(body.rstrip(';').split('; ')))+';'
                if rnd.random()<.6: m='union { %s };'%body
                else: m=nua+'union { %s } %s;'%(body,x)
            elif u<.34:
                m='[[no_unique_address]] %s %s%s;'%(rnd.choice(empties)['n'],x,rnd.choice(['','','','[2]']))
            elif u<.40:
                m='%s %s;'%(rnd.choice(empties)['n'],x)
            elif r<.07: m='%s : %d;'%(rnd.choice(['int '+x,'char '+x,'long '+x]),rnd.randint(1,8))
            elif r<.10: m='int : %d;'%rnd.choice([0,3,3,20])
            elif r<.13: m='union { int %sa; char %sb[%d]; };'%(x,x,rnd.choice([3,4,5]))
            elif r<.16: m='struct { int %sa; char %sb; } %s;'%(x,x,x)
            elif r<.60 and prev:
                c=rnd.choice(prev); m=nua+al+c['n']+' '+x+(rnd.choice(['','','','','[2]']) if not nua else '')+(' {}' if rnd.random()<.03 and c['dc'] else '')+';'
            else:
                t=rnd.choice(LEAF); a=''
                if '[' in t: t,a=t[:t.index('[')],t[t.index('['):]
                m=nua+al+t+' '+x+a+(' = {}' if rnd.random()<.04 else '')+';'
            mem.append(acc+m)
        sp=''
        if rnd.random()<.45 and not isu: sp=rnd.choices(SPEC,WT)[0]
        elif isu: sp=rnd.choice(['','D() {} ~D() {}','D() {}'])
        sp=re.sub(r'\bD\b',nm,sp)
        parts=[sp]+mem if rnd.random()<.5 else mem[:1]+['public: '+sp]+mem[1:]
        if any('private: ' in p or 'protected: ' in p for p in mem): parts=[sp]+mem
        txt.append('%s %s%s%s { %s };'%('union' if isu else 'struct',nm,' final' if fin else '',(' : '+', '.join(bases)) if bases else '',' '.join(p for p in parts if p)))
        eb=any(b.split()[-1] in {c['n'] for c in empties} or cls[int(b.split()[-1][1:])]['eb'] for b in bases)
        cls.append({'n':nm,'fin':fin,'u':isu,'dc':'delete' not in sp,'eb':eb,'e':not mem and not sp.startswith('virtual')})
    return txt
W=['std::ranges::in_found_result<%s>','std::tuple<%s, char>','std::pair<%s, char>','std::ranges::in_in_result<%s, %s>']
def ty(w,nm): return w.replace('%s',nm)
PRE='#include <algorithm>\n#include <tuple>\n#include <utility>\n'
CC={'g16':['g++-16'],'g15':['g++-15'],'cl':['clang++-21']}
def comp(k,seed,txt):
    live=[(d,w) for d in range(K) for w in range(4)]; dead=set()
    for it in range(12):
        L=(PRE+'\n'.join('' if d in dead else t for d,t in enumerate(txt))+'\n#include <cstdio>\nint main(){').split('\n'); where={}
        base=PRE.count('\n')
        for d,w in live:
            if d in dead: continue
            t=ty(W[w],'D%d'%d); L.append('std::printf("%d %d %%zu %%zu\\n", sizeof(%s), alignof(%s));'%(d,w,t,t)); where[len(L)]=(d,w)
        L.append('}'); f=out/('z%d_%s.cpp'%(seed,k)); f.write_text('\n'.join(L)+'\n'); exe=out/('z%d_%s'%(seed,k))
        p=subprocess.run(CC[k]+['-std=c++20','-w',str(f),'-o',str(exe)],capture_output=True,text=True)
        if p.returncode==0:
            q=subprocess.run([str(exe)],capture_output=True,text=True); exe.unlink(); f.unlink()
            return {(int(a),int(b)):(int(c),int(e)) for a,b,c,e in (l.split() for l in q.stdout.split('\n') if l)}, None
        lines={int(m.group(1)) for m in re.finditer(re.escape(str(f))+r':(\d+):',p.stderr)}
        nb={where[l] for l in lines if l in where}; nd={l-1-base for l in lines if base<l<=base+K}
        nd={d for d in nd if d not in dead}
        if not nb and not nd: return {}, p.stderr[:200]
        if nd: 
            return {}, 'class '+' '.join(txt[d] for d in sorted(nd))[:200]
        live=[x for x in live if x not in nb]
    return {}, 'rounds'
def one(seed):
    rnd=random.Random(seed)
    for t in range(40):
        txt=gen(rnd)
        p=subprocess.run(['clang++-21','-std=c++20','-w','-fsyntax-only','-x','c++','-'],input='\n'.join(txt),capture_output=True,text=True)
        if p.returncode: continue
        p=subprocess.run(['g++-16','-std=c++20','-w','-fsyntax-only','-x','c++','-'],input='\n'.join(txt),capture_output=True,text=True)
        if p.returncode==0: break
    else: return seed,None
    v={}; 
    for k in CC:
        v[k],e=comp(k,seed,txt)
        if e: return seed,('compile '+k+' '+e)
    hd=out/('h%d.h'%seed); hd.write_text('#pragma once\n#pragma GCC system_header\n'+'\n'.join(txt)+'\n')
    f=out/('q%d.cpp'%seed); L=('#include <cerastes.h>\n'+PRE+'#include "h%d.h"'%seed).split('\n'); where={}
    keys=sorted(set(v['cl'])&set(v['g16']))
    for d,w in keys: L.append('unsigned long f%d_%d() { return sizeof(%s); }'%(d,w,ty(W[w],'D%d'%d))); where[len(L)]=(d,w)
    f.write_text('\n'.join(L)+'\n')
    p=subprocess.run([DRV,'verify','--cerastes_verify_selftest=silicon_timeout',str(f)],capture_output=True,text=True); T=p.stdout+p.stderr
    got={}
    for m in re.finditer(r'"%s", line (\d+): ((?:catastrophic )?error[^\n]*)'%re.escape(str(f)),T): got.setdefault(int(m.group(1)),m.group(2))
    if re.search(r'line \d+: (?:catastrophic )?error #\d', T) or 'too many errors' in T or 'error limit' in T: return seed,'FE '+str([x for x in got.values() if '#cerastes' not in x][:1])+T[-150:]
    r={}
    for l,k in where.items(): r[k]=got.get(l)
    g=out/('s%d.cpp'%seed); L=(PRE+'#include "h%d.h"'%seed).split('\n'); wh={}
    for k in keys: t=ty(W[k[1]],'D%d'%k[0]); L.append('static_assert(sizeof(%s) == %d && alignof(%s) == %d, "");'%(t,v['cl'][k][0],t,v['cl'][k][1])); wh[len(L)]=k
    g.write_text('\n'.join(L)+'\n')
    p=subprocess.run([DRV,'verify','--cerastes_verify_selftest=silicon_timeout',str(g)],capture_output=True,text=True); T=p.stdout+p.stderr
    fe={wh[int(m.group(1))] for m in re.finditer(r'"%s", line (\d+): error[^\n]*'%re.escape(str(g)),T) if int(m.group(1)) in wh}
    return seed,(txt,v,r,fe,keys)
C=collections.Counter()
with cf.ThreadPoolExecutor(3) as ex:
    for seed,x in ex.map(one,range(s0,s0+n)):
        if x is None or isinstance(x,str): C['skipped']+=1; C[str(x)[:60]]+=1; continue
        txt,v,r,fe,keys=x; keep=False
        for k in keys:
            a={c:v[c].get(k) for c in v}; diff=len({y for y in a.values() if y})>1; acc=r[k] is None; fr='compute differently' in (r[k] or '')
            C['differ' if diff else 'same',('accepted' if acc else '(f)' if fr else 'other'),'fe!=clang' if k in fe else 'fe=clang']+=1
            if acc and (diff or k in fe):
                keep=True; print('ACCEPTED',seed,k,ty(W[k[1]],'D%d'%k[0]),a,'FE DIFFERS FROM CLANG' if k in fe else '')
        if keep: print('   '+'\n   '.join(txt))
        else:
            (out/('q%d.cpp'%seed)).unlink(); (out/('s%d.cpp'%seed)).unlink(); (out/('h%d.h'%seed)).unlink()
for k,x in C.most_common(30): print(x,k)
