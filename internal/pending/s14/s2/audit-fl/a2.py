import sys; sys.path.insert(0,sys.path[0])
from m import *
B="/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/g1-wt/scripts/testdata/part_f/"
wl=Doc(B+"walk_in_loop.vpr"); rt=Doc(B+"return.vpr"); tw=Doc(B+"two_walks.vpr"); b1=Doc(B+"b1_count.vpr"); b2=Doc(B+"b2_push_all.vpr"); cp=Doc(B+"clause_param.vpr"); kn=Doc(B+"keeps_nothing.vpr")
for d in (wl,rt,tw,b1,b2,cp,kn): assert not d.lint(), d.name
import os
OUT="/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/audit-fl/mut"; os.makedirs(OUT,exist_ok=True)
def T(name, base, f):
    d=base.copy()
    try: f(d)
    except Exception as e: print("ERR", name, repr(e)[:200]); return
    q=d.lint(); print(("ACCEPT " if not q else "refuse ")+base.name[:6]+" "+name+("" if not q else f"  [{len(q)}] "+q[0][:200]),flush=True)
    if not q:
        fn=OUT+"/"+re.sub(r"\W+","_",base.name[:6]+"_"+name)[:80]+".vpr"
        open(fn,"w").write(d.text()); open(fn+".map","w").write(d.map())
def end(d,i):
    k=0
    for j in range(i,len(d.r)):
        t=d.r[j][0]; k+=t.count("{")-t.count("}")
        if k==0 and j>i or (k==0 and "}" in t): return j
def move(d,a,b,to):
    blk=d.r[a:b]; del d.r[a:b]; to-= (b-a) if to>a else 0; d.r[to:to]=blk
gb=r"^\s*if \(\(w_r_0 &&"; st=r"^\s*if \(v_\w+ != w_p_0\) \{"
# --- nested
T("K2 row at outer back edge dropped", wl, lambda d: d.rm(d.find(r"assert w_r_0 ==>",0)))
T("give-back in loop dropped", wl, lambda d: d.rm(*range(d.find(gb,0),end(d,d.find(gb,0))+1)))
T("give-back moved behind outer rows", wl, lambda d: move(d,d.find(gb,0),end(d,d.find(gb,0))+1,d.find(r"^  \}$",0)))
T("give-back moved behind outer loop", wl, lambda d: move(d,d.find(gb,0),end(d,d.find(gb,0))+1,d.find(r"^  \}$",0)+1))
T("give-back under a program if", wl, lambda d: (d.ins(d.find(gb,0),"    if (v_stop__2 == 9) {"), d.ins(end(d,d.find(gb,0))+1,"    }")))
T("landing give-back dropped (stop==4)", wl, lambda d: d.rm(*range(d.find(gb,1),end(d,d.find(gb,1))+1)))
T("landing give-back dropped (stop==2)", wl, lambda d: d.rm(*range(d.find(gb,2),end(d,d.find(gb,2))+1)))
T("all landing give-backs dropped", wl, lambda d: [d.rm(*range(d.find(gb,1),end(d,d.find(gb,1))+1)) for _ in range(2)])
for k in range(4):
    T(f"step {k} dropped alone", wl, lambda d: d.rm(*range(d.find(st,k),end(d,d.find(st,k))+1)))
T("step at break and w_c dropped", wl, lambda d: d.rm(*range(d.find(st,1),end(d,d.find(st,1))+2)))
T("w_c at break dropped", wl, lambda d: d.rm(d.find(r"^\s*w_c_0 := v_q__4",1)))
T("jump retargeted: ret 2 -> l_brk", wl, lambda d: d.sub(d.find(r"goto l_ret__2"),"l_ret__2","l_brk__2"))
T("jump retargeted: brk -> l_ret__3", wl, lambda d: d.sub(d.find(r"goto l_brk__2",1),"l_brk__2","l_ret__3"))
T("jump retargeted: brk -> l_end", wl, lambda d: d.sub(d.find(r"goto l_brk__2",1),"l_brk__2","l_end"))
T("resets at loop top dropped (w_r)", wl, lambda d: d.rm(d.find(r"w_r_0 := false",1)))
T("resets at loop top dropped (w_h)", wl, lambda d: d.rm(d.find(r"w_h_0 := null",1)))
T("w_r reset moved behind the walk", wl, lambda d: move(d,d.find(r"w_r_0 := false",1),d.find(r"w_r_0 := false",1)+1,d.find(gb,0)))
T("own row in outer loop instead of false", wl, lambda d: d.sub(d.find(r"forperm a: Ref.*:: false",0),":: false",":: (a == v_q__4) && (b == w_h_0)"))
T("P row of outer edge weakened", wl, lambda d: d.sub(d.find(r"forperm x: Ref \[P_nodes__1\(x\)\] :: x == v_b__0"),"x == v_b__0","true"))
T("token row weakened outer", wl, lambda d: d.sub(d.find(r"forperm t: Ref \[t.tok\] :: false",1),":: false",":: true"))
T("token row dropped outer", wl, lambda d: d.rm(d.find(r"forperm t: Ref \[t.tok\] :: false",1)))
T("token row dropped inner", wl, lambda d: d.rm(d.find(r"forperm t: Ref \[t.tok\] :: false",0)))
# loop test
ts=r"^\s*if \(!\(\(\(v_q__4 != null"
T("test const false", wl, lambda d: d.sub(d.find(ts),"((v_q__4 != null) ? 1 : 0) != 0","false"))
T("test const true", wl, lambda d: d.sub(d.find(ts),"((v_q__4 != null) ? 1 : 0) != 0","true"))
T("test dropped (a break remains)", wl, lambda d: d.rm(*range(d.find(ts),d.find(ts)+3)))
T("test dropped (no other jump)", kn, lambda d: d.rm(*range(d.find(r"^\s*if \(!\("),d.find(r"^\s*if \(!\(")+3)))
T("test moved behind the step", kn, lambda d: move(d,d.find(r"^\s*if \(!\("),d.find(r"^\s*if \(!\(")+3,d.find(r"forperm t: Ref",0)))
T("test moved behind the unfold", kn, lambda d: move(d,d.find(r"^\s*if \(!\("),d.find(r"^\s*if \(!\(")+3,d.find(r"unfold acc\(P_nodes")+1))
T("test moved before w_p", kn, lambda d: move(d,d.find(r"^\s*if \(!\("),d.find(r"^\s*if \(!\(")+3,d.find(r"w_p_0 := v")))
T("unfold before the test (K2)", kn, lambda d: move(d,d.find(r"unfold acc\(P_nodes"),d.find(r"unfold acc\(P_nodes")+1,d.find(r"^\s*if \(!\(")))
T("while (cond) in place of true", kn, lambda d: d.sub(d.find(r"while \(true\)"),"while (true)","while (v_n__1 != null)"))
# return
T("landing: give-back before its rows moved behind them", rt, lambda d: move(d,d.find(gb,1),end(d,d.find(gb,1))+1,d.find(r"goto l_end",2)))
T("landing give-back doubled", rt, lambda d: d.r.__setitem__(slice(d.find(gb,1),d.find(gb,1)),[[a,list(b)] for a,b in d.r[d.find(gb,1):end(d,d.find(gb,1))+1]]))
T("return step dropped with w_c", rt, lambda d: d.rm(*range(d.find(st,0),end(d,d.find(st,0))+4)))
T("return step keeps, w_g:=w_n dropped at jump", rt, lambda d: d.rm(d.find(r"^\s*w_g0_0 := w_n0_0",0)))
T("return step w_n dropped at jump", rt, lambda d: d.rm(d.find(r"^\s*w_n0_0 := 2147",0)))
T("return's w_n obligation dropped", rt, lambda d: d.rm(d.find(r"^\s*w_n0_0 := 2147",0)-1))
# two walks
T("K2 row of walk 1 dropped", tw, lambda d: d.rm(d.find(r"assert w_r_1 ==>",0)))
T("K2 row of walk 1 over walk 0", tw, lambda d: d.r.__setitem__(d.find(r"assert w_r_1 ==>",0),[d.r[d.find(r"assert w_r_0 ==>",0)][0],d.r[d.find(r"assert w_r_1 ==>",0)][1]]))
T("walk 1's give-back guarded by w_r_0", tw, lambda d: d.sub(d.find(r"^\s*if \(\(w_r_1 &&"),"w_r_1","w_r_0"))
T("walk 0's give-back behind walk 1", tw, lambda d: move(d,d.find(gb,0),end(d,d.find(gb,0))+1,d.find(r"^\s*if \(\(w_r_1 &&",0)))
T("walk 1's entry w_h := w_h_0", tw, lambda d: d.sub(d.find(r"w_h_1 := v_m__3"),"v_m__3","w_h_0"))
T("walk 1's entry ghosts of walk 0", tw, lambda d: d.sub(d.find(r"^\s*w_g1_1 := v_"),d.r[d.find(r"^\s*w_g1_1 := v_")][0].split(":= ")[1],"w_g1_0"))
# the when row / then in all
T("when -> true in all", cp, lambda d: d)
def allwhen(d):
    for r in d.r:
        r[0]=r[0].replace("(((pgw_nodes_count__0(v_n__2) <= w_g0_0) ? 1 : 0) != 0)","(true)")
T("when mixed", b1, allwhen)
def cons(d):  # the clause's condition replaced by another over the same ghosts, in every occurrence
    for r in d.r: r[0]=re.sub(r"(pgw?_nodes_count__0\([\w]+\)) <= (w_[gn]0_0|e0)\)",r"\1 != \2)",r[0])
T("when consistently weakened", b1, cons)
def cons2(d):
    for r in d.r: r[0]=re.sub(r"\(\(pgw_nodes_count__0\((w_h_0|b)\) == (.*?)\) \? 1 : 0\) != 0\)\)\)",r"(true) && (\2 >= 0)))",r[0]) if "--*" in r[0] else r[0]
T("then consistently weakened", b1, cons2)
def ob(d):
    for r in d.r: r[0]=re.sub(r"\(!\(\(\((w_[gn]1_0|e1) \+ old\[lhs\]\(pgw_nodes_count__0\(\w+\)\)\) < \(-2147483648\)\) \|\| \(2147483647 < \(\1 \+ old\[lhs\]\(pgw_nodes_count__0\(\w+\)\)\)\)\)\) && ","(true) && ",r[0])
T("then's obligation conjunct -> true, all", b1, ob)
T("struct K1: PW over PL name", b1, lambda d: d.suball("P_nodes__1","PL_nodes__1"))
