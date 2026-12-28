import an,re
reach=lambda m,n,seen: False
res=an.res
def names(m,n,seen):
    if n in seen or n not in m: return
    seen.add(n)
    for t in re.findall(r'[A-Za-z_]\w*',m[n][1]): names(m,t,seen)
out={}
for (l,n),v in an.text.items():
    r=an.rows.get(n)
    if (r and r[1 if l=="c" else 2]) or n in an.spell: continue
    if re.match(r'_(mm|mm256|mm512|m|tile|k\w+_mask\d+|cmpccxadd|PSTL)_',n) or n.startswith("_tile"): continue
    hits=[]
    for b,u,x,y in v:
        A=res[(l,"fe15" if b=="gxx15" else "fe",u)]; B=res[(l,b,u)]
        s=set(); names(A,n,s); s.discard(n)
        if any(an.rows.get(k) and an.rows[k][1 if l=="c" else 2] for k in s): continue
        # alpha rename params
        def canon(M):
            p=[q for q in M[n][0].strip("()").split(",") if q]; t=M[n][1]
            for i,q in enumerate(p): t=re.sub(r'\b%s\b'%re.escape(q.replace("...","")) if q!="..." else r'__VA_ARGS__',f"P{i}",t)
            return re.sub(r'\s','',t)
        if A[n][0] and canon(A)==canon(B): continue
        hits.append((b,u,x,y))
    if hits: out[(l,n)]=sorted(hits)[0]+(len(hits),)
for k,v in sorted(out.items()): print(*k,v)
