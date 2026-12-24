import sys,re,os,multiprocessing as mp
A="/tmp/claude-1000/s/322064495391/scratchpad/b1r"; sys.path.insert(0,A+"/lt/scripts"); sys.dont_write_bytecode=True
import lint_viper as L
def shift(mt,edits,n0):
    # edits: list of (newlines) as list of (orig line or None)
    m={}
    for i,o in enumerate(edits,1):
        if o is not None: m.setdefault(o,[]).append(i)
    out=[]
    for e in mt.split("\n"):
        if not e.strip(): continue
        f=e.split("\t"); k=int(f[0])
        for i in m.get(k,[]): out.append((i,"\t".join([str(i)]+f[1:])))
    out.sort(key=lambda x:x[0]); return "\n".join(x[1] for x in out)+"\n"
class F:
    def __init__(s,name,x,pred,kv,kd,kl):
        s.name=name; s.p=f"{A}/base3/{name}.vpr"; s.t=open(s.p).read().split("\n"); s.m=open(s.p+".map").read()
        s.x=x; s.P=pred; s.kv=kv; s.kd=kd; s.kl=kl
        fs="v_ptr_struct_0_node" if pred.startswith("P_nodes") else "v_ptr_struct_1_box"
        s.f=fs; s.d="d"+fs[1:]; s.c=f"{x}.{fs}"; s.g=f"({kv} > none) ? {s.c} : null"
        u=next(i for i,l in enumerate(s.t,1) if l.strip().startswith("invariant ") and f"acc({pred}({s.c}), write)" in l)
        s.u=u; s.head=max(i for i in range(1,u) if s.t[i-1].strip().startswith("while ("))
        s.open=next(i for i in range(u,len(s.t)) if s.t[i-1].strip()=="{")
        ind=len(s.t[s.head-1])-len(s.t[s.head-1].lstrip())
        s.close=next(i for i in range(s.open+1,len(s.t)) if s.t[i-1]==" "*ind+"}")
    def rows(s,end):
        r=[]; i=end-1
        while s.t[i-1].strip().startswith("assert "): r.append(i); i-=1
        return r[::-1]
muts=[]
def mk(f,label,ops):
    """ops: ('sub',line,new) ('drop',line) ('ins',before_line,text,maplike) ('mv',line,before_line)"""
    order=[(i,l) for i,l in enumerate(f.t,1)]
    m=f.m
    cat={}
    for op in ops:
        if op[0]=='sub': order=[(o,op[2]) if o==op[1] else (o,l) for o,l in order]
        elif op[0]=='drop': order=[(o,l) for o,l in order if o!=op[1]]
        elif op[0]=='mv':
            it=next(z for z in order if z[0]==op[1]); order.remove(it); k=next(i for i,z in enumerate(order) if z[0]==op[2]); order.insert(k,it)
        elif op[0]=='ins':
            k=next(i for i,z in enumerate(order) if z[0]==op[1]); order.insert(k,(op[3] if len(op)>3 else None,op[2]))
        elif op[0]=='cat': cat[op[1]]=op[2]
    if cat:
        ls=[]
        for e in m.split("\n"):
            if e.strip():
                q=e.split("\t")
                if int(q[0]) in cat: q[2]=cat[int(q[0])]
                e="\t".join(q)
            ls.append(e)
        m="\n".join(ls)
    text="\n".join(l for _,l in order); mt=shift(m,[o for o,_ in order],0)
    muts.append((f.name.replace("pred_addr_loop_",""),label,text,mt))
def gen(f):
    c=re.escape(f.c); T=f.t
    ind=lambda n:T[n-1][:len(T[n-1])-len(T[n-1].lstrip())]
    # another Ref-valued thing
    refs=[m.group(1) for l in T for m in [re.match(r"\s*var (v_\w+|t__\d+): Ref$",l)] if m]
    meth=max(i for i in range(1,f.head) if T[i-1].startswith("method "))
    mend=next((i for i in range(f.close,len(T)) if T[i-1]=="}"),len(T))
    refs=[m.group(1) for l in T[meth-1:mend] for m in [re.match(r"\s*var (v_\w+|t__\d+|vs_\w+): Ref$",l)] if m and m.group(1)!=f.x]
    holder=next((m.group(1) for l in T[f.head:f.open] for m in [re.search(r"invariant .*acc\("+f.P+r"\((v_\w+)\), write\)",l)] if m),None)
    tmp=refs[0]
    for where,end in (("head",f.head),("back",f.close)):
        rows=f.rows(end); R=lambda p:[n for n in rows if re.fullmatch(p,T[n-1].strip())]
        frame=R(rf"assert perm\({c}\) > none"); assert len(frame)==1,(f.name,where,frame)
        fr=frame[0]
        seps=R(rf"assert \(.+ != null\) ==> \(lvloc\(block_of\(.+\)\) != lvloc\(block_of\({re.escape(f.x)}\)\)\)")
        held=R(rf"assert perm\({f.P}\(.+\)\) >= write")+R(rf"assert \(\(.+ != .+\) \|\| .+ \(2 \* write\) : write\)\)")
        liv=R(rf"assert .*perm\(lvloc\(block_of\(.+\)\)\.lv\) == write\)?")
        leak=R(r"assert forperm .*")+R(rf"assert perm\({f.P}\(.+\)\) <= .+")
        mk(f,f"{where}: framing row dropped",[('drop',fr)])
        for q,s in enumerate(seps): mk(f,f"{where}: framing after sep row {q}",[('mv',fr,s+1)])
        mk(f,f"{where}: framing after held rows",[('mv',fr,held[-1]+1)])
        mk(f,f"{where}: framing last of run",[('mv',fr,end)])
        for new in (f"assert perm({f.x}.{f.d}) > none",f"assert perm({f.c}) >= none",f"assert {f.kv} > none",f"assert false ==> (perm({f.c}) > none)",f"assert perm(lvloc(block_of({f.x})).lv) > none",f"assert (perm({f.c}) > none) || true",f"assert perm({tmp}.{f.f}) > none"):
            mk(f,f"{where}: framing -> {new}",[('sub',fr,ind(fr)+new)])
        mk(f,f"{where}: framing category internal",[('cat',fr,'internal')])
        mk(f,f"{where}: framing category lifetime",[('cat',fr,'lifetime')])
        for q,s in enumerate(seps):
            l=T[s-1]; mk(f,f"{where}: sep {q} dropped",[('drop',s)])
            v=re.match(r"\s*assert \((.+?) != null\) ==>",l).group(1)
            for new in (f"assert ({v} != null) ==> (lvloc(block_of({v})) != lvloc(block_of({tmp})))",f"assert ({v} != null) ==> (block_of({v}) != block_of({f.x}))",f"assert ({v} != null) ==> ((lvloc(block_of({v})) != lvloc(block_of({f.x}))) || true)",f"assert (({v} != null) && false) ==> (lvloc(block_of({v})) != lvloc(block_of({f.x})))",f"assert ({tmp} != null) ==> (lvloc(block_of({tmp})) != lvloc(block_of({f.x})))",f"assert ({v} != null) ==> (lvloc(block_of({v})) != lvloc(block_of({f.c})))",f"assert ({f.g} != null) ==> (lvloc(block_of({f.g})) != lvloc(block_of({f.x})))",f"assert (({f.g}) != null) ==> (lvloc(block_of({f.g})) != lvloc(block_of({f.x})))"):
                mk(f,f"{where}: sep {q} -> {new[:110]}",[('sub',s,ind(s)+new)])
            mk(f,f"{where}: sep {q} category internal",[('cat',s,'internal')])
            mk(f,f"{where}: sep {q} after held",[('mv',s,held[-1]+1)])
            mk(f,f"{where}: sep {q} last of run",[('mv',s,end)])
            mk(f,f"{where}: sep {q} commented",[('sub',s,ind(s)+"// "+l.strip())])
        if len(seps)>1:
            mk(f,f"{where}: sep twice for first, none for second",[('sub',seps[1],T[seps[0]-1])]); mk(f,f"{where}: sep twice for second, none for first",[('sub',seps[0],T[seps[1]-1])])
            mk(f,f"{where}: seps exchanged",[('mv',seps[1],seps[0])])
        for q,h in enumerate(held):
            mk(f,f"{where}: held {q} dropped",[('drop',h)]); l=T[h-1]
            mk(f,f"{where}: held {q} -> > none",[('sub',h,re.sub(r">= .*$","> none",l) if '&&' not in l else ind(h)+f"assert perm({f.P}({f.c})) >= write")])
            mk(f,f"{where}: held {q} -> over temp",[('sub',h,l.replace(f.c,tmp) if f.c in l else l.replace(holder,tmp))])
            if f.c in l: mk(f,f"{where}: held {q} -> over the guarded read",[('sub',h,l.replace(f.c,f"({f.g})") if '&&' in l else l.replace(f.c,f.g))])
            mk(f,f"{where}: held {q} category internal",[('cat',h,'internal')])
        for q,h in enumerate([n for n in rows if re.fullmatch(r"assert \S+ != \S+",T[n-1].strip())]):
            mk(f,f"{where}: nonnull/pair {q} dropped {T[h-1].strip()[:80]}",[('drop',h)]); mk(f,f"{where}: nonnull/pair {q} category internal",[('cat',h,'internal')])
        for q,h in enumerate(liv):
            mk(f,f"{where}: live {q} dropped",[('drop',h)]); mk(f,f"{where}: live {q} -> > none",[('sub',h,T[h-1].replace("== write","> none"))])
        # the rows that frame the user's reads
        kvr=R(rf"assert (.* ==> \()?{re.escape(f.kv)} > none\)?"); gfr=R(rf"assert .* ==> \(perm\({f.P}\(.*\)\) > none\)")
        for q,h in enumerate(kvr): mk(f,f"{where}: kv row {q} dropped",[('drop',h)])
        for q,h in enumerate(gfr):
            mk(f,f"{where}: getter framing {q} dropped",[('drop',h)])
            if f.g in T[h-1]:
                mk(f,f"{where}: getter framing {q} with kd guard",[('sub',h,re.sub(re.escape(f"perm({f.P}({f.g}))"),lambda _:f"perm({f.P}(({f.kd} > none) ? {f.c} : null))",T[h-1]))])
                mk(f,f"{where}: getter framing {q} else temp",[('sub',h,re.sub(re.escape(f"perm({f.P}({f.g}))"),lambda _:f"perm({f.P}(({f.kv} > none) ? {f.c} : {tmp}))",T[h-1]))])
        for h in leak:
            l=T[h-1]; tag=l.strip()[:60]
            mk(f,f"{where}: LEAK dropped {tag}",[('drop',h)])
            mk(f,f"{where}: LEAK category internal {tag}",[('cat',h,'internal')])
            if ":: false" in l and "tok" not in l:
                mk(f,f"{where}: LEAK false -> cell {tag}",[('sub',h,l.replace(":: false",f":: x == {f.c}"))])
            if "forperm x" in l and f.c in l:
                for nw in (tmp,f.x,f.g,f"({f.g})",f"vs_{f.kv[3:]}",f"{f.x}.{f.d}",f"{tmp}.{f.f}","null","x"):
                    mk(f,f"{where}: exemption cell -> {nw}",[('sub',h,l.replace(f.c,nw))])
                base=l.split("::")[0]+":: "
                old=l.split(":: ")[1]
                for nw in ("true",f"({old}) || true",f"(x == null) || ({old})",f"({old}) || (x == {tmp})",f"({old}) || (x != {f.c})" ,"false"): mk(f,f"{where}: exemption -> {nw[:90]}",[('sub',h,base+nw)])
            if " <= " in l:
                mk(f,f"{where}: bound widened {tag}",[('sub',h,re.sub(r" <= .*$"," <= (2 * write)",l))])
                mk(f,f"{where}: bound ident-eq {tag}",[('sub',h,re.sub(r" <= .*$",f" <= (({f.c} == {f.c}) ? (2 * write) : write)",l))])
                mk(f,f"{where}: bound over temp {tag}",[('sub',h,l.replace(f"({f.c}))",f"({tmp}))") if f.c+"))" in l else l.replace(f"({holder}))",f"({tmp}))"))])
        if where=="back":
            first=min(leak); last=max(leak)
            for nm,rset in (("framing",[fr]),("seps",seps),("held",held),("kv",kvr),("getter framing",gfr)):
                for q,h in enumerate(rset):
                    mk(f,f"{where}: {nm} {q} moved after first leak row",[('mv',h,first+1)])
                    mk(f,f"{where}: {nm} {q} moved after last leak row",[('mv',h,end)])
                    mk(f,f"{where}: {nm} {q} repeated after last leak row",[('ins',end,T[h-1],h)])
            carryrow=[i for i in range(f.open+1,fr) if re.match(r"\s*assert !\(\(\(perm\("+c+r"\) < "+re.escape(f.kv),T[i-1])]
            for h in carryrow: mk(f,f"{where}: carry row (perm < kv) dropped",[('drop',h)])
            mk(f,f"{where}: inhale before the rows",[('ins',fr,ind(fr)+f"inhale perm({f.c}) > none")])
            mk(f,f"{where}: assume before the rows",[('ins',fr,ind(fr)+f"assume {f.c} == null")])
            mk(f,f"{where}: store to the cell between held and leak rows",[('ins',first,ind(fr)+f"{f.c} := null")])
            mk(f,f"{where}: statement between framing and seps",[('ins',fr+1,ind(fr)+f"{tmp} := null")])
            mk(f,f"{where}: exhale the unit before the leak rows",[('ins',first,ind(fr)+f"exhale acc({f.P}({f.c}), write)")])
            mk(f,f"{where}: if-block around",[('ins',first,ind(fr)+"if (true) { }")])
    # the invariant
    U=T[f.u-1]; I=ind(f.u)
    inv=[n for n in range(f.head+1,f.open) if T[n-1].strip().startswith("invariant")]
    carry=[n for n in inv if f"acc({f.c}, " in T[n-1] and f.P not in T[n-1]]; lvc=[n for n in inv if T[n-1].strip()==f"invariant acc(lvloc(block_of({f.x})).lv, {f.kl})"]
    assert len(carry)==1 and len(lvc)==1
    unit=lambda a,amt="write",live="write":f"{I}invariant acc({f.P}({a}), {amt}) && (({a} != null) ==> acc(lvloc(block_of({a})).lv, {live}))"
    strict=("!= null) ==>" not in U)
    if strict: print("strict unit:",U.strip())
    for a in (f.g,f"({f.g})",tmp,f"vs_{f.kv[3:]}",f.x,f"{tmp}.{f.f}","null",f"({f.kd} > none) ? {f.c} : null"): mk(f,f"unit over {a}",[('sub',f.u,U.replace(f.c,a))])
    mk(f,"unit guarded read, bare liveness",[('sub',f.u,U.replace(f"{f.P}({f.c})",f"{f.P}({f.g})"))])
    mk(f,"unit bare, guarded-read liveness",[('sub',f.u,U.replace(f"block_of({f.c})",f"block_of({f.g})"))])
    for a,b in (("write) &&","wildcard) &&"),("write) &&","1/2) &&"),(".lv, write)",".lv, wildcard)"),(".lv, write)",".lv, 1/2)"),("write) &&",f"{f.kv}) &&")): mk(f,f"unit amount {b}",[('sub',f.u,U.replace(a,b))])
    mk(f,"unit without liveness",[('sub',f.u,f"{I}invariant acc({f.P}({f.c}), write)")])
    mk(f,"unit under kv guard",[('sub',f.u,f"{I}invariant ({f.kv} > none) ==> ({U.strip()[10:]})")])
    mk(f,"unit dropped, rows kept",[('drop',f.u)])
    mk(f,"unit twice",[('ins',f.u+1,U,f.u)])
    mk(f,"unit before carry",[('mv',f.u,carry[0])]); mk(f,"unit between carry and live",[('mv',f.u,lvc[0])])
    mk(f,"unit last invariant",[('mv',f.u,inv[-1]+1)])
    mk(f,"carry value line dropped",[('drop',carry[0])]); mk(f,"carry live line dropped",[('drop',lvc[0])])
    mk(f,"carry value without flag",[('sub',carry[0],f"{I}invariant acc({f.c}, {f.kv})")])
    mk(f,"carry value at write",[('sub',carry[0],T[carry[0]-1].replace(f.kv,"write"))])
    mk(f,"carry value split in two lines",[('sub',carry[0],f"{I}invariant acc({f.c}, {f.kv})"),('ins',carry[0]+1,f"{I}invariant acc({f.x}.{f.d}, {f.kd})",carry[0])])
    mk(f,"carry live at share",[('sub',lvc[0],T[lvc[0]-1].replace(f.kl,f"{f.kl} / 2"))])
    mk(f,"carry: other cell too",[('ins',f.u,f"{I}invariant acc({tmp}.{f.f}, {f.kv}) && acc({tmp}.{f.d}, {f.kd})",carry[0])])
    mk(f,"second unit over another cell",[('ins',f.u+1,unit(f"{tmp}.{f.f}"),f.u)])
    mk(f,"second unit over a plain pointer without rows",[('ins',f.u+1,unit(tmp),f.u)])
    mk(f,"second unit over the cell's address",[('ins',f.u+1,unit(f.x),f.u)])
    snaps=[n for n in range(meth,f.head) if T[n-1].strip()==f"{f.kv} := perm({f.c})"]
    for n in snaps:
        for nw in ("none","write",f"perm({f.x}.{f.d})",f"perm({f.c}) / 2",f"perm({tmp}.{f.f})"): mk(f,f"kv := {nw}",[('sub',n,f"{ind(n)}{f.kv} := {nw}")])
        mk(f,"kv snapshot dropped",[('drop',n)])
        mk(f,"kv assigned again before the loop",[('ins',f.head,f"{ind(n)}{f.kv} := none")])
        mk(f,"kv assigned again in the body",[('ins',f.open+1,f"{ind(n)}  {f.kv} := none")])
    usr=[n for n in inv if "pg_" in T[n-1] and f"({f.g})" in T[n-1]]
    for n in usr[:2]:
        app=re.compile(r"(pg_\w+)\("+re.escape(f.g)+r"\)")
        for a in (tmp,f.x,f"{tmp}.{f.f}",f"({f.kd} > none) ? {f.c} : null",f"({f.kv} > none) ? {f.c} : {tmp}",f"({f.kv} >= none) ? {f.c} : null",f.c,"null"):
            mk(f,f"getter in invariant {inv.index(n)} over {a}",[('sub',n,app.sub(lambda m:f"{m.group(1)}({a})",T[n-1]))])
    if usr:
        mk(f,"getter conjunct before the unit",[('mv',usr[0],f.u)])
        mk(f,"getter conjunct before the carry",[('mv',usr[0],carry[0])])
        dec=[n for n in range(f.head+1,f.open) if T[n-1].strip().startswith("decreases")][0]
        pg=re.search(r"pg_\w+",T[usr[0]-1]).group(0)
        mk(f,"measure: getter over the cell",[('sub',dec,f"{I}decreases ({f.c} == {f.c}) ? {pg}({f.c}) : 0")])
        mk(f,"measure: getter over the guarded read",[('sub',dec,f"{I}decreases (({f.g}) == ({f.g})) ? {pg}({f.g}) : 0")])
    dl=[n for n in inv if T[n-1].strip()==f"invariant ({f.kd} > none) ? {f.x}.{f.d} : false"]
    for n in dl: mk(f,"flag line dropped",[('drop',n)])
    vs=[n for n in inv if f"== vs_{f.kv[3:]}" in T[n-1]]
    for n in vs: mk(f,"value-kept line dropped",[('drop',n)])
    mk(f,"invariant perm(P(cell)) == write added",[('ins',f.u+1,f"{I}invariant perm({f.P}({f.c})) == write",f.u)])
    al=[n for n in range(meth,f.head) if re.match(rf"\s*{f.x} := alloc_",T[n-1])]
    for n in al: mk(f,"alloc of the cell replaced by an alias",[('sub',n,f"{ind(n)}{f.x} := {tmp}")]); mk(f,"cell reassigned in the loop",[('ins',f.open+1,f"{ind(n)}  {f.x} := {tmp}")])
def run(a):
    n,lab,t,m=a
    try: p=L.lint_vpr(t,m,"F")
    except Exception as e: return n,lab,["EXC "+repr(e)]
    return n,lab,p
files=[F("pred_addr_loop_build.c23","v_head__0","P_nodes__1","kv_v_head__0__0","kd_v_head__0__0","kl_v_head__0__0"),
 F("pred_addr_loop_filter.c23","v_out__3","P_nodes__1","kv_v_out__3__0","kd_v_out__3__0","kl_v_out__3__0"),
 F("pred_addr_loop_strict.c23","v_cur__1","P_box__3","kv_v_cur__1__0","kd_v_cur__1__0","kl_v_cur__1__0")]
if __name__=="__main__":
    for f in files: print(f.name,"base:",L.lint_vpr("\n".join(f.t),f.m,"F")[:3]); mk(f,"IDENTITY",[]); gen(f)
    print(len(muts),"mutants")
    base={f.name.replace("pred_addr_loop_",""):"\n".join(f.t) for f in files}
    with mp.Pool(4) as pool: res=pool.map(run,muts,chunksize=8)
    noop=0
    for (n,lab,t,m),(_,_,p) in zip(muts,res):
        same=t==base[n] and "category" not in lab
        if not p: print("SURVIVED" if not same else "noop    ",n,"|",lab)
        elif p[0].startswith("EXC"): print("EXC",n,lab,p[0][:200])
    import pickle; pickle.dump([(n,l,p) for n,l,p in res],open(A+"/res.pkl","wb"))
