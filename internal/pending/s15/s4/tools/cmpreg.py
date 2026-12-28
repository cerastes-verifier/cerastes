import os,sys,hashlib
a,b=sys.argv[1:]
def walk(r):
    d={}
    for x,_,fs in os.walk(r):
        for f in fs:
            if f in ("MANIFEST",".regen.lock"): continue
            p=os.path.join(x,f); d[os.path.relpath(p,r)]=hashlib.sha256(open(p,"rb").read()).digest()
    return d
A,B=walk(a),walk(b)
diff=[k for k in A if k in B and A[k]!=B[k]]
print(f"{len(A)} vs {len(B)} files; differ {len(diff)}; only first {len(set(A)-set(B))}; only second {len(set(B)-set(A))}")
print("\n".join(sorted(diff)[:15])); print("only first:",sorted(set(A)-set(B))[:8]); print("only second:",sorted(set(B)-set(A))[:8])
