import time
from t3h import *
n="own_walk_in_walk_other_subtree"; f=base(n); code=[r[0] for r in f.rows]
a=time.time(); assert not mut.run(L,f.rows,f.head); print("one lint",round(time.time()-a,2),"s")
want=[i for i,c in enumerate(code) if re.search(WROW,c) or re.search(PROW,c) or re.search(K1,c)]
for i in want:
    r=mut.run(L,f.rows[:i]+f.rows[i+1:],f.head); print("ACCEPTED" if not r else "refused ","drop",i+1,code[i].strip()[-60:]); sys.stdout.flush()
own=[i for i in want if re.search(r"\(a == ",code[i])]
for i in own:
    rows=list(f.rows); rows[i]=(re.sub(r":: .*",":: false",rows[i][0]),rows[i][1]); r=mut.run(L,rows,f.head); print("ACCEPTED" if not r else "refused ","own-shape row strengthened to false",i+1)
for i in want:
    if re.search(WROW,code[i]) and code[i].endswith(":: false"):
        rows=list(f.rows); o=own[0]; rows[i]=(re.sub(r":: .*","::"+code[o].split("::")[1],rows[i][0]),rows[i][1]); r=mut.run(L,rows,f.head); print("ACCEPTED" if not r else "refused ","backstop weakened to an own-shape row",i+1); sys.stdout.flush()
