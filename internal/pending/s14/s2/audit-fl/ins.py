import sys; sys.path.insert(0,sys.path[0])
from m import *
b=Doc(sys.argv[1]); assert not b.lint()
a=b.find(r"^\s*w_h_0 := null"); z=b.find(r"^\s*label l_end"); z=next(i for i in range(z,len(b.r)) if b.r[i][0]=="}")
def cp(p,k=0):
    i=b.find(p,k); return (b.r[i][0], list(b.r[i][1]))
ent=cp(r"^\s*package .*[^{]$"); app=cp(r"^\s*apply ")
L=[("  w_g1_0 := v_i__3",[]),("  w_n1_0 := v_i__3",[]),("  w_g1_0 := 0",[]),("  w_c_0 := null",[]),("  w_c_0 := v_n__2",[]),("  w_h_0 := v_n__2",[]),("  w_p_0 := v_n__2",[]),("  w_r_0 := false",[]),("  w_r_0 := true",[]),("  fold acc(PW_nodes__1(v_n__2), write)",cp(r"^\s*fold acc\(PW_")[1]),("  unfold acc(PW_nodes__1(w_h_0), write)",cp(r"^\s*unfold acc\(PW_")[1]),ent,app,cp(r"assert w_r_0 ==>"),cp(r"^\s*assert forperm x: Ref \[PW_"),("  assert old[lhs](v_i__3) == v_i__3",[]),("  w_g1_0, w_n1_0 := v_i__3, v_i__3",[])]
n=0
for t,e in L:
    for i in range(a,z+1):
        d=b.copy(); d.ins(i,t,e); n+=1
        if not d.lint(): print("ACCEPT ins",t.strip()[:70],"before",i+1,b.r[i][0].strip()[:70],flush=True)
print("inserted",n)
