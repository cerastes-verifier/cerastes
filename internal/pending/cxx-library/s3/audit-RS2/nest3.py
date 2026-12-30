#!/usr/bin/env python3
# nest3.py <out> <seed> <n> <libstdc++|libc++>: exported classes of the row file put at random into each other (every template row over RowP*,
# its arguments replaced); sizeof/alignof by the compilers, the front end by static_assert, j3's verdict on each type on which a reader differs.
import re, subprocess, sys, os, random, pathlib, collections, concurrent.futures as cf
S='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3'
out=pathlib.Path(sys.argv[1]).resolve(); out.mkdir(exist_ok=True); rnd=random.Random(int(sys.argv[2])); N=int(sys.argv[3]); LIB=sys.argv[4]
JOBS=int(os.environ.get('JOBS','5')); DRV=S+'/frozen/j3/cerastes'; OPT=['--stdlib=libc++'] if LIB=='libc++' else []
INC='algorithm functional tuple utility optional variant compare charconv ranges memory list forward_list map set unordered_map unordered_set future vector string deque queue stack any atomic iterator thread mutex complex chrono format coroutine numeric memory_resource scoped_allocator stop_token barrier latch semaphore bitset filesystem locale iostream sstream fstream regex random valarray typeindex source_location condition_variable shared_mutex system_error span string_view numbers bit'.split()
PRE='\n'.join('#include <%s>'%h for h in INC)
closed=set(); tmpl=set()
BAD=re.compile(r'::(value_type|pointer|reference|const_pointer|const_reference|rep|period|size_type|difference_type|type|is_\w+|propagate\w+|iterator_\w+|\w+_type)$|_t<|^std::(is_|add_|remove_|make_|numeric_limits|integral|enable_if|conditional|rank|extent|tuple_size|tuple_element|variant_|decay|common_|underlying|iterator_traits|iterator<|allocator_traits|pointer_traits|char_traits|hash|invoke|has_|alignment|has)|\bRow\w+\(\)|chrono::\w*_?(clock)|decltype|^(int|char|long|unsigned)|std::ranges::(iterator|sentinel|range)_|_v<|std::(experimental)')
for l in open(S+'/j3-wt/scripts/stdlib_values.txt'):
    m=re.match(r'(?:(libstdc\+\+|libc\+\+)\S* )?sizeof (.*)$',l.strip())
    if not m or (m.group(1) and m.group(1)!=LIB) or BAD.search(m.group(2)): continue
    t=m.group(2)
    if 'RowP' in t: tmpl.add(re.sub(r'\bRowP\d+\b','@',t))
    elif 'Row' not in t: closed.add(t)
closed=sorted(closed); tmpl=sorted(tmpl)
EX=['std::ranges::single_view<@>','std::ranges::owning_view<std::vector<@>>','std::ranges::transform_view<std::ranges::single_view<@>, @>','std::ranges::filter_view<std::ranges::owning_view<std::vector<@>>, @>','std::ranges::common_view<std::ranges::owning_view<std::set<@>>>','std::ranges::join_view<std::ranges::owning_view<std::vector<std::vector<@>>>>','std::ranges::take_while_view<std::ranges::owning_view<std::vector<@>>, @>','std::ranges::drop_while_view<std::ranges::single_view<@>, @>','std::ranges::iota_view<@*, @*>','std::set<@, @>','std::map<@, @, @>::node_type','std::unordered_map<@, @, @, @>','std::unordered_map<int, @>::local_iterator','std::unordered_set<@>::iterator','std::unique_ptr<@, @>','std::shared_ptr<@>','std::weak_ptr<@>','std::function<@(@)>','std::packaged_task<@(@)>','std::pair<@, @>','std::pair<const @, @>','std::tuple<@, @>','std::tuple<@, @, @>','std::variant<@, @>','std::variant<std::monostate, @, @>','std::optional<@>','std::vector<@, std::allocator<@>>','std::priority_queue<@, std::vector<@>, @>','std::queue<@>','std::counted_iterator<@*>','std::common_iterator<@*, std::unreachable_sentinel_t>','std::common_iterator<@*, std::default_sentinel_t>','std::back_insert_iterator<std::vector<@>>','std::reference_wrapper<@>','std::scoped_allocator_adaptor<std::allocator<@>>','std::promise<@>','std::future<@>','std::barrier<@>','std::atomic<@*>','std::initializer_list<@>','std::unordered_map<int, @>::node_type','std::unordered_map<@, @>::insert_return_type','std::list<@>::iterator','std::map<int, @>::value_compare','std::match_results<@*>','std::ranges::in_found_result<@>','std::ranges::in_in_result<@, @>','std::ranges::in_out_result<@, @>','std::ranges::in_in_out_result<@, @, @>','std::ranges::in_fun_result<@, @>','std::ranges::in_out_out_result<@, @, @>','std::ranges::min_max_result<@>','std::ranges::subrange<@*>','std::__detail::_Hash_node<@, true>' if LIB=='libstdc++' else 'std::__hash_node<@, void*>','std::_Rb_tree_node<@>' if LIB=='libstdc++' else 'std::__tree_node<@, void*>']
LEAF=['int','char','short','long double','int*','std::less<>','std::string','std::allocator<int>','std::monostate','double','bool','std::greater<int>','std::less<int>']
W=[3 if t in EX else 1 for t in tmpl]
def arg(d):
    r=rnd.random()
    if r<.40 or d<=0: return rnd.choice(closed)
    if r<.58: return rnd.choice(LEAF)
    return ty(d-1)
def ty(d):
    t=rnd.choice(EX) if rnd.random()<.6 else rnd.choice(tmpl)
    a=[arg(d) for _ in range(t.count('@'))]
    if len(a)>1 and rnd.random()<.25: a=[a[0]]*len(a)
    it=iter(a); return re.sub('@',lambda m:next(it),t)
types=set()
while len(types)<N:
    t=ty(rnd.choice([1,2,2,3]))
    if len(t)<700: types.add(t)
types=list(enumerate(sorted(types)))
print('closed',len(closed),'templates',len(tmpl),'types',len(types),flush=True)
CC={'g16':['g++-16'],'g15':['g++-15'],'cl16':['clang++-21'],'cl15':['clang++-21','--gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/15']} if LIB=='libstdc++' else {'cl16':['clang++-21','-stdlib=libc++']}
def job(a):
    k,p,live=a
    for it in range(25):
        L=(PRE+'\n#include <cstdio>\n').split('\n'); wh={}
        # one array per type: the values are read from the object's symbols, no link
        L.append('template<class T> struct V { static const unsigned long v[2]; }; template<class T> const unsigned long V<T>::v[2] = {sizeof(T), alignof(T)};')
        L.append('int main(){')
        for i,t in live: L.append('std::printf("%d %%zu %%zu\\n", sizeof(%s), alignof(%s));'%(i,t,t)); wh[len(L)]=i
        L.append('}'); f=out/('l%s_%d.cpp'%(k,p)); f.write_text('\n'.join(L)+'\n'); exe=out/('l%s_%d'%(k,p))
        q=subprocess.run(CC[k]+['-std=c++20','-w']+(['-fmax-errors=0'] if 'g++' in CC[k][0] and 'clang' not in CC[k][0] else ['-ferror-limit=0'])+[str(f),'-o',str(exe)],capture_output=True,text=True)
        if q.returncode==0:
            r=subprocess.run([str(exe)],capture_output=True,text=True); exe.unlink(); f.unlink()
            return k,{int(x.split()[0]):tuple(x.split()[1:]) for x in r.stdout.split('\n') if x}
        bad={wh[int(m.group(1))] for m in re.finditer(re.escape(str(f))+r':(\d+):',q.stderr) if int(m.group(1)) in wh}
        if not bad: print(k,p,'FAIL',q.stderr[:300],flush=True); return k,{}
        live=[x for x in live if x[0] not in bad]
    return k,{}
V={k:{} for k in CC}
with cf.ThreadPoolExecutor(JOBS) as ex:
    for k,v in ex.map(job,[(k,p,types[p:p+90]) for p in range(0,len(types),90) for k in CC]): V[k].update(v)
name=dict(types)
print({k:len(v) for k,v in V.items()},flush=True)
D=set()
for i,_ in types:
    for a,b in (('g16','cl16'),('g15','cl15')):
        x=V.get(a,{}).get(i); y=V.get(b,{}).get(i)
        if x and y and x!=y: D.add(i)
print('compilers differ',len(D),flush=True)
ref=sorted(V['cl16'])
def ask(kind,ch,no):
    dead=set()
    for it in range(20):
        L=(('#include <cerastes.h>\n' if kind=='q' else '')+PRE).split('\n'); wh={}
        for i in ch:
            if i in dead: continue
            L.append('unsigned long f%d() { return sizeof(%s); }'%(i,name[i]) if kind=='q' else 'static_assert(sizeof(%s) == %s && alignof(%s) == %s, "");'%(name[i],V['cl16'][i][0],name[i],V['cl16'][i][1])); wh[len(L)]=i
        f=out/('%s%d.cpp'%(kind,no)); f.write_text('\n'.join(L)+'\n')
        p=subprocess.run([DRV,'verify',*OPT,'--cerastes_verify_selftest=silicon_timeout',str(f)],capture_output=True,text=True); T=p.stdout+p.stderr
        g={}
        for m in re.finditer(r'"%s", line (\d+): ((?:catastrophic )?error[^\n]*(?:\n[ \t]+[^\n]*)*)'%re.escape(str(f)),T): g.setdefault(int(m.group(1)),' '.join(m.group(2).split()))
        hard={wh[l] for l,x in g.items() if l in wh and '#cerastes' not in x and 'static assertion' not in x}
        if 'error limit' in T or 'too many errors' in T: print('LIMIT',kind,no,flush=True)
        if hard and (kind=='q'): dead|=hard; continue
        if kind=='q' and not ('did not finish' in T or '#cerastes' in T): print('NOVERDICT',no,T[-300:],flush=True)
        return kind,ch,{wh[l]:x for l,x in g.items() if l in wh},dead
    return kind,ch,{},set(ch)
FE={}
with cf.ThreadPoolExecutor(JOBS) as ex:
    for _,ch,g,_d in ex.map(lambda a:ask('s',*a),[(ref[p:p+85],p) for p in range(0,len(ref),85)]): FE.update(g)
hard={i for i,x in FE.items() if 'static assertion' not in x}
print('front end differs',len(FE)-len(hard),'rejects',len(hard),flush=True)
q=sorted((D&set(ref))|(set(FE)-hard)); extra=[i for i in ref if i not in set(q) and i not in hard]; rnd.shuffle(extra); price=extra[:int(sys.argv[5]) if len(sys.argv)>5 else 0]
R={}; dead=set()
with cf.ThreadPoolExecutor(JOBS) as ex:
    for _,ch,g,d in ex.map(lambda a:ask('q',*a),[((q+price)[p:p+85],p) for p in range(0,len(q+price),85)]): R.update(g); dead|=d
C=collections.Counter()
for i in q+price:
    x=R.get(i); v='dead' if i in dead else 'ACCEPTED' if x is None else '(f)' if 'compute differently' in x else 'other'
    C['reader differs' if i in set(q) else 'same',v]+=1
    if i in set(q) and v=='ACCEPTED': print('ACCEPTED DIFFERS',name[i],{k:V[k].get(i) for k in V},'FE!=CLANG' if i in FE else '')
    elif v=='other': C['why',re.sub(r'`[^`]*`','`..`',x)[:110]]+=1
    elif v=='(f)' and i not in set(q): print('PRICE',name[i][:200],'| by',re.search(r'\(see `(.*)` in what',x).group(1)[:120] if re.search(r'\(see `(.*)` in what',x) else '')
for k,x in C.most_common(30): print(x,k)
