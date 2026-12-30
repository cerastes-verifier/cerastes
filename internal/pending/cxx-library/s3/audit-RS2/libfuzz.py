#!/usr/bin/env python3
# libfuzz.py <out> <seed> <n>: n random library types, three deep; sizeof/alignof by g++-16, g++-15, clang (libstdc++ 16, 15);
# s2's verdict on every type where they differ and on a sample of the others (the price); the front end's value by static_assert.
import random, re, subprocess, sys, pathlib, concurrent.futures as cf, collections
S='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3'
out=pathlib.Path(sys.argv[1]).resolve(); out.mkdir(exist_ok=True); rnd=random.Random(int(sys.argv[2])); N=int(sys.argv[3])
DRV=S+'/frozen/j3/cerastes'
R='std::ranges::'
LEAF=['int','char','short','long','int*','std::less<>','std::greater<>','std::less<>','std::allocator<int>','std::monostate','std::string','std::strong_ordering','std::tuple<>','long double','std::in_place_t','std::chrono::weekday','std::vector<int>','std::unique_ptr<int>','std::default_sentinel_t','std::back_insert_iterator<std::vector<int>>','std::string_view','std::from_chars_result']
TM=[(R+'in_found_result<%s>',1),(R+'in_in_result<%s, %s>',2),(R+'in_out_result<%s, %s>',2),(R+'in_in_out_result<%s, %s, %s>',3),(R+'min_max_result<%s>',1),(R+'in_fun_result<%s, %s>',2),
 ('std::tuple<%s>',1),('std::tuple<%s, %s>',2),('std::tuple<%s, %s, %s>',3),('std::pair<%s, %s>',2),('std::optional<%s>',1),('std::variant<%s, %s>',2),(R+'single_view<%s>',1),('std::atomic<%s>',1),
 ('std::unique_ptr<int, %s>',1),('std::vector<%s>',1),(R+'owning_view<std::vector<%s>>',1),(R+'transform_view<'+R+'empty_view<int>, %s>',1),('std::move_iterator<%s*>',1),('std::shared_ptr<%s>',1),('std::pair<const %s, %s>',2),('std::tuple<%s&, %s>',2),
 ('std::set<int, %s>',1),('std::priority_queue<int, std::vector<int>, %s>',1),('std::complex<%s>',1),('std::unordered_set<int, %s, %s>',2),(R+'common_view<'+R+'single_view<%s>>',1),(R+'take_view<'+R+'single_view<%s>>',1),(R+'reverse_view<'+R+'single_view<%s>>',1),(R+'filter_view<'+R+'empty_view<int>, %s>',1)]
WT=[6,6,6,3,3,3,3,6,4,5,4,3,4,2,3,1,1,2,1,1,1,1,1,1,1,1,1,2,1,1]
def ty(d):
    if d==0 or rnd.random()<.12: return rnd.choice(LEAF)
    t,n=rnd.choices(TM,WT)[0]
    a=[ty(d-1) if rnd.random()<.75 else rnd.choice(LEAF) for _ in range(n)]
    if n>1 and rnd.random()<.2: a=[a[0]]*n
    return t%tuple(a)
types=sorted({ty(rnd.choice([2,3,3])) for _ in range(N)}); types=[t for t in types if t not in LEAF and len(t)<900]
types=list(enumerate(types))
PRE='\n'.join('#include <%s>'%h for h in 'algorithm functional tuple utility optional variant compare charconv ranges memory queue set unordered_set vector string atomic iterator chrono complex'.split())
CC={'g16':['g++-16'],'g15':['g++-15'],'cl16':['clang++-21'],'cl15':['clang++-21','--gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/15']}
def job(a):
    k,p,live=a
    for it in range(30):
        L=(PRE+'\n#include <cstdio>\nint main(){').split('\n'); wh={}
        for i,t in live: L.append('std::printf("%d %%zu %%zu\\n", sizeof(%s), alignof(%s));'%(i,t,t)); wh[len(L)]=i
        L.append('}'); f=out/('l%s_%d.cpp'%(k,p)); f.write_text('\n'.join(L)+'\n'); exe=out/('l%s_%d'%(k,p))
        q=subprocess.run(CC[k]+['-std=c++20','-w']+(['-fmax-errors=0'] if 'g++' in CC[k][0] else ['-ferror-limit=0'])+[str(f),'-o',str(exe)],capture_output=True,text=True)
        if q.returncode==0:
            r=subprocess.run([str(exe)],capture_output=True,text=True); exe.unlink(); f.unlink()
            return k,{int(x.split()[0]):tuple(x.split()[1:]) for x in r.stdout.split('\n') if x}
        bad={wh[int(m.group(1))] for m in re.finditer(re.escape(str(f))+r':(\d+):',q.stderr) if int(m.group(1)) in wh}
        if not bad: print(k,p,'FAIL',q.stderr[:300]); return k,{}
        live=[x for x in live if x[0] not in bad]
    return k,{}
V={k:{} for k in CC}
with cf.ThreadPoolExecutor(3) as ex:
    for k,v in ex.map(job,[(k,p,types[p:p+150]) for p in range(0,len(types),150) for k in CC]): V[k].update(v)
name=dict(types); D=[i for i,_ in types if len({x for x in (V['g16'].get(i),V['cl16'].get(i)) if x})>1 or len({x for x in (V['g15'].get(i),V['cl15'].get(i)) if x})>1]
ok=[i for i in V['cl16'] if i in V['g16']]
same=[i for i in ok if i not in set(D)]; rnd.shuffle(same); ask=[i for i in D if i in V['cl16']]+same[:int(sys.argv[4])]
print('types',len(types),'measured',len(ok),'differ',len(D),'asked',len(ask))
def hook(ch):
    r={}; fe=set()
    for kind in ('q','s'):
        L=(('#include <cerastes.h>\n' if kind=='q' else '')+PRE).split('\n'); wh={}
        for i in ch:
            L.append('unsigned long f%d() { return sizeof(%s); }'%(i,name[i]) if kind=='q' else 'static_assert(sizeof(%s) == %s && alignof(%s) == %s, "");'%(name[i],V['cl16'][i][0],name[i],V['cl16'][i][1])); wh[len(L)]=i
        f=out/('%s%d.cpp'%(kind,ch[0])); f.write_text('\n'.join(L)+'\n')
        p=subprocess.run([DRV,'verify','--cerastes_verify_selftest=silicon_timeout',str(f)],capture_output=True,text=True); T=p.stdout+p.stderr
        g={}
        for m in re.finditer(r'"%s", line (\d+): ((?:catastrophic )?error[^\n]*)'%re.escape(str(f)),T): g.setdefault(int(m.group(1)),m.group(2))
        if kind=='q':
            bad=[x for x in g.values() if '#cerastes' not in x]
            if bad: print('FRONT-END ERROR',bad[0][:200])
            for l,i in wh.items(): r[i]=('INVALID' if bad else g.get(l))
        else: fe={wh[l]:x for l,x in g.items() if l in wh}
        f.unlink()
    return r,fe
C=collections.Counter(); O=collections.Counter()
with cf.ThreadPoolExecutor(3) as ex:
    for r,fe in ex.map(hook,[ask[i:i+50] for i in range(0,len(ask),50)]):
        for i,x in r.items():
            v='accepted' if x is None else '(f)' if 'compute differently' in x else 'INVALID' if x=='INVALID' else 'other'
            C['differ' if i in D else 'same',v,'FE!=CLANG' if i in fe else '']+=1
            if v=='accepted' and i in D: print('ACCEPTED DIFFERS',name[i],{k:V[k].get(i) for k in V})
            if i in fe: print('FE DIFFERS',v,name[i],V['cl16'][i],fe[i][:120])
            if v=='(f)' and i not in D: O[re.search(r'\(`(.*)` stands',x).group(1)[:80] if re.search(r'\(`(.*)` stands',x) else x[-90:]]+=1
for k,x in C.items(): print(x,k)
print('refused though equal, by the class named:'); [print('  ',x,k) for k,x in O.most_common(12)]
