from t3h import *
import os
OUT=h.A/"mutants"; OUT.mkdir(exist_ok=True)
def save(tag,n,fn):
    f=base(n); rows=fn(list(f.rows)); r=mut.run(L,rows,f.head); t,m=mut.render(rows,f.head)
    print(("ACCEPTED " if not r else "refused  ")+f"{tag} [{n}]"+("" if not r else "  <- "+r[0][:200])); sys.stdout.flush()
    if not r: (OUT/f"{tag}.vpr").write_text(t); (OUT/f"{tag}.vpr.map").write_text(m)
def gb(r,k=0):
    i=idx(r,BACK,k); return i,block(r,i)
# H2: the give-back between the end's ordinary leak row and the wand's row (the list comes back after the row that would report it)
def h2(r):
    i,j=gb(r); return move(r,i,j,idx(r,r"^  assert forperm a: Ref, b: Ref \[acc\(PW_.*:: false$"))
for n in ("a1_last","own_walk_nested_no_ensures","a4_break"):
    try: save(f"H2_end_{n}",n,h2 if n!="own_walk_nested_no_ensures" else h2)
    except IndexError: print("no hit",n)
def h2loop(r):
    i,j=gb(r); return move(r,i,j,[q for q in range(len(r)) if re.search(r"^    assert forperm a: Ref, b: Ref \[acc\(PW_.*:: false$",r[q][0])][0])
for n in ("n1_rounds","own_walk_nested_no_ensures","own_walk_nested_not_carried"):
    try: save(f"H2_loop_{n}",n,h2loop)
    except IndexError: print("no hit",n)
def h1own(r):
    i=idx(r,WROW,0); return move(r,i,i+2,idx(r,r"^\s+w_p_0 := v")+1)
save("H1_own_rows_atop_body","a1_last",h1own)
def h1enc(r):
    a=[idx(r,K1,0),idx(r,WROW,1),idx(r,PROW,1)]; q0=idx(r,r"^    w_c_0 := null"); return r[:q0+1]+[r[i] for i in a]+[x for q,x in enumerate(r) if q>q0 and q not in a]
for n in ("n1_rounds","own_walk_nested_no_ensures","own_walk_nested_not_carried"): save(f"H1_enclosing_rows_atop_body_{n}",n,h1enc)
# the step between leak rows
def st(r):
    i=idx(r,STEP,0); j=block(r,i); return move(r,i,j,idx(r,WROW,0))
save("step_between_ordinary_rows_and_wand_row","a1_last",st)
# the entry package and its ghosts behind the end
def rl(r):
    return [(re.sub(r"(assert \(w_p_\d+ != null\) && \(v_\w+ == loc\(member\(w_p_\d+, )1",r"\g<1>0",t),e) for t,e in r]
save("link_row_re-aimed_at_a_link_the_loop_does_not_pass","own_walk_tree_left_value",rl)
def both(r):
    return [(re.sub(r"assert \((w_p_\d+) != null\) && \((v_\w+) == loc\(member\(\w+, 1\), 0\)\.(\w+)\)",r"assert (\1 != null) && ((\2 == loc(member(\1, 0), 0).\3) || (\2 == loc(member(\1, 1), 0).\3))",t),e) for t,e in r]
save("link_row_with_one_more_link","own_walk_tree_left_value",both)
# cursor assigned otherwise
def ca(new,after=r"^\s+v_n__0 := t__0"):
    return lambda r:(lambda i:r[:i+1]+[(x,[]) for x in new]+r[i+1:])(idx(r,after))
save("cursor_null_in_loop","a1_last",ca(["    v_n__0 := null"]))
save("cursor_via_multi_target_call","a1_last",ca(["    v_last__1, v_n__0 := f_x(v_n__0)"]))
save("t_overwritten_before","a1_last",ca(["    t__0 := null"],r"^\s+t__0 := loc"))
# maps: categories and positions
def cat(pat,k,c):
    def g(r):
        i=idx(r,pat,k); t,e=r[i]; return r[:i]+[(t,[[x[0],c]+x[2:] for x in e])]+r[i+1:]
    return g
for nm,pat,k in (("own wand row",WROW,0),("K1 row",K1,0),("link row",r"assert \(w_p_0 != null\) &&",0),("step liveness row",r"assert \(w_p_0 != null\) ==> \(perm\(lvloc\(block_of\(w_p_0\)",0)):
    save("map_internal_"+nm.replace(" ","_"),"a1_last",cat(pat,k,"internal"))
def noent(pat,k): return lambda r:(lambda i:r[:i]+[(r[i][0],[])]+r[i+1:])(idx(r,pat,k))
save("map_entry_of_link_row_dropped","a1_last",noent(r"assert \(w_p_0 != null\) &&",0))
save("map_entry_of_package_dropped","a1_last",noent(r"^      package",0))
save("map_entry_of_wand_invariant_dropped","a1_last",noent(r"^    invariant acc\(PW",0))
def badpos(pat,k):
    def g(r):
        i=idx(r,pat,k); t,e=r[i]; print(e[0][:6]); return r[:i]+[(t,[x[:3]+["1","1"]+x[5:] for x in e])]+r[i+1:]
    return g
save("map_position_of_link_row_line_1","a1_last",badpos(r"assert \(w_p_0 != null\) &&",0))
save("map_position_of_a_landing_step_row","inner_return",badpos(r"assert \(w_p_0 != null\) &&",1))
