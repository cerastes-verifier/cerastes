#!/usr/bin/env python3
# nest.py <out>: every `sizeof` row of scripts/stdlib_values.txt over RowP4 (and extra internal templates), with RowP4 replaced by
# library classes that the compilers read differently; sizeof and alignof by g++-16, g++-15, clang over libstdc++ 16, 15 and clang
# over libc++.  Then: s2 over each type (accepted or not), and the front end's value against clang's by static_assert.
import re, subprocess, sys, pathlib, concurrent.futures as cf, json
W='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library'; S=W+'/build/cxx-library/s3'
out=pathlib.Path(sys.argv[1]).resolve(); out.mkdir(exist_ok=True)
DRV=S+'/frozen/s2/cerastes'
ARGS={'R1':'std::ranges::in_found_result<int>','R2':'std::ranges::in_found_result<std::ranges::in_found_result<int>>',
 'EE':'std::ranges::in_in_result<std::less<>, std::greater<>>','EL':'std::ranges::in_in_result<std::less<>, std::less<>>',
 'EI':'std::ranges::in_out_result<std::ranges::in_in_result<std::less<>, std::greater<>>, int>','TE':'std::tuple<std::less<>, int>',
 'PL':'std::pair<std::less<>, char>','OC':'std::optional<char>','MO':'std::monostate','SO':'std::strong_ordering',
 'FC':'std::from_chars_result','R3':'std::ranges::in_in_out_result<std::ranges::in_found_result<int>, char, std::tuple<std::less<>, std::ranges::in_found_result<int>>>',
 'SV':'std::ranges::single_view<std::ranges::in_found_result<int>>','VA':'std::variant<std::ranges::in_found_result<int>, char>'}
inc='\n'.join('#include <%s>'%h for h in 'algorithm functional tuple utility optional variant compare charconv ranges memory list forward_list map set unordered_map unordered_set future vector string deque queue stack any atomic iterator thread mutex complex chrono format coroutine numeric memory_resource scoped_allocator stop_token'.split())
rows=[]
for l in open(W+'/scripts/stdlib_values.txt'):
    m=re.match(r'(?:(libstdc\+\+|libc\+\+) )?sizeof (.*\bRowP4\b.*)',l.strip())
    if m and 'RowP4()' not in l: rows.append((m.group(1),m.group(2)))
for t in ['std::_List_node<RowP4>','std::_Fwd_list_node<RowP4>','std::_Rb_tree_node<RowP4>','std::__detail::_Hash_node<RowP4, true>','std::__detail::_Hash_node<RowP4, false>',
          'std::__future_base::_Result<RowP4>','__gnu_cxx::__aligned_membuf<RowP4>','__gnu_cxx::__aligned_buffer<RowP4>','std::list<RowP4>::iterator','std::set<RowP4>::node_type','std::map<int, RowP4>::node_type',
          'std::map<int, RowP4>::insert_return_type','std::pair<const int, RowP4>','std::ranges::transform_view<std::ranges::empty_view<int>, RowP4>','std::unique_ptr<int, RowP4>','std::set<int, RowP4>','std::unordered_set<int, RowP4, RowP4>',
          'std::vector<int, RowP4>','std::priority_queue<int, std::vector<int>, RowP4>','std::ranges::filter_view<std::ranges::empty_view<int>, RowP4>','std::ranges::iota_view<int, RowP4>','std::tuple<RowP4, RowP4>','std::tuple<RowP4, char, RowP4>']:
    rows.append(('libstdc++' if '::_' in t else None,t))
rows=sorted(set(rows),key=str)
types=[]
seen=set()
for lib,t in rows:
    for a,x in ARGS.items():
        u=re.sub(r'\bRowP4\b',x,t)
        if (lib,u) not in seen: seen.add((lib,u)); types.append((len(types),lib,u))
print('rows',len(rows),'types',len(types))
PRE=inc+'\nstruct alignas(8) RowP8 { char c[9]; }; struct RowP1 { char c; };\n'
CC={'g16':(['g++-16'],'libstdc++'),'g15':(['g++-15'],'libstdc++'),'cl16':(['clang++-21'],'libstdc++'),
    'cl15':(['clang++-21','--gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/15'],'libstdc++'),'clx':(['clang++-21','-stdlib=libc++'],'libc++')}
def job(a):
    k,part,live=a; cc,lib=CC[k]
    for it in range(30):
        lines=(PRE+'#include <cstdio>\nint main(){').split('\n'); where={}
        for i,_,t in live:
            lines.append('std::printf("%d %%zu %%zu\\n", sizeof(%s), alignof(%s));'%(i,t,t)); where[len(lines)]=i
        lines.append('}'); f=out/('n_%s_%d.cpp'%(k,part)); f.write_text('\n'.join(lines)+'\n'); exe=out/('n_%s_%d'%(k,part))
        p=subprocess.run(cc+['-std=c++20','-w','-O0']+(['-fmax-errors=0'] if 'g++' in cc[0] else ['-ferror-limit=0'])+[str(f),'-o',str(exe)],capture_output=True,text=True)
        if p.returncode==0:
            q=subprocess.run([str(exe)],capture_output=True,text=True); exe.unlink()
            return k,{int(x.split()[0]):tuple(x.split()[1:]) for x in q.stdout.split('\n') if x}
        bad={where[int(m.group(1))] for m in re.finditer(re.escape(str(f))+r':(\d+):',p.stderr) if int(m.group(1)) in where}
        if not bad: print(k,part,'FAIL',p.stderr[:300]); return k,{}
        live=[x for x in live if x[0] not in bad]
        if not live: return k,{}
    return k,{}
vals={k:{} for k in CC}
jobs=[(k,p,[t for t in types[p:p+200] if t[1] in (None,CC[k][1])]) for p in range(0,len(types),200) for k in CC]
with cf.ThreadPoolExecutor(8) as ex:
    for k,v in ex.map(job,[j for j in jobs if j[2]]): vals[k].update(v)
print({k:len(v) for k,v in vals.items()})
def differs(i):
    a={k:vals[k].get(i) for k in vals}
    return len({x for x in (a['g16'],a['cl16']) if x})>1 or len({x for x in (a['g15'],a['cl15']) if x})>1
D={i for i,_,_ in types if differs(i)}
print('types that differ',len(D))
# cerastes
def hook(a):
    lib,ref,part,ts=a
    lines=('#include <cerastes.h>\n'+PRE.replace('struct alignas(8) RowP8 { char c[9]; }; struct RowP1 { char c; };','typedef __INT64_TYPE__ RowDummy;')).split('\n'); where={}; res={}; av={}
    for i,_,t in ts:
        lines.append('unsigned long f%d() { return sizeof(%s); }'%(i,t)); where[len(lines)]=i
    f=out/('h_%s_%d.cpp'%(lib.replace('+','x'),part)); f.write_text('\n'.join(lines)+'\n')
    p=subprocess.run([DRV,'verify','--stdlib='+lib,'--cerastes_verify_selftest=silicon_timeout',str(f)],capture_output=True,text=True); T=p.stdout+p.stderr
    got={}
    for m in re.finditer(r'"%s", line (\d+): ((?:catastrophic )?error[^\n]*)'%re.escape(str(f)),T): got.setdefault(int(m.group(1)),m.group(2))
    fe=[x for x in got.values() if '#cerastes' not in x]
    for l,i in where.items(): res[i]=('FE ' if fe else '')+(got.get(l) or 'ACCEPTED')
    lines=(PRE).split('\n'); where={}
    for i,_,t in ts:
        s,al=vals[ref][i]; lines.append('static_assert(sizeof(%s) == %s && alignof(%s) == %s, "");'%(t,s,t,al)); where[len(lines)]=i
    f=out/('s_%s_%d.cpp'%(lib.replace('+','x'),part)); f.write_text('\n'.join(lines)+'\n')
    p=subprocess.run([DRV,'verify','--stdlib='+lib,'--cerastes_verify_selftest=silicon_timeout',str(f)],capture_output=True,text=True); T=p.stdout+p.stderr
    for m in re.finditer(r'"%s", line (\d+): ((?:catastrophic )?error[^\n]*)'%re.escape(str(f)),T):
        if int(m.group(1)) in where: av.setdefault(where[int(m.group(1))],m.group(2))
    return lib,res,av
hj=[]
for lib,ref in (('libstdc++','cl16'),('libc++','clx')):
    ts=[t for t in types if t[0] in vals[ref] and 'RowP' not in t[2]]
    for p in range(0,len(ts),60): hj.append((lib,ref,p,ts[p:p+60]))
R={}; A={}
with cf.ThreadPoolExecutor(8) as ex:
    for lib,r,a in ex.map(hook,hj):
        for i,x in r.items(): R[(lib,i)]=x
        for i,x in a.items(): A[(lib,i)]=x
name={i:t for i,_,t in types}
import collections
print(collections.Counter((lib,(x[:3]=='FE '),'ACC' if x.endswith('ACCEPTED') else ('f' if 'lay out differently' in x else 'other'), i in D) for (lib,i),x in R.items()))
print('--- differ and accepted')
for (lib,i),x in sorted(R.items()):
    if lib=='libstdc++' and i in D and 'lay out differently' not in x: print(name[i],{k:vals[k].get(i) for k in vals},x[:150])
print('--- front end against clang (static_assert)')
for (lib,i),x in sorted(A.items()): print(lib,name[i],vals['cl16' if lib=='libstdc++' else 'clx'][i],x[:140], '| code:',R[(lib,i)][:60])
json.dump({'R':{l+'|'+name[i]:x for (l,i),x in R.items()},'D':[name[i] for i in D]},open(out/'res.json','w'))
