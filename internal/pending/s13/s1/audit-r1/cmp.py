"""cmp.py <mode> <out> <jobs> <seconds>: mutants under the base lint and the f2 lint.  mode reg: files with a list predicate the base lint accepts; mode new: files with a plain site beside a unit or nested blocks."""
import re,sys,random,json,importlib.util,multiprocessing as mp,time
from pathlib import Path
S=Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1')
def load(p,n):
    sp=importlib.util.spec_from_file_location(n,p); m=importlib.util.module_from_spec(sp); sys.modules[n]=m; sp.loader.exec_module(m); return m
sys.path.insert(0,str(S/'f2-wt/scripts'))
NEW=load(S/'f2-wt/scripts/lint_viper.py','lv_f2'); BASE=load(S/'base-wt/scripts/lint_viper.py','lv_base'); sys.modules['lint_viper']=NEW
import os; KZ=int(os.environ.get('KZ','4'))
LM=load(S/'f2-wt/scripts/lint_mutate.py','lm_f2')
NEST=re.compile(r"^\s*if \(\(\(\(\(.+ != null\) && \(perm\(.+\) > none\)\) && .+\) && \(.+ != null\)\) && \(perm\(PL_")
def conj(ls):
    """own classes: each conjunct of each clause that names a list predicate written true / doubled; each line of a fold on demand dropped; two adjacent lines swapped"""
    out=[]; me=LM.methods_of(ls); C=LM.Mutant
    for m in me:
        if not m.has_body: continue
        lists=[n for n in m.rows if 'PL_' in ls[n-1]]
        if not lists: continue
        for n in m.rows:
            l=ls[n-1]; mm=re.match(r"^(\s*(?:requires|ensures) )(.*)$",l)
            if not mm: continue
            leaves=NEW.and_chain(mm.group(2)) or []
            for c in dict.fromkeys(leaves):
                if len(leaves)<2: break
                if l.count(c)>=1:
                    out.append(C('z-conj-true',n,f"{m.name}: {c[:90]}",edits={n:l.replace(c,'true',1)}))
            units=[c for c in leaves if 'acc(PL_' in c]
            for u in units:
                a=re.match(r"acc\(PL_\w+\((.*)\), write\)$",u)
                if a: 
                    live=f"acc(lvloc(block_of({a.group(1)})).lv, write)"
                    out.append(C('z-unit-true',n,f"{m.name}: {u[:90]}",edits={n:l.replace(u,'true').replace(live,'true')}))
                    out.append(C('z-unit-acc-only',n,f"{m.name}: {u[:90]}",edits={n:l.replace(u,'true')}))
                    lk=re.match(r"(loc\(member\((\w[\w$]*), \d+\), 0\))\.v_(\w+)$",a.group(1))
                    if lk:
                        x=l.replace(u,'true').replace(live,'true').replace(f"acc({lk.group(1)}.v_{lk.group(3)})",'true')
                        out.append(C('z-unit-and-vcell',n,f"{m.name}: {u[:80]}",edits={n:x}))
                        out.append(C('z-unit-and-cell',n,f"{m.name}: {u[:80]}",edits={n:x.replace(f"acc({lk.group(1)}.d_{lk.group(3)})",'true')}))
    inb=0
    for i,l in enumerate(ls,1):
        if re.match(r"^\s*(assert|fold|unfold|if|exhale|inhale)\b",l) and 'PL_' in l or '!= block_of(' in l and l.lstrip().startswith('assert'):
            if '{' not in l:
                out.append(C('z-line-drop',i,l.strip()[:90],drops={i}))
                out.append(C('z-line-double',i,l.strip()[:90],double_after=i))
                if i<len(ls) and '{' not in ls[i] and '}' not in ls[i] and ls[i].strip(): out.append(C('z-swap',i,l.strip()[:90],edits={i:ls[i],i+1:l}))
            else: out.append(C('z-head-true',i,l.strip()[:90],edits={i:re.match(r"\s*",l).group(0)+'if (true) {'}))
    return out
def one(a):
    f,mode,cap=a; res=[]; t=Path(f).read_text(); mt=Path(f+'.map').read_text(); ls=t.split('\n')
    B0=BASE._lint_vpr_variants(t,mt,'F','F.map'); b0=len(B0); bare=lambda x: re.sub(r'^F(\.map)?:[0-9]+: ','',x); C0=__import__('collections').Counter(map(bare,B0)); n0=len(NEW._lint_vpr_variants(t,mt,'F','F.map'))
    res.append(['own','',0,b0,n0,''])
    cl=frozenset(c for c in LM.CLASSES if c in ('row-dropped','row-doubled','clause-regrouped','ensures-false','list-unit-dropped') or c.startswith('landing-') or c.startswith('deep-')); ms=[]
    if mode=='reg' and b0: return f,res
    try: ms=LM.generate(ls,cl,'contracts',mt)
    except Exception as e: res.append(['GENFAIL',repr(e)[:200],0,0,0,''])
    ms+=conj(ls); by={}
    for m in ms: by.setdefault(m.cls,[]).append(m)
    R=random.Random('r1'+f)
    for c,x in sorted(by.items()):
        k=cap*KZ if c.startswith('z-') or c.startswith('deep') or c.startswith('list') else cap
        for m in (x if len(x)<=k else R.sample(x,k)):
            a1,b1=LM.apply(ls,mt,m)
            if a1==t and b1==mt: continue
            n=NEW._lint_vpr_variants(a1,b1,'F','F.map')
            if n: res.append([c,m.desc,m.line,-1,len(n),n[0][:160]]); continue
            b=BASE._lint_vpr_variants(a1,b1,'F','F.map'); b=[x for x in b if bare(x) not in C0] if b0 else b; res.append([c,m.desc,m.line,len(b),0,(b or [''])[0][:220]])
    return f,res
if __name__=='__main__':
    mode,out,jobs,secs=sys.argv[1],sys.argv[2],int(sys.argv[3]),int(sys.argv[4]); V=Path(sys.argv[5]); fs=[]
    for p in sorted(V.rglob('*.c23.vpr')):
        t=p.read_text()
        if 'predicate PL_' not in t or len(t)>400000: continue
        nested=any(NEST.match(l) for l in t.split('\n')); two=False
        for l in t.split('\n'):
            if l.startswith('  requires') or l.startswith('  ensures'):
                r={m.group(1) for m in re.finditer(r"acc\(loc\(block_of\((\w[\w$]*)\), \(-1\)\)\.tok\)",l)}; 
                if len(r)>1 and 'acc(PL_' in l: two=True
        if (mode=='reg' and not nested) or (mode=='new' and (nested or two)): fs.append((len(t),two,str(p)))
    random.Random(5).shuffle(fs); fs.sort(key=lambda x:(not x[1],)) 
    print(len(fs),'files',sum(x[1] for x in fs),'with two sites',flush=True); t0=time.time(); g=open(out,'w'); n=0
    with mp.get_context('fork').Pool(jobs,maxtasksperchild=8) as p:
        for f,r in p.imap_unordered(one,[(x[2],mode,2) for x in fs]):
            n+=1
            for x in r: g.write(json.dumps([Path(f).name]+x)+'\n')
            g.flush()
            if time.time()-t0>secs: p.terminate(); break
    print(n,'files done',int(time.time()-t0),'s')
