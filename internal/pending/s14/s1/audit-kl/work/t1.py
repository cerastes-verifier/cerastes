# (1) every line of the walk's machinery and every line of the walked methods dropped; (2) every item-6 row moved to every place of its method
import h, mut, sys, re, time
L=h.load("snap"); T=h.A/"snap/scripts/testdata/part_k"
K=h.S/"lint-owner-b/kfinal"
def path(n): return (T/f"{n}.vpr") if (T/f"{n}.vpr").exists() else K/f"{n}.vpr"
for n in sys.argv[1:]:
    f=mut.F(path(n)); assert not mut.run(L,f.rows,f.head), mut.run(L,f.rows,f.head)[:2]
    rows=f.rows
    code=[r[0].split("//")[0] for r in rows]
    walk=[i for i,c in enumerate(code) if L.KEPT_WORD_RE.search(c)]
    # methods with walks
    ms=[]; cur=None
    for i,c in enumerate(code):
        if c.startswith("method "): cur=i
        if c=="}" and cur is not None:
            if any(cur<=w<=i for w in walk): ms.append((cur,i))
            cur=None
    print(f"== {n}: {len(rows)} lines, {len(walk)} walk lines, methods {ms}")
    acc=[]; cnt=0
    for a,b in ms:
        for i in range(a+1,b):
            s=code[i].strip()
            if not s or s in ("}","{") or s.endswith("{"): continue
            cnt+=1
            if not mut.run(L, rows[:i]+rows[i+1:], f.head): acc.append((i+1,s[:150]))
    print(f"  dropped: {cnt} mutants, {len(acc)} accepted")
    for x in acc: print("   DROP", *x)
    mv=[i for i,c in enumerate(code) if re.match(r"\s*assert (forperm .*PW_|\(+w_h_\d+ != null\))",c)]
    for i in mv:
        a,b=next(m for m in ms if m[0]<i<m[1]); body=next(j for j in range(a,b) if code[j].strip()=="{")
        ok=[]
        for j in range(body+1,b+1):
            if j in (i,i+1): continue
            r=rows[:i]+rows[i+1:]; jj=j if j<i else j-1
            if not mut.run(L, r[:jj]+[rows[i]]+r[jj:], f.head): ok.append(j+1)
        rng=[]
        for x in ok:
            if rng and rng[-1][1]==x-1: rng[-1][1]=x
            else: rng.append([x,x])
        print(f"  MOVE row {i+1} `{code[i].strip()[:110]}`: accepted before lines", [tuple(r) for r in rng])
    sys.stdout.flush()
