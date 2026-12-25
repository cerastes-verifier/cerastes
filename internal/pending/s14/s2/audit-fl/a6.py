import sys; sys.path.insert(0,sys.path[0])
from m import *
B="/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/g1-wt/scripts/testdata/part_f/"
O="/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/audit-fl/tok/"
b1=Doc(B+"b1_count.vpr")
def w(n,d):
    open(O+n+".vpr","w").write(d.text()); open(O+n+".vpr.map","w").write(d.map())
w("clean",b1.copy())
ob=r"^\s*assert !\(\(\(2147483647 - v_i__3\)"
d=b1.copy(); w("glued_row",d.sub(d.find(ob,0),"2147483647 - v_i__3)))","2147483647 - v_i__3))) v_i__3 := 0"))
d=b1.copy(); [d.r.__setitem__(i,[re.sub(r"(w_[gn]1_0 (?::=|==)) v_i__3",r"\1 (v_i__3 v_i__3 := 0)",t),e]) for i,(t,e) in enumerate(d.r)]; w("glued_value",d)
