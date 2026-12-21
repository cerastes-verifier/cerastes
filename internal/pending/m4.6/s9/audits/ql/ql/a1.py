import sys
sys.path.insert(0, "/tmp/claude-1000/s/477356763462/scratchpad/ql")
from atk import *
name = "heldgroup_lend_owns_cell_int_lit.c.c23.vpr"
text, mp = load(name)
T = "((lvloc(block_of(v_p__0)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)"
assert T in line(text, 112)
run("0 original", text, mp)
# precedence: chain followed by / 2 without parentheses (Viper: perm - (T / 2))
run("P1 t__0 := perm - T / 2", edit(text, 112, lambda s: s + " / 2"), mp)
run("P1b t__0 := perm - T / 1000000", edit(text, 112, lambda s: s + " / 1000000"), mp)
# what does the lint make of it
r, _, _ = run("P1 again (show rewrite)", edit(text, 112, lambda s: s + " / 2"), mp, show=False)
print("      rewritten:", r)
# in the call argument and the assert rows (no later rule reads them)
run("P2 call arg: f(p, perm - T / 2)", edit(text, 117, lambda s: s.replace("((t__0 < (write / 2)) ? t__0 : (write / 2)) / 2", "perm(lvloc(block_of(v_p__0)).lv) - " + T + " / 2")), mp)
run("P3 assert none < perm - T / 2", edit(text, 113, lambda s: "  assert none < perm(lvloc(block_of(v_p__0)).lv) - " + T + " / 2"), mp)
run("P4 assert perm >= perm - T / 2", edit(text, 115, lambda s: "  assert perm(lvloc(block_of(v_p__0)).lv) >= perm(lvloc(block_of(v_p__0)).lv) - " + T + " / 2"), mp)
# plain (term dropped): by design
run("D1 term dropped (plain perm)", edit(text, 112, lambda s: s.replace(" - " + T, "")), mp)
# plus
run("M1 perm + T", edit(text, 112, lambda s: s.replace(" - ((", " + ((")), mp)
# another place in the term / in the head / both
run("O1 term of another place", edit(text, 112, lambda s: s.replace("== lvloc(block_of(LIT_1()))", "== lvloc(block_of(LIT_1()))").replace("(lvloc(block_of(v_p__0)) ==", "(lvloc(block_of(v_q__0)) ==")), mp)
run("O2 head of another place", edit(text, 112, lambda s: s.replace("perm(lvloc(block_of(v_p__0)).lv)", "perm(lvloc(block_of(v_q__0)).lv)")), mp)
run("O3 both another place (v_c__1, a local of the method)", edit(text, 112, lambda s: s.replace("v_p__0", "v_c__1")), mp)
run("O4 both another place: null", edit(text, 112, lambda s: s.replace("v_p__0", "null")), mp)
run("O5 both: the literal itself LIT_1()", edit(text, 112, lambda s: s.replace("v_p__0", "LIT_1()")), mp)
# share
run("S1 share write / 4", edit(text, 112, lambda s: s.replace("? (write / 2)", "? (write / 4)")), mp)
run("S2 share none", edit(text, 112, lambda s: s.replace("? (write / 2)", "? (none)")), mp)
run("S3 else arm write/2 (swap)", edit(text, 112, lambda s: s.replace("? (write / 2) : none", "? none : (write / 2)")), mp)
# condition
run("C1 cond !=", edit(text, 112, lambda s: s.replace(") == lvloc(", ") != lvloc(")), mp)
run("C2 cond && false", edit(text, 112, lambda s: s.replace("== lvloc(block_of(LIT_1())))", "== lvloc(block_of(LIT_1()))) && false")), mp)
run("C3 other literal LIT_2", edit(text, 112, lambda s: s.replace("LIT_1()", "LIT_2()")), mp)
# doubled spaces / tab
run("W1 double space after perm", edit(text, 112, lambda s: s.replace(".lv) - ((", ".lv)  - ((")), mp)
run("W2 no spaces", edit(text, 112, lambda s: s.replace(".lv) - ((", ".lv)-((")), mp)
# term twice
run("T2 term twice", edit(text, 112, lambda s: s.replace("perm(lvloc(block_of(v_p__0)).lv) - " + T, "(perm(lvloc(block_of(v_p__0)).lv) - " + T + ") - " + T)), mp)
# chain under a subtraction / negation
run("N1 none - (chain)", edit(text, 112, lambda s: s.replace("t__0 := ", "t__0 := write - (") + ")"), mp)
run("N2 max(chain, write/2) in t__0", edit(text, 112, lambda s: "  t__0 := ((perm(lvloc(block_of(v_p__0)).lv) - " + T + ") < (write / 2)) ? (write / 2) : (perm(lvloc(block_of(v_p__0)).lv) - " + T + ")"), mp)
run("N3 chain only in the condition: t__0 := ((chain) < none) ? write : none", edit(text, 112, lambda s: "  t__0 := ((perm(lvloc(block_of(v_p__0)).lv) - " + T + ") < none) ? write : none"), mp)
run("N4 call arg: ((chain) < none) ? write : (write / 2)", edit(text, 117, lambda s: "  f_set__0(v_p__0, ((perm(lvloc(block_of(v_p__0)).lv) - " + T + ") < none) ? write : (write / 2))"), mp)
run("N5 call arg max: ((chain) < plain) ? plain : chain", edit(text, 117, lambda s: "  f_set__0(v_p__0, ((perm(lvloc(block_of(v_p__0)).lv) - " + T + ") < perm(lvloc(block_of(v_p__0)).lv)) ? perm(lvloc(block_of(v_p__0)).lv) : (perm(lvloc(block_of(v_p__0)).lv) - " + T + "))"), mp)
