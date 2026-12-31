#!/usr/bin/env python3
# words.py: for every `sizeof T` row of scripts/stdlib_values.txt (T a library class): sizeof/alignof of a template with T as a
# [[no_unique_address]] member and as a base, by g++-16, g++-15, clang (libstdc++ 16, 15) and clang (libc++): where do they differ?
import re, subprocess, sys, pathlib, concurrent.futures as cf, json
W='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library'
out=pathlib.Path(sys.argv[1]).resolve(); out.mkdir(exist_ok=True)
groups=[]
for l in open(W+'/scripts/stdlib_values.txt'):
    l=l.rstrip('\n')
    if l=='group': groups.append({'pre':[], 'rows':[]}); continue
    if not groups or l.startswith('#') or not l: continue
    g=groups[-1]
    if l.startswith('include '): g['pre'].append('#include '+l[8:])
    elif l.startswith('decl '): g['pre'].append(l[5:])
    else:
        m=re.match(r'(?:(libstdc\+\+|libc\+\+) )?sizeof (.*)',l)
        if m: g['rows'].append((m.group(1),m.group(2)))
HELP='''
template<class T, bool = __is_class(T) || __is_union(T)> struct Mm { [[no_unique_address]] T d; char c; };
template<class T> struct Mm<T,false> { char d; };
template<class T, bool = __is_class(T) && !__is_final(T)> struct Bs : T { char zz; };
template<class T> struct Bs<T,false> { char d; };
template<class T, bool = __is_class(T) && !__is_final(T)> struct Bi : T { [[no_unique_address]] T d2; int zz : 3; };
template<class T> struct Bi<T,false> { char d; };
'''
CC={'g16':(['g++-16'],'libstdc++'),'g15':(['g++-15'],'libstdc++'),'cl16':(['clang++-21'],'libstdc++'),
    'cl15':(['clang++-21','--gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/15'],'libstdc++')}
MS=['Mm','Bs','Bi']
def job(a):
    k,gi,part,rows=a
    cc,lib=CC[k]; live=list(rows); g=groups[gi]
    for it in range(40):
        lines=(g['pre']+HELP.split('\n')+['#include <cstdio>','int main(){']); lines='\n'.join(lines).split('\n'); where={}
        for i,t in live:
            for m in MS:
                lines.append('std::printf("%d %s %%zu %%zu\\n", sizeof(%s<%s>), alignof(%s<%s>));'%(i,m,m,t,m,t)); where[len(lines)]=(i,m)
        lines.append('}')
        f=out/('%s_%d_%d.cpp'%(k,gi,part)); f.write_text('\n'.join(lines)+'\n'); exe=out/('%s_%d_%d'%(k,gi,part))
        p=subprocess.run(cc+['-std=c++20','-w','-O0']+(['-fmax-errors=0'] if 'g++' in cc[0] else ['-ferror-limit=0'])+[str(f),'-o',str(exe)],capture_output=True,text=True)
        if p.returncode==0:
            q=subprocess.run([str(exe)],capture_output=True,text=True); exe.unlink()
            return k,gi,{(int(x.split()[0]),x.split()[1]):tuple(x.split()[2:]) for x in q.stdout.split('\n') if x},it
        bad={where[int(m.group(1))][0] for m in re.finditer(re.escape(str(f))+r':(\d+):',p.stderr) if int(m.group(1)) in where}
        if not bad: return k,gi,{},'FAIL '+p.stderr[:300]
        live=[x for x in live if x[0] not in bad]
        if not live: return k,gi,{},it
    return k,gi,{},'ROUNDS'
jobs=[]
for gi,g in enumerate(groups):
    rows=[(i,t) for i,(lib,t) in enumerate(g['rows']) if lib in (None,'libstdc++')]
    for p in range(0,len(rows),150):
        for k in CC: jobs.append((k,gi,p,rows[p:p+150]))
print('groups',len(groups),'jobs',len(jobs),'rows',sum(len(g['rows']) for g in groups))
vals={k:{} for k in CC}
with cf.ThreadPoolExecutor(8) as ex:
    for k,gi,v,it in ex.map(job,jobs):
        if isinstance(it,str): print(k,gi,it)
        for (i,m),x in v.items(): vals[k][(gi,i,m)]=x
print({k:len(v) for k,v in vals.items()})
D={}
for key in set().union(*[set(v) for v in vals.values()]):
    a={k:vals[k].get(key) for k in vals}
    s16={x for x in (a['g16'],a['cl16']) if x}; s15={x for x in (a['g15'],a['cl15']) if x}
    if len(s16)>1 or len(s15)>1: D.setdefault((key[0],groups[key[0]]['rows'][key[1]][1]),{})[key[2]]=a
print('types that differ',len(D))
json.dump([{'pre':groups[g]['pre'],'type':t,'d':v} for (g,t),v in sorted(D.items())],open(out/'differ.json','w'))
for (g,t),v in sorted(D.items()): print(t, {m:tuple(x.values()) for m,x in v.items()})
