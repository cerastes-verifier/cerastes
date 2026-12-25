import sys; sys.path.insert(0,sys.path[0])
from m import *
O="/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/audit-fl/o/"
def T(b,name,f):
    d=b.copy(); f(d); q=d.lint(); print(("ACCEPT " if not q else "refuse ")+b.name+" "+name, "" if not q else q[0][:300])
d1=Doc(O+"d1_plain.vpr"); assert not d1.lint()
for i in d1.all(r"!= 0"): print(i+1, d1.r[i][0][:160])
z=Doc(O+"z2_div.vpr"); assert not z.lint()
for i in z.all(r"!= 0\b.*|c_div"): print("z",i+1, z.r[i][0][:160])
for i in d1.all(r"^\s*(assert|invariant|requires|ensures) .*v_b__\d+ != 0|^\s*assert .*p_b__\d+ != 0"): T(d1,f"line {i+1} dropped: {d1.r[i][0].strip()[:90]}",lambda d:d.rm(i))
T(z,"all rows of the divisor dropped",lambda d:d.rm(*d.all(r"^\s*(assert|invariant) v_a__1 != 0")))
