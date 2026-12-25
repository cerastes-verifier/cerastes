import time
from t3h import *
for n in ("own_walk_return_in_inner_walk","own_walk_in_walk_other_subtree","own_walk_two_lists","a1_last"):
    f=base(n); t,m=mut.render(f.rows,f.head); tot=[0]; o=L.lint_kept_walks
    def w(*a,**k):
        s=time.process_time(); r=o(*a,**k); tot[0]+=time.process_time()-s; return r
    L.lint_kept_walks=w; s=time.process_time(); L.lint_vpr(t,m,"x"); e=time.process_time()-s; L.lint_kept_walks=o
    print(n,len(f.rows),"lines: whole lint",round(e,2),"s, lint_kept_walks",round(tot[0],2),"s")
