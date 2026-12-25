import sys
from t3h import *
OUT=h.A/"mutants"
def gb(r,k=0):
    i=idx(r,BACK,k); return i,block(r,i)
def out_of_loop(r):
    i,j=gb(r); k=idx(r,r"^  while "); 
    # the enclosing loop is the one around the give-back
    ks=[q for q in range(len(r)) if re.match(r"^  while ",r[q][0]) and q<i]; k=ks[-1]
    o=next(q for q in range(k,len(r)) if r[q][0]=="  {"); c=block(r,o); print("give-back",i+1,j,"to before line",c+1); return move(r,i,j,c)
def h1enc(r):
    a=[idx(r,K1,0),idx(r,WROW,1),idx(r,PROW,1)]; i=idx(r,BACK,0); q0=[q for q in range(len(r)) if re.match(r"^    w_c_0 := null",r[q][0])][0]; return r[:q0+1]+[r[i] for i in a]+[x for q,x in enumerate(r) if q>q0 and q not in a]
def sv(tag,n,fn):
    f=base(n); rows=fn(list(f.rows)); r=mut.run(L,rows,f.head); t,m=mut.render(rows,f.head)
    print(("ACCEPTED " if not r else "refused  ")+tag); [print("    ",x[:260]) for x in r[:4]]; sys.stdout.flush()
    if not r: (OUT/f"{tag}.vpr").write_text(t); (OUT/f"{tag}.vpr.map").write_text(m)
n="own_walk_nested_not_carried"
sv("P_giveback_behind_the_enclosing_loop",n,out_of_loop)
sv("H1P_enclosing_rows_atop_and_giveback_behind_the_loop",n,lambda r:out_of_loop(h1enc(r)))
