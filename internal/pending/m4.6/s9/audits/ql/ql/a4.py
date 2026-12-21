import sys
sys.path.insert(0, "/tmp/claude-1000/s/477356763462/scratchpad/ql")
from atk import *
name = "heldgroup_lend_owns_cell_int_lit.c.c23.vpr"
text, mp = load(name)
H = "perm(lvloc(block_of(v_p__0)).lv)"
T = "((lvloc(block_of(v_p__0)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)"
run("L1 call arg: write / perm - T   [(write / perm) - T]", edit(text, 117, lambda s: f"  f_set__0(v_p__0, write / {H} - {T})"), mp)
run("L2 assert none < 1 / perm - T", edit(text, 113, lambda s: f"  assert none < 1 / {H} - {T}"), mp)
run("L3 t__0 := write / perm - T", edit(text, 112, lambda s: f"  t__0 := write / {H} - {T}"), mp)
name = "heldgroup_lend_two_groups.c.c23.vpr"
text, mp = load(name)
T1 = "((lvloc(block_of(v_p__0)) == lvloc(GB_K__0())) ? (write / 2) : none)"
T2 = "((lvloc(block_of(v_p__0)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)"
import re
calls = [i for i, l in enumerate(text.split("\n"), start=1) if re.match(r"^\s*f_set__0\(", l)]
print("call lines", calls, line(text, calls[0])[:120])
run("L4 two groups, call arg: write / (perm - T1) - T2", edit(text, calls[0], lambda s: f"  f_set__0(v_p__0, write / ({H} - {T1}) - {T2})"), mp)
