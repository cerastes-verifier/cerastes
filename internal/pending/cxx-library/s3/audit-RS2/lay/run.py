# run.py <s|x> : every complete class of the dump, nameable, by clang's layout; g++-16 and the front end by static_assert; then j3 on those that differ
import re,sys,os,subprocess,collections,concurrent.futures as cf
S=os.environ['S'];A=os.environ['A'];k=sys.argv[1]; lib={'s':'libstdc++','x':'libc++'}[k]
t=open(A+'/lay/%s.txt'%k).read(); rec={}
for b in t.split('*** Dumping AST Record Layout')[1:]:
    m=re.search(r'^\s*0 \| (?:struct|class|union) (.*?)(?: \(empty\))?$',b,flags=re.M); z=re.search(r'\[sizeof=(\d+),.*?align=(\d+)',b,flags=re.S)
    if m and z: rec[m.group(1).strip()]=(int(z.group(1)),int(z.group(2)),b)
print('records',len(rec))
T=[]
for n,(s,a,b) in rec.items():
    if re.search(r'lambda|unnamed|anonymous|\(at |\bstd::(is_|__is_|integral_constant|bool_constant|enable_if|conditional|remove_|add_|__detail::__variant::__)',n) or len(n)>900: continue
    if not re.match(r'(const )?(std|__gnu_cxx|__cxxabiv1|S\d|__)',n): continue
    if s==1 and not re.search(r'^\s+0 \|\s{3,}',b,flags=re.M): continue
    T.append((n,s,a))
print('nameable',len(T))
src=open(A+'/lay/use.cpp').read(); inc='\n'.join(l for l in src.split('\n') if l.startswith('#include'))+'\nstruct S3 { int i; char c; bool operator==(const S3&) const = default; };\nstruct S1 { char c; bool operator==(const S1&) const = default; };\n#define private public\n'.replace('#define private public\n','')
U=[T[i:i+400] for i in range(0,len(T),400)]
def ask(a):
    who,no,rows=a; L=inc.split('\n'); wh={}; f=A+'/lay/%s%s%d.cpp'%(k,who,no)
    for i,(n,s,al) in enumerate(rows): L.append('static_assert(sizeof(%s) == %d && alignof(%s) == %d, "LAYOUT");'%(n,s,n,al)); wh[len(L)]=n
    open(f,'w').write('\n'.join(L)+'\n')
    if who=='g': c=['g++-16','-std=c++20','-w','-fmax-errors=0','-fsyntax-only',f]
    elif who=='c': c=['clang++-21','-std=c++20','-w','-ferror-limit=0','-fsyntax-only']+(['-stdlib=libc++'] if k=='x' else [])+[f]
    else: c=[A+'/fe.sh','16' if k=='s' else 'x',f]
    p=subprocess.run(c,capture_output=True,text=True); o=p.stdout+p.stderr; r={}
    rx=r'"%s", line (\d+): error([^\n]*)'%re.escape(f) if who=='f' else re.escape(f)+r':(\d+):\d+: error([^\n]*)'
    for m in re.finditer(rx,o):
        l=int(m.group(1))
        if l in wh: r.setdefault(wh[l],[]).append(m.group(2))
    if who=='f' and 'catastrophic' in o: print('CATA',o[-300:])
    os.unlink(f)
    return who,{n:('VALUE' if all('static assertion' in x for x in v) else 'NAME') for n,v in r.items()}
R={'g':{},'c':{},'f':{}}
W=['c','f']+(['g'] if k=='s' else [])
with cf.ThreadPoolExecutor(4) as ex:
    for who,r in ex.map(ask,[(w,i,u) for w in W for i,u in enumerate(U)]): R[who].update(r)
for w in W: print(w,collections.Counter(R[w].values()))
D=[(n,s,a,[w for w in W if R[w].get(n)=='VALUE']) for n,s,a in T if R['c'].get(n)!='NAME' and any(R[w].get(n)=='VALUE' for w in W)]
print('some reader differs from the dump',len(D)); 
open(A+'/lay/%s.differ'%k,'w').write('\n'.join('%s\t%d\t%d\t%s'%x for x in D)+'\n')
for x in D[:60]: print(x[0][:200],x[1:])
