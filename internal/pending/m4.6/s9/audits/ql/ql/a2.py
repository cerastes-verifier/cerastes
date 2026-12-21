import sys
sys.path.insert(0, "/tmp/claude-1000/s/477356763462/scratchpad/ql")
from atk import *
# ---- two groups
name = "heldgroup_lend_two_groups.c.c23.vpr"
text, mp = load(name)
H = "perm(lvloc(block_of(v_p__0)).lv)"
T1 = "((lvloc(block_of(v_p__0)) == lvloc(GB_K__0())) ? (write / 2) : none)"
T2 = "((lvloc(block_of(v_p__0)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)"
assert line(text, 147) == f"  t__0 := ({H} - {T1}) - {T2}", line(text, 147)
S = lambda rhs: (lambda s: "  t__0 := " + rhs)
run("0 original two groups", text, mp, show=False)
run("G1 drop the second term", edit(text, 147, S(f"{H} - {T1}")), mp, show=False)
run("G2 drop the first term", edit(text, 147, S(f"{H} - {T2}")), mp, show=False)
run("G3 both dropped (plain)", edit(text, 147, S(f"{H}")), mp, show=False)
run("G4 reordered", edit(text, 147, S(f"({H} - {T2}) - {T1}")), mp, show=False)
run("G5 right-nested perm - (T1 - T2)  [= perm - T1 + T2]", edit(text, 147, S(f"{H} - ({T1} - {T2})")), mp, show=False)
run("G6 (perm - T1) - T2 / 2", edit(text, 147, S(f"({H} - {T1}) - {T2} / 2")), mp, show=False)
run("G7 (perm - T1) - T2 / 1000000", edit(text, 147, S(f"({H} - {T1}) - {T2} / 1000000")), mp, show=False)
run("G8 first term doubled, second dropped", edit(text, 147, S(f"({H} - {T1}) - {T1}")), mp, show=False)
run("G9 (perm - T1) - T2 with an extra pair ((..))", edit(text, 147, S(f"(({H} - {T1}) - {T2})")), mp, show=False)
run("G10 (perm - T1) + T2", edit(text, 147, S(f"({H} - {T1}) + {T2}")), mp, show=False)
run("G11 ((perm - T1) - T2) - T2", edit(text, 147, S(f"(({H} - {T1}) - {T2}) - {T2}")), mp, show=False)
run("G12 1 / 2 + chain? ", edit(text, 147, S(f"write / 2 < ({H} - {T1}) - {T2} ? write : none")), mp, show=False)
run("G13 leading division: write / (perm - T1) - T2", edit(text, 147, S(f"write / ({H} - {T1}) - {T2}")), mp, show=True)
# the method's group rows changed instead of the chain: a row's share (the lint reads the rows of requires)
run("R1 requires share of LIT row write / 2 -> write / 4, chain unchanged", edit(text, 102, lambda s: s.replace("write / 2", "write / 4")), mp, show=True)
# ---- reads cell
name = "heldgroup_lend_reads_cell_char_lit.c.c23.vpr"
text, mp = load(name)
l = line(text, 117)
TV = "((((block_of(v_p__0) == block_of(LIT_1())) && (offset_of(LIT_1()) <= offset_of(v_p__0))) && (offset_of(v_p__0) < (offset_of(LIT_1()) + 4))) ? (write / 2) : none)"
assert TV in l
print("line 117:", l[:200], "...", l[-230:])
run("0 original reads cell", text, mp, show=False)
run("V1 range hi + 4 -> + 3 everywhere on the line", edit(text, 117, lambda s: s.replace("(offset_of(LIT_1()) + 4)", "(offset_of(LIT_1()) + 3)")), mp, show=False)
run("V2 first v-chain's term dropped only", edit(text, 117, lambda s: s.replace("perm(v_p__0.v_schar) - " + TV, "perm(v_p__0.v_schar)", 1)), mp, show=True)
run("V3 all cell terms dropped (liveness term kept)", edit(text, 117, lambda s: s.replace(" - " + TV, "")), mp, show=True)
run("V4 liveness term dropped (cell terms kept)", edit(text, 117, lambda s: s.replace(" - ((lvloc(block_of(v_p__0)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)", "")), mp, show=True)
run("V5 cell term on the liveness head", edit(text, 117, lambda s: s.replace("perm(lvloc(block_of(v_p__0)).lv) - ((lvloc(block_of(v_p__0)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)", "perm(lvloc(block_of(v_p__0)).lv) - " + TV)), mp, show=False)
run("V6 d head with v text swapped (perm(p.d) where perm(p.v) stood, first)", edit(text, 117, lambda s: s.replace("perm(v_p__0.v_schar)", "perm(v_p__0.d_schar)", 1)), mp, show=True)
run("V7 field int instead of schar in heads", edit(text, 117, lambda s: s.replace("v_p__0.v_schar", "v_p__0.v_int").replace("v_p__0.d_schar", "v_p__0.d_int")), mp, show=False)
run("V8 min -> max (swap the arms of the outer conditional? first '<' -> '>')", edit(text, 117, lambda s: s.replace(") < (perm(", ") > (perm(", 1)), mp, show=True)
