import sys; sys.path.insert(0,sys.path[0])
from m import *
B="/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/g1-wt/scripts/testdata/part_f/"
b1=Doc(B+"b1_count.vpr"); p=b1.lint(); print("base", p)
R=[]
def T(name, f, base=b1):
    d=base.copy()
    try: f(d)
    except Exception as e: print("ERR", name, repr(e)[:200]); return
    q=d.lint(); print(("ACCEPT " if not q else "refuse ")+name+("" if not q else f"  [{len(q)}] "+q[0][:230]))
# C: obligations of the ghosts and of the program
ob=r"^\s*assert !\(\(\(2147483647 - v_i__3\)"
T("entry obligation of ghost dropped", lambda d: d.rm(d.find(ob,0)))
T("step obligation of ghost dropped", lambda d: d.rm(d.find(ob,1)))
T("entry obligation -> assert true", lambda d: d.r[d.find(ob,0)].__setitem__(0,"  assert true"))
T("invariant obligation dropped", lambda d: d.rm(d.find(r"^\s*invariant !\(\(\(2147483647 - v_i__3\)")))
T("all ghost obligations dropped", lambda d: d.rm(d.find(ob,0),d.find(ob,1),d.find(r"^\s*invariant !\(\(\(2147483647 - v_i__3\)")))
T("program obligation v_i+1 dropped", lambda d: d.rm(d.find(r"^\s*assert !\(\(\(v_i__3 \+ 1\)")))
T("program obligation v_i+1 -> true", lambda d: d.r[d.find(r"^\s*assert !\(\(\(v_i__3 \+ 1\)")].__setitem__(0,"    assert true"))
# statement glued to a row
T("statement glued to entry ghost row", lambda d: d.sub(d.find(ob,0),"2147483647 - v_i__3)))","2147483647 - v_i__3))) v_i__3 := 0"))
T("statement glued to step ghost row", lambda d: d.sub(d.find(ob,1),"2147483647 - v_i__3)))","2147483647 - v_i__3))) v_i__3 := 0"))
T("statement glued to program row", lambda d: d.sub(d.find(r"^\s*assert !\(\(\(v_i__3 \+ 1\)"),"(v_i__3 + 1)))","(v_i__3 + 1))) v_i__3 := 0"))
T("statement glued to ghost value, all", lambda d: [d.r.__setitem__(i,[re.sub(r"(w_[gn]1_0 (?::=|==)) v_i__3",r"\1 (v_i__3 v_i__3 := 0)",t),e]) for i,(t,e) in enumerate(d.r)])
T("goto glued to entry package", lambda d: d.r[d.find(r"^\s*package .*[^{]$")].__setitem__(0,d.r[d.find(r"^\s*package .*[^{]$")][0]+" goto l_end"))
T("statement on w_c line", lambda d: d.sub(d.find("w_c_0 := v_n__2"),"v_n__2","v_n__2 v_i__3 := 0"))
T("statement on w_p line", lambda d: d.sub(d.find("w_p_0 := v_n__2"),"v_n__2","v_n__2 v_i__3 := 0"))
# weakening the then consistently
T("then dropped in all", lambda d: [d.r.__setitem__(i,[re.sub(r"\(acc\((PW_nodes__1\((?:w_h_0|b)\)), write\) && .*\)\)$",r"acc(\1, write)",t),e]) for i,(t,e) in enumerate(d.r)])
# K2's give-back
gb=r"^\s*if \(\(w_r_0 &&"
T("give-back guard && false", lambda d: d.sub(d.find(gb),">= write)) {",">= write) && false) {"))
T("give-back guard no held", lambda d: d.r.__setitem__(d.find(gb),[re.sub(r"\) && \(perm\(P_nodes__1\(w_c_0\)\) >= write\)\) \{","){",d.r[d.find(gb)][0]),[]]))
T("liveness row of give-back dropped", lambda d: d.rm(d.find(gb)+1))
T("when row dropped", lambda d: d.rm(d.find(gb)+2))
T("when row == w_n", lambda d: d.sub(d.find(gb)+2,"w_g0_0","w_n0_0"))
T("when row pgw_", lambda d: d.sub(d.find(gb)+2,"pg_nodes","pgw_nodes"))
T("give-back dropped", lambda d: d.rm(*range(d.find(gb),d.find(gb)+6)))
T("w_g reassigned before give-back", lambda d: d.ins(d.find(gb),"  w_g1_0 := v_i__3"))
T("w_g reassigned (n)", lambda d: d.ins(d.find(gb),"  w_g1_0 := w_n1_0"))
T("w_r false before end", lambda d: d.ins(d.find(gb),"  w_r_0 := false"))
T("w_c moved to null before give-back", lambda d: d.ins(d.find(gb),"  w_c_0 := null"))
# rows
T("K2 row dropped", lambda d: d.rm(d.find(r"assert w_r_0 ==>")))
T("K2 row guard !w_r", lambda d: d.sub(d.find(r"assert w_r_0 ==>"),"w_r_0 ==>","(!w_r_0) ==>"))
T("K2 row w_n", lambda d: d.sub(d.find(r"assert w_r_0 ==>"),"w_g","w_n",0))
T("end backstop dropped", lambda d: d.rm(d.find(r"forperm a: Ref.*:: false$")))
T("end backstop binder unused", lambda d: d.sub(d.find(r"forperm a: Ref.*:: false$"),"<= e0","<= e1"))
T("own row b free", lambda d: d.sub(d.find(r"forperm a: Ref.*w_g0_0"),"(b == w_h_0)","(b == b)"))
T("own row w/o ghost", lambda d: d.sub(d.find(r"forperm a: Ref.*w_g0_0")," && (e1 == w_g1_0)",""))
T("own row binder doubled", lambda d: d.sub(d.find(r"forperm a: Ref.*w_g0_0"),"<= e0","<= e1"))
T("own row dropped", lambda d: d.rm(d.find(r"forperm a: Ref.*w_g0_0")))
T("PW row at back edge dropped", lambda d: d.rm(d.find(r"forperm x: Ref \[PW_",0)))
T("PW row at end dropped", lambda d: d.rm(d.find(r"forperm x: Ref \[PW_",1)))
T("nodes row at end weakened to v_n", lambda d: d.sub(d.find(r"forperm x: Ref \[P_nodes__1\(x\)\] :: false"),":: false",":: x == v_n__2"))
T("nodes row at end dropped", lambda d: d.rm(d.find(r"forperm x: Ref \[P_nodes__1\(x\)\] :: false")))
T("nodes row at back edge weakened", lambda d: d.sub(d.find(r"forperm x: Ref \[P_nodes__1\(x\)\] :: x == v_n__2"),"x == v_n__2","(x == v_n__2) || (x == v_head__1)"))
T("nodes one row dropped", lambda d: d.rm(d.find(r"assert perm\(P_nodes__1\(v_n__2\)\) <= write")))
# step
lk=r"assert \(w_p_0 != null\) &&"
T("link row dropped", lambda d: d.rm(d.find(lk)))
T("link row vacuous", lambda d: d.sub(d.find(lk),"> none","> write"))
T("link row other cell", lambda d: d.sub(d.find(lk),"member(w_p_0, 0), 0).v_ptr_struct_0_node) >","member(w_p_0, 1), 0).v_int) >"))
T("link row null conj dropped", lambda d: d.sub(d.find(lk),"(w_p_0 != null) && ",""))
T("else test dropped", lambda d: d.rm(d.find(r"if \(\(w_n0_0 != w_g0_0\)"),d.find(r"if \(\(w_n0_0 != w_g0_0\)")+4))
T("else test one ghost", lambda d: d.sub(d.find(r"if \(\(w_n0_0 != w_g0_0\)"),"(w_n0_0 != w_g0_0) || (w_n1_0 != w_g1_0)","w_n0_0 != w_g0_0"))
T("else test self", lambda d: d.sub(d.find(r"if \(\(w_n0_0 != w_g0_0\)"),"w_n1_0 != w_g1_0","w_n1_0 != w_n1_0"))
T("else apply dropped", lambda d: d.rm(d.find(r"if \(\(w_n0_0 != w_g0_0\)")+2))
T("else package doubled", lambda d: [d.r.insert(d.find(r"if \(\(w_n0_0 != w_g0_0\)")+4, x) for x in [list(y) for y in d.r[d.find(r"if \(\(w_n0_0 != w_g0_0\)")+1:d.find(r"if \(\(w_n0_0 != w_g0_0\)")+4]][::-1]])
T("w_g1 := w_g1", lambda d: d.sub(d.find(r"^\s*w_g1_0 := w_n1_0"),"w_n1_0","w_g1_0"))
T("w_g1 := w_n0", lambda d: d.sub(d.find(r"^\s*w_g1_0 := w_n1_0"),"w_n1_0","w_n0_0"))
T("w_n1 stale", lambda d: d.sub(d.find(r"^\s*w_n1_0 := v_i__3"),"v_i__3","w_g1_0"))
T("w_n1 before the increment", lambda d: d.r.insert(d.find(r"^\s*assert !\(\(\(v_i__3 \+ 1\)"), d.r.pop(d.find(r"^\s*w_n1_0 := v_i__3"))))
T("package twice in if", lambda d: d.ins(d.find(lk)+1,"      package acc(PW_nodes__1(null), write) --* acc(PW_nodes__1(null), write)"))
# getter over the wrapper
T("pgw body other", lambda d: d.sub(d.find(r"unfolding acc\(PW_.*in pg_"),"in pg_nodes_count__0(x)","in 0"))
T("pgw requires dropped", lambda d: d.rm(d.find(r"requires acc\(PW_")))
T("pgw ensures added", lambda d: d.ins(d.find(r"requires acc\(PW_")+1,"  ensures result == 0"))
T("pgw used in a row", lambda d: d.ins(d.find(r"^\s*w_c_0 := v_n__2")+1,"  assert pgw_nodes_count__0(w_h_0) == 0"))
T("old[lhs] in a row", lambda d: d.ins(d.find(r"^\s*w_c_0 := v_n__2")+1,"  assert old[lhs](v_i__3) == 0"))
# markers
fo=r"^\s*fold acc\(P_nodes__1\(w_p_0\)"
def sw(d):
    e=d.r[d.find(fo)][1]; a,b=[x.split("\t") for x in e]; a[0],b[0]=b[0],a[0]; d.r[d.find(fo)][1]=["\t".join(a),"\t".join(b)]
T("marks swapped", sw)
def one(k):
    def f(d): del d.r[d.find(fo)][1][k]
    return f
T("mark 0 missing", one(0)); T("mark 1 missing", one(1))
def unm(d):
    e=d.r[d.find(fo)][1]; d.r[d.find(fo)][1]=[e[1].replace("[insufficient.permission]","")]
T("one unmarked row", unm)
fs=r"^\s*fold acc\(P_stack__3\(v_s__0\)"
T("marked on an ordinary fold", lambda d: d.r[d.find(fs)][1].__setitem__(0,d.r[d.find(fs)][1][0].replace("fold.failed","fold.failed[assertion.false]")))
T("two marked on an ordinary fold", lambda d: d.r[d.find(fs)][1].__setitem__(slice(None),[d.r[d.find(fs)][1][0].replace("fold.failed",f"fold.failed[{x}]") for x in ("assertion.false","insufficient.permission")]))
T("marked on PW fold", lambda d: d.r[d.find(fo)+1][1].__setitem__(0,d.r[d.find(fo)+1][1][0].replace("fold.failed","fold.failed[insufficient.permission]")))
