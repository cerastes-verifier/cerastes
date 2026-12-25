import sys
from t3h import *
OUT=h.A/"mutants"
def sv(tag,n,fn):
    f=base(n); rows=fn(list(f.rows)); r=mut.run(L,rows,f.head); t,m=mut.render(rows,f.head)
    print(("ACCEPTED " if not r else "refused  ")+tag+("" if not r else "  <- "+r[0][:200])); sys.stdout.flush()
    if not r: (OUT/f"{tag}.vpr").write_text(t); (OUT/f"{tag}.vpr.map").write_text(m)
def gb(r,k=0):
    i=idx(r,BACK,k); return i,block(r,i)
def h2(r):
    i,j=gb(r); return move(r,i,j,idx(r,r"^  assert forperm a: Ref, b: Ref \[acc\(PW_.*:: false$"))
sv("H2_end_own_list_loop_walk_keeps","own_list_loop_walk_keeps",h2)
# H1 with the admitted freedom of the give-back's place: the give-back stands behind the enclosing loop, the enclosing loop's rows atop its body
def out_of_loop(r):
    i,j=gb(r); e=block(r,idx(r,r"^  \{$",0)) if False else None
    k=idx(r,r"^  while "); o=next(q for q in range(k,len(r)) if r[q][0]=="  {"); c=block(r,o)
    return move(r,i,j,c)
sv("P_giveback_behind_the_enclosing_loop","own_walk_nested_not_carried",out_of_loop)
def h1enc(r):
    a=[idx(r,K1,0),idx(r,WROW,1),idx(r,PROW,1)]; q0=idx(r,r"^    w_c_0 := null"); return r[:q0+1]+[r[i] for i in a]+[x for q,x in enumerate(r) if q>q0 and q not in a]
sv("H1_enclosing_rows_atop_and_giveback_behind_the_loop","own_walk_nested_not_carried",lambda r:h1enc(out_of_loop(r)))
# landings: a step or a give-back in a landing whose jump leaves no walk; a walk's give-back in the landing of another walk's return; a fold on demand in a landing
def two(r): # c4_two_walks has no landing; own_walk_two_lists?
    return r
# a jump of an inner walk that leaves both: inner's give-back missing, order of steps exchanged
n="own_walk_return_in_inner_walk"
f=base(n); code=[r[0] for r in f.rows]
lands=[i for i,c in enumerate(code) if re.match(r"  label l_ret__",c)]
print(n,"lines",len(code),"landings",[i+1 for i in lands])
for i in lands:
    e=next(q for q in range(i+1,len(code)) if code[q]=="  goto l_end")
    print([ (q+1,code[q].strip()[:90]) for q in range(i,e+1) if re.match(STEP,code[q]) or re.match(BACK,code[q]) or re.search(r"^  w_c_|^  label|^  goto",code[q])])
