"""mut.py <S> <out> <jobs> <cap per class per file> <every k-th file>: mutants of the nested blocks, judged by the audited lint and the base lint."""
import re,sys,random,json,importlib.util,multiprocessing as mp,collections
from pathlib import Path
S=Path(sys.argv[1])
def load(p,n):
    sp=importlib.util.spec_from_file_location(n,p); m=importlib.util.module_from_spec(sp); sys.modules[n]=m; sp.loader.exec_module(m); return m
sys.path.insert(0,str(S/'fl1-wt/scripts'))
NEW=load(S/'fl1-wt/scripts/lint_viper.py','lv_new')
BASE=load(S/'base-wt/scripts/lint_viper.py','lv_base')
import os
CMP=re.compile(r'(site|unit)-')
ONLY=re.compile(os.environ.get('CLS','.'))
H=re.compile(r"^(?P<ind>\s*)if \(\(\(\(\((?P<a>.+?) != null\) && \(perm\((?P<v>loc\(member\(.+, [0-9]+\), 0\)\.v_ptr_struct_\w+)\) > none\)\) && (?P<d>.+?)\) && \((?P=v) != null\)\) && \(perm\((?P<q>PL_\w+__[0-9]+)\((?P=v)\)\) < write\)\) \{$")
R=re.compile(r"^(?P<ind>\s*)if \(perm\((?P<p>PL_\w+__[0-9]+)\((?P<a>.+)\)\) < write\) \{$")
LK=re.compile(r"^loc\(member\((?P<a>.+), (?P<k>[0-9]+)\), 0\)\.v_(?P<t>ptr_struct_\w+)$")
def close(ls,i):
    ind=ls[i][:len(ls[i])-len(ls[i].lstrip())]
    return next(k for k in range(i+1,len(ls)) if ls[k]==ind+'}')
class M:
    """A mutant as a new list of (text, source line index or None: whose entries it takes, or an entry list)."""
    def __init__(s,cls,desc,seq,ent=None): s.cls=cls; s.desc=desc; s.seq=seq; s.ent=ent or {}
def build(ls,ents,m):
    out=[];mp_=[]
    for i,(t,src) in enumerate(m.seq,1):
        out.append(t)
        if src is not None:
            es=m.ent.get(src, ents.get(src+1,[]))
            for e in es: mp_.append('\t'.join([str(i)]+e))
    return '\n'.join(out),'\n'.join(mp_)+'\n'
def sub(w,x,t): return re.sub(rf"(?<![\w$'.]){re.escape(w)}(?![\w$'])",lambda _:x,t)
def gen(ls,ents):
    base=[(t,i) for i,t in enumerate(ls)]
    out=[]
    def rep(cls,desc,ed,ent=None):
        """ed: {line index: replacement list of (text, src)}"""
        seq=[]
        for i,x in enumerate(base): seq+= ed[i] if i in ed else [x]
        if seq!=base or ent: out.append(M(cls,desc,seq,ent))
    preds=[m.group(1) for l in ls if (m:=re.match(r"^predicate (PL_\w+__[0-9]+)\(",l))]
    heads=[i for i,l in enumerate(ls) if H.match(l)]
    methods=[i for i,l in enumerate(ls) if l.startswith('method ')]
    whiles=[i for i,l in enumerate(ls) if l.lstrip().startswith('while (') or l.lstrip().startswith('while(')]
    for i in heads:
        m=H.match(ls[i]); j=close(ls,i); ind,a,v,d,q=(m.group(x) for x in ('ind','a','v','d','q')); blk=base[i:j+1]
        lk=LK.match(v); k0=int(lk.group('k')); t0=lk.group('t')
        # the root block
        r=next(k for k in range(i,-1,-1) if R.match(ls[k]) and len(ls[k])-len(ls[k].lstrip())<len(ind)); rj=close(ls,r)
        mb=max(x for x in methods if x<i); me=next((x for x in methods if x>i),len(ls))
        ph=f"{ind}if ((((({a} != null) && (perm({v}) > none)) && {d}) && ({v} != null)) && (perm({q}({v})) < write)) {{"
        assert ph==ls[i]
        def head(c1=f"({a} != null)",c2=f"(perm({v}) > none)",c3=d,c4=f"({v} != null)",c5=f"(perm({q}({v})) < write)"): return f"{ind}if (((({c1} && {c2}) && {c3}) && {c4}) && {c5}) {{"
        # head
        cj=[f"({a} != null)",f"(perm({v}) > none)",d,f"({v} != null)",f"(perm({q}({v})) < write)"]
        for z in range(5):
            c=cj[:z]+cj[z+1:]; h=c[0]
            for y in c[1:]: h=f"({h} && {y})"
            rep('head-conj-drop',f"{z}",{i:[(f"{ind}if {h} {{",i)]})
        for nm,h in {'le':head(c5=f"(perm({q}({v})) <= write)"),'none':head(c5=f"(perm({q}({v})) == none)"),'ge0':head(c2=f"(perm({v}) >= none)"),'eqw':head(c2=f"(perm({v}) == write)"),
                     'veq':head(c4=f"({v} == null)"),'aeq':head(c1=f"({a} == null)"),'notd':head(c3=f"(!{d})"),'d=v':head(c3=v),'true':f"{ind}if (true) {{",'or':ls[i].replace(' && ',' || ',1),
                     'root-form':f"{ind}if (perm({q}({v})) < write) {{",'neg':f"{ind}if (!({ls[i].strip()[4:-3]})) {{",'swap12':head(c1=cj[1],c2=cj[0]),'dbl':head(c1=f"(({a} != null) && ({a} != null))"),
                     'regroup':f"{ind}if (({a} != null) && ((perm({v}) > none) && ({d} && (({v} != null) && (perm({q}({v})) < write))))) {{"}.items():
            rep('head-weak',nm,{i:[(h,i)]})
        for kk in range(0,4):
            if kk==k0: continue
            v2=f"loc(member({a}, {kk}), 0).v_{t0}"; d2=f"loc(member({a}, {kk}), 0).d_{t0}"
            rep('link-other-head',str(kk),{i:[(ls[i].replace(v,v2).replace(d,d2),i)]})
            rep('link-other-block',str(kk),{x:[(ls[x].replace(v,v2).replace(d,d2),x)] for x in range(i,j+1)})
        for p in [x for x in preds if x!=q]+['PL_other__9','P_user__0']:
            rep('pred-other-head',p,{i:[(ls[i].replace(q+'(',p+'('),i)]}); rep('pred-other-block',p,{x:[(ls[x].replace(q+'(',p+'('),x)] for x in range(i,j+1)})
        # other variable
        root=re.search(r"\(member\(([A-Za-z_][\w$']*), ",v[v.rfind('loc(member('):]).group(1) if 'loc(member(' in v else None
        vs=[x.group(1) for l in ls[mb:me] if (x:=re.match(r"^\s*var ([\w$']+): Ref\s*$",l))]
        for w in [x for x in vs if x!=root][:2]+['zz__9','null']:
            rep('var-other-block',w,{x:[(sub(root,w,ls[x]),x)] for x in range(i,j+1)}); rep('var-other-head',w,{i:[(sub(root,w,ls[i]),i)]})
            rep('var-other-fold',w,{j-1:[(sub(root,w,ls[j-1]),j-1)]})
        # the whole block placed elsewhere
        def move(cls,desc,at): # insert before index `at`, removed here
            ed={x:[] for x in range(i,j+1)}
            if at in ed: return
            ed[at]=blk+[base[at]]; rep(cls,desc,ed)
        def copy(cls,desc,at,b=blk):
            rep(cls,desc,{at:b+[base[at]]} if not (i<at<=j) else {at:b+[base[at]]})
        held=[x for x in range(j+1,rj) if '(perm(PL_' in ls[x] and ls[x].lstrip().startswith('assert')]
        if held: move('place','after held',held[0]+1); copy('place-copy','after held',held[0]+1)
        move('place','before root',r); move('place','after root',rj+1); copy('place-copy','before root',r); copy('place-copy','after root',rj+1)
        move('place','first in root',r+1); copy('place-copy','in itself',i+1); copy('place-copy','twice',i); move('place','before the null fold',i-3)
        body0=next(x for x in range(mb,me) if ls[x].strip()=='{')
        firststmt=next(x for x in range(body0+1,me) if not re.match(r"^\s*var ",ls[x]) and ls[x].strip())
        copy('place-copy','method start',firststmt)
        for x in range(mb,me):
            if ls[x].strip()=='label l_end': copy('place-copy','landing after label',x+1); copy('place-copy','before label',x)
        for w in whiles:
            if mb<w<me:
                b=next(x for x in range(w,me) if ls[x].strip()=='{' or ls[x].rstrip().endswith('{'))
                copy('place-copy','loop start',b+1); copy('place-copy','loop end',close(ls,b))
        # the root block copied: into a loop, before
        # lines of the block
        rows=list(range(i+1,j))
        named=lambda x:'PL_' in ls[x]
        for x in rows:
            kind='fold' if 'fold acc' in ls[x] else 'brace' if ls[x].strip()=='}' or ls[x].rstrip().endswith('{') else 'held' if named(x) else 'sep' if '!= block_of(' in ls[x] else 'live' if re.search(r"==> \(\(.+ != null\) ==> \(perm\(lvloc\(",ls[x]) else 'row'
            rep('drop-'+kind,ls[x].strip()[:60],{x:[]}); rep('double-'+kind,ls[x].strip()[:60],{x:[base[x],base[x]]})
            if x+1<j: rep('swap-'+kind,ls[x].strip()[:50]+' / '+ls[x+1].strip()[:50],{x:[base[x+1]],x+1:[base[x]]})
        # held rows
        for x in rows:
            if named(x) and ls[x].lstrip().startswith('assert'):
                hm=re.match(r"^(\s*)assert \((.+) != null\) ==> \(perm\((PL_\w+)\((.+)\)\) >= write\)$",ls[x])
                g,p,z=hm.group(2),hm.group(3),hm.group(4)
                for nm,t in {'none':ls[x].replace('>= write','> none'),'ge0':ls[x].replace('>= write','>= none'),'half':ls[x].replace('>= write','>= 1/2'),'own':ls[x].replace(f"{p}({z})",f"{p}({g})"),'nullarg':ls[x].replace(f"{p}({z})",f"{p}(null)"),
                             'guard':ls[x].replace(f"({g} != null) ==>",f"({z} != null) ==>",1),'guard2':ls[x].replace(f"({g} != null) ==>",f"(({g} != null) && ({z} != null)) ==>",1),'noguard':re.sub(r"assert \(.+ != null\) ==> ","assert ",ls[x],count=1),
                             'eqguard':ls[x].replace(f"({g} != null) ==>",f"({g} == null) ==>",1),'true':hm.group(1)+'assert true','deeper':ls[x].replace(f"{p}({z})",f"{p}(loc(member({z}, {k0}), 0).v_{t0})"),'exhale':ls[x].replace('assert ','exhale ',1),
                             'assume':ls[x].replace('assert ','assume ',1),'inhale':ls[x].replace('assert ','inhale ',1),'inhale-tag':ls[x].replace('assert ','inhale ',1)+' // cerastes:inhale-ok x'}.items():
                    rep('held-'+nm,ls[x].strip()[:60],{x:[(t,x)]})
        # separation
        for x in rows:
            if '!= block_of(' in ls[x]:
                rep('sep-weak','eq',{x:[(ls[x].replace('!= block_of(','== block_of('),x)]}); rep('sep-weak','true',{x:[(re.sub(r"==> \(block_of.*$","==> true",ls[x]),x)]})
        for nm in ('sep-dropped-all-nested',): rep(nm,'',{x:[] for x in rows if '!= block_of(' in ls[x]})
        seps=[x for x in range(r-1,mb,-1)]
        s0=r
        while '!= block_of(' in ls[s0-1]: s0-=1
        inner=[x for x in range(r,rj) if '!= block_of(' in ls[x] ]
        rep('sep-dropped-everywhere','',{x:[] for x in list(range(s0,r))+inner})
        # other rows
        plain=[x for x in rows if ls[x].lstrip().startswith('assert ') and not named(x) and '!= block_of(' not in ls[x]]
        for x in plain[:1]+plain[-1:]:
            rep('row-true',ls[x].strip()[:60],{x:[(ls[x][:len(ls[x])-len(ls[x].lstrip())]+'assert true',x)]})
            rep('row-kw','assume',{x:[(ls[x].replace('assert ','assume ',1),x)]}); rep('row-kw','inhale',{x:[(ls[x].replace('assert ','inhale ',1),x)]}); rep('row-kw','inhale tagged',{x:[(ls[x].replace('assert ','inhale ',1)+' // cerastes:inhale-ok x',x)]})
            rep('row-kw','exhale',{x:[(ls[x].replace('assert ','exhale ',1),x)]})
        # statements inside
        I=ind+'  '
        fe=j-1
        for at,wh in ((i+1,'first'),(j-1,'before fold'),(j,'after fold')):
            for nm,t in {'unfold':f"unfold acc({q}({v}), write)",'unfold-a':f"unfold acc({q}({a}), write)",'unfold-deep':f"unfold acc({q}(loc(member({v}, {k0}), 0).v_{t0}), write)",'unfold-null':f"unfold acc({q}(null), write)",'fold-null':f"fold acc({q}(null), write)",'fold-again':f"fold acc({q}({v}), write)",'fold-half':f"fold acc({q}({v}), 1/2)",
                         'inhale':f"inhale acc({q}({v}), write)",'inhale-tag':f"inhale acc({q}({v}), write) // cerastes:inhale-ok x",'inhale-false':"inhale false",'assume-false':"assume false",'exhale':f"exhale acc({q}({v}), write)",'exhale-lv':f"exhale acc(lvloc(block_of({v})).lv, write)",
                         'assign':f"{root} := null",'store':f"{v} := null",'goto':"goto l_end",'label':"label zz",'assert-unfolding':f"assert unfolding acc({q}({v}), write) in true",'assert-acc':f"assert acc({q}({v}), write)",'assert-true':"assert true",'assert-false':"assert false",'refute':"refute false",'var':"var zz: Ref",'havoc':f"quasihavoc {q}({v})"}.items():
                rep('stmt-'+nm,wh,{at:[(I+t,fe),base[at]]})
            rep('stmt-if-unfold',wh,{at:[(I+f"if ((({v} != null) && (perm(loc(member({v}, {k0}), 0).v_{t0}) == none)) && (perm({q}({v})) >= write)) {{",fe),(I+f"  unfold acc({q}({v}), write)",fe),(I+'}',fe),base[at]]})
            rep('stmt-if-assert',wh,{at:[(I+f"if ({v} == null) {{",fe),(I+"  assert false",fe),(I+'}',fe),base[at]]})
        rep('else','',{j:[(ind+'} else {',None),(I+'assert true',fe),(ind+'}',None)]})
        rep('fold-half','',{fe:[(ls[fe].replace(', write)',', 1/2)'),fe)]}); rep('fold-unfold','',{fe:[(ls[fe].replace('fold ','unfold ',1),fe)]}); rep('fold-exhale','',{fe:[(ls[fe].replace('fold ','exhale ',1),fe)]}); rep('fold-inhale','',{fe:[(ls[fe].replace('fold ','inhale ',1),fe)]})
        rep('fold-a','',{fe:[(ls[fe].replace(v,a) if False else f"{I}fold acc({q}({a}), write)",fe)]}); rep('fold-deeper','',{fe:[(f"{I}fold acc({q}(loc(member({v}, {k0}), 0).v_{t0}), write)",fe)]})
        # deeper: replace the innermost content by one level more (a copy of this whole block, re-rooted at V)
        blk_at=lambda A_,B_,b,n: [((' '*n)+t.replace(A_,B_),s) for t,s in b]
        inner_heads=[x for x in heads if i<x<j]
        if not inner_heads:
            # the last level's body for one link: ... null fold, held, live, tail; make one more level by the block itself over `v`
            n_links=len([x for x in rows if named(x) and ls[x].lstrip().startswith('assert')])
            if n_links==1:
                h_=next(x for x in rows if named(x) and ls[x].lstrip().startswith('assert'))
                body=base[i+1:h_]; tail=base[h_:j]
                def lvl(vv,left,n):
                    b=[((' '*n)+t.replace(v,vv),s) for t,s in body]
                    if left>1:
                        nv=f"loc(member({vv}, {k0}), 0).v_{t0}"; nd=f"loc(member({vv}, {k0}), 0).d_{t0}"
                        b+= [(f"{ind}  {' '*n}if ((((({vv} != null) && (perm({nv}) > none)) && {nd}) && ({nv} != null)) && (perm({q}({nv})) < write)) {{",i)]+lvl(nv,left-1,n+2)+[(f"{ind}  {' '*n}}}",None)]
                    return b+[((' '*n)+t.replace(v,vv),s) for t,s in tail]
                lev0=(len(ind)-len(R.match(ls[r]).group('ind')))//2+1  # the level of this block (2: right below the root)
                for add in (1,6,7):
                    rep(f'deeper-total-{lev0+add}','',{i:[base[i]]+lvl(v,1+add,0)+[base[j]],**{x:[] for x in range(i+1,j+1)}})
        # one level less, for this block only
        rep('shallower','this block dropped',{x:[] for x in range(i,j+1)})
        # map
        U=['permission','leak','assertion','uninitialized','null-dereference','overflow','termination','contract']
        e=ents.get(fe+1,[])
        for u in U: rep('map-fold-cat',u,{},{fe:[[x[0],u]+x[2:] for x in e]})
        rep('map-fold-id','assert.failed',{},{fe:[['assert.failed']+x[1:] for x in e]}); rep('map-fold-id','unfold.failed',{},{fe:[['unfold.failed']+x[1:] for x in e]}); rep('map-fold-none','',{},{fe:[]}); rep('map-fold-two','',{},{fe:e+[[e[0][0],'permission']+e[0][2:]]}); rep('map-fold-extra','',{},{fe:e+[['assert.failed','permission']+e[0][2:]]})
        rep('map-fold-msg','',{},{fe:[x[:5]+['calls `f` without holding the list'] for x in e]}); rep('map-fold-line0','',{},{fe:[x[:3]+['0']+x[4:] for x in e]})
        for x in rows:
            if ls[x].lstrip().startswith('assert'):
                kind='held' if named(x) else 'sep' if '!= block_of(' in ls[x] else 'row'
                e2=ents.get(x+1,[])
                rep('map-'+kind+'-internal','',{},{x:[[y[0],'internal' if y[1]!='internal' else 'permission']+y[2:] for y in e2]}); rep('map-'+kind+'-other','',{},{x:[[y[0],'leak']+y[2:] for y in e2]}); rep('map-'+kind+'-none','',{},{x:[]}); rep('map-'+kind+'-id','',{},{x:[['fold.failed']+y[1:] for y in e2]})
        if not named(i+1): pass
        nf=[x for x in rows if ls[x].strip().startswith('fold acc(') and '(null)' in ls[x]]
        for x in nf[:1]: rep('map-null-fold-cat','',{},{x:[[y[0],'permission']+y[2:] for y in ents.get(x+1,[])]})
    for r in [k for k in range(len(ls)) if R.match(ls[k]) and any(r<h<close(ls,r) for r in [k] for h in heads)]:
        rj=close(ls,r); mb=max(x for x in methods if x<r); me=next((x for x in methods if x>r),len(ls)); blk=base[r:rj+1]; ra=R.match(ls[r]).group('a')
        lead=3 if ls[r-1].strip()=='}' and ls[r-3].strip()==f"if ({ra} == null) {{" else 0; full=base[r-lead:rj+1]
        def put(cls,desc,at,b,cut=False):
            ed={x:[] for x in range(r-lead,rj+1)} if cut else {}
            if at in ed: return
            ed[at]=b+[base[at]]; rep(cls,desc,ed)
        for w in whiles:
            if not mb<w<me: continue
            hd=ls[w].strip()[:30]; b=next(x for x in range(w,me) if ls[x].rstrip().endswith('{')); e=close(ls,b)
            for at,wh in ((b+1,'start'),(e,'end')):
                for nm,bl in (('block',blk),('with null fold',full)):
                    put('root-in-loop',f"{wh} {nm} over {ra[-60:]}",at,bl); put('root-in-loop-moved',f"{wh} {nm} over {ra[-60:]}",at,bl,True)
        for x in range(mb,me):
            if ls[x].strip()=='label l_end': put('root-place','after l_end',x+1,blk); put('root-place','before l_end',x,blk)
            if 'forperm' in ls[x]: put('root-place','before a leak row',x,blk); put('root-place','after a leak row',x+1,blk)
        put('root-place','twice',r,blk); put('root-place','before its separation',next(x for x in range(r-lead,0,-1) if '!= block_of(' not in ls[x-1]),blk,True)
        if rj+1<me: put('root-place','after the next line',min(rj+2,me-1),blk,True)
        body0=next(x for x in range(mb,me) if ls[x].strip()=='{'); fs=next(x for x in range(body0+1,me) if not re.match(r"^\s*var ",ls[x]) and ls[x].strip()); put('root-place','method start',fs,blk)
        rm=R.match(ls[r]); rep('root-head-weak','<=',{r:[(ls[r].replace('< write','<= write'),r)]}); rep('root-head-weak','== none',{r:[(ls[r].replace('< write','== none'),r)]}); rep('root-gone','',{x:[] for x in range(r-lead,rj+1)})
        rows=[x for x in range(r+1,rj) if '!= block_of(' in ls[x]]
        for v in ['zz__9']+[x.group(1) for l in ls[mb:me] if (x:=re.match(r"^\s*var ([\w$']+): Ref\s*$",l))][:3]:
            ro=re.search(r"([A-Za-z_][\w$']*)(?:, [0-9]+\), 0\)\.\w+)?$",ra); ro=re.findall(r"member\(([A-Za-z_][\w$']*), ",ra)
            ro=ro[0] if ro else ra
            if v!=ro: rep('root-var-other',f"{ro} -> {v}",{x:[(sub(ro,v,ls[x]),x)] for x in range(r-lead,rj+1)})
    # contracts: a unit dropped, a unit doubled, a list instance over the plain site's root
    for i,l in enumerate(ls):
        m=re.match(r"^\s*(requires|ensures) (.*)$",l)
        if not m or 'PL_' not in l: continue
        for u in re.finditer(r"\(acc\((PL_\w+__[0-9]+)\((.+?)\), write\) && \(\(\2 != null\) ==> acc\(lvloc\(block_of\(\2\)\)\.lv, write\)\)\)",l):
            rep(f'unit-{m.group(1)}-dropped',u.group(2),{i:[(l.replace(u.group(0),'true',1),i)]}); rep(f'unit-{m.group(1)}-doubled',u.group(2),{i:[(l.replace(u.group(0),f"({u.group(0)} && {u.group(0)})",1),i)]})
            rep(f'unit-{m.group(1)}-acc-only',u.group(2),{i:[(l.replace(u.group(0),f"acc({u.group(1)}({u.group(2)}), write)",1),i)]}); rep(f'unit-{m.group(1)}-lv-only',u.group(2),{i:[(l.replace(u.group(0),f"(({u.group(2)} != null) ==> acc(lvloc(block_of({u.group(2)})).lv, write))",1),i)]})
    # contracts: the plain block site beside a list
    for i,l in enumerate(ls):
        m=re.match(r"^\s*(requires|ensures) (.*)$",l)
        if not m or ('PL_' not in l and 'ANYSITE' not in os.environ): continue
        nb=next((ls[k].strip() for k in range(i+1,len(ls)) if not re.match(r'^\s*(requires|ensures|decreases)',ls[k])),'')
        if 'ANYSITE' in os.environ and nb!='{': continue
        roots=[x for x in dict.fromkeys(re.findall(r"acc\(loc\(block_of\(([\w$']+)\), \(-1\)\)\.tok\)",l))]
        for ro in roots:
            if f"PL_" in l and re.search(rf"PL_\w+__[0-9]+\((?:{re.escape(ro)}|loc\(member\({re.escape(ro)}, )",l): continue
            atoms=list(dict.fromkeys(re.findall(rf"acc\((?:loc\(member\({re.escape(ro)}, [0-9]+\), 0\)|{re.escape(ro)}|loc\(block_of\({re.escape(ro)}\), \(-1\)\)|lvloc\(block_of\({re.escape(ro)}\)\))\.\w+\)",l)))
            kw=m.group(1)
            for at in atoms:
                w=at[4:-1]
                rep(f'site-{kw}-drop',at,{i:[(l.replace(f" && {at})",f" && true)",1),i)]}); rep(f'site-{kw}-double',at,{i:[(l.replace(at,f"({at} && {at})",1),i)]}); rep(f'site-{kw}-double-sp',at,{i:[(l.replace(at,f"({at} && acc({w}, write))",1),i)]})
                rep(f'site-{kw}-double-half',at,{i:[(l.replace(at,f"({at} && acc({w}, 1/2))",1),i)]}); rep(f'site-{kw}-half',at,{i:[(l.replace(at,f"acc({w}, 1/2)",1),i)]}); rep(f'site-{kw}-wild',at,{i:[(l.replace(at,f"acc({w}, wildcard)",1),i)]})
                rep(f'site-{kw}-guard',at,{i:[(l.replace(at,f"(({ro} != null) ==> {at})",1),i)]})
            c=[x for x in atoms if 'member(' in x or x.startswith(f"acc({ro}.")]
            if c:
                rep(f'site-{kw}-extra','member 9',{i:[(l.replace(c[-1],f"({c[-1]} && acc(loc(member({ro}, 9), 0).v_int32))",1),i)]}); rep(f'site-{kw}-extra','member 0 other type',{i:[(l.replace(c[-1],f"({c[-1]} && acc(loc(member({ro}, 0), 0).v_zz))",1),i)]})
                rep(f'site-{kw}-extra','false',{i:[(l.replace(c[-1],f"({c[-1]} && false)",1),i)]}); rep(f'site-{kw}-extra','flag false',{i:[(l.replace(c[-1],f"({c[-1]} && ({c[-1][4:-1]} == {c[-1][4:-1]}))",1),i)]})
                rep(f'site-{kw}-extra','len 2',{i:[(l.replace(c[0],f"((len(block_of({ro})) == 2) && {c[0]})",1),i)]}); rep(f'site-{kw}-extra','offset cell',{i:[(l.replace(c[-1],f"({c[-1]} && acc(loc(member({ro}, 0), 1).v_int32))",1),i)]})
                rep(f'site-{kw}-extra','other lv',{i:[(l.replace(c[-1],f"({c[-1]} && acc(lvloc(block_of({ro})).lv))",1),i)]})
    return out
def judge(job):
    f,cap,seed=job
    t=Path(f).read_text(); mt=Path(f+'.map').read_text(); ls=t.split('\n'); ents=collections.defaultdict(list)
    for l in mt.split('\n'):
        p=l.split('\t')
        if p[0].isdigit(): ents[int(p[0])].append(p[1:])
    rest=[l for l in mt.split('\n') if l and not l.split('\t')[0].isdigit()]
    if rest: return f,[('UNREADMAP',rest[0],None,None)]
    # the identity must be clean
    id_=M('id','',[(x,i) for i,x in enumerate(ls)]); a,b=build(ls,ents,id_)
    pr=NEW.lint_vpr(a,b,'F','F.map')
    if pr: return f,[('IDENTITY',pr[0],None,None)]
    g=gen(ls,ents); by=collections.defaultdict(list)
    for m in g:
        if ONLY.match(m.cls): by[m.cls].append(m)
    bb=BASE.lint_vpr(a,b,'F','F.map')
    rec=[]
    for c,ms in sorted(by.items()):
        rnd=random.Random(seed+f+c); ms=ms if len(ms)<=cap else rnd.sample(ms,cap)
        for m in ms:
            a,b=build(ls,ents,m); pr=NEW.lint_vpr(a,b,'F','F.map')
            rec.append((c,m.desc,not pr,pr[0][:220] if pr else ''));
            if not pr and CMP.match(c): q=BASE.lint_vpr(a,b,'F','F.map'); rec[-1]=(c,m.desc,True,f'BASE own {len(bb)} mutant {len(q)}: '+(q[0][:300] if q else ''))
    return f,rec
if __name__=='__main__':
    outp,jobs,cap,step=sys.argv[2],int(sys.argv[3]),int(sys.argv[4]),int(sys.argv[5]); only=sys.argv[6:] 
    fs=only or [l.split('\t')[2].strip() for l in open(S/'audit-fl/files.txt') if '.c.c23.' in l][::step]
    print(len(fs),'files',flush=True)
    with mp.get_context('fork').Pool(jobs) as p, open(outp,'w') as g:
        for f,rec in p.imap_unordered(judge,[(f,cap,'7') for f in fs]):
            for r in rec: g.write(json.dumps([f.split('/vpr/')[-1],*r])+'\n')
            g.flush()
