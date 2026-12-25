# hand-made changes of the fixture's head region
import sys, pathlib, re
sys.path.insert(0, str(pathlib.Path(__file__).parent))
import h
L4 = h.load("c4"); L1 = None
p = pathlib.Path(sys.argv[1]); ls = p.read_text().split("\n"); mp = pathlib.Path(sys.argv[1]+".map").read_text()
sys.path.insert(0, str(h.A/"c4/scripts"))
import lint_mutate as lm
ln = lambda n: ls[n-1]
N = {}
def e(name, edits=None, inserts=None, drops=None): N[name] = lm.Mutant("x", 1, name, edits=edits or {}, inserts=inserts or [], drops=set(drops or ()), carry=True)
C = "loc(member(v_c__2, 0), 0).v_ptr_struct_0_node"
B1 = [ln(136), ln(137), ln(138)]; B2 = [ln(139), ln(140), ln(141)]
def at(n, block, src): return [(n, t, s) for t, s in zip(block, src)]
r1, r2 = (136,137,138), (139,140,141)
sub = lambda b, a, c: [re.sub(a, lambda m: c, x) for x in b]
e("block over t__0 (a temp) after 145", inserts=at(145, sub(B1, r"v_c__2", "t__0"), r1))
e("block over v_x__1", inserts=at(138, sub(B1, r"v_c__2", "v_x__1"), r1))
e("block over v_h__0", inserts=at(138, sub(B1, r"v_c__2", "v_h__0"), r1))
e("block over w_h_0", inserts=at(138, sub(B1, r"v_c__2", "w_h_0"), r1))
e("block over null", inserts=at(138, sub(B1, r"v_c__2", "null"), r1))
e("chain over t__0's next", inserts=at(145, sub(B2, r"v_c__2", "t__0"), r2))
e("chain over w_p", edits={n: re.sub("v_c__2", "w_p_0", ln(n)) for n in r2})
e("chain by the value member", edits={140: ln(140).replace("member(v_c__2, 0)", "member(v_c__2, 1)")})
e("root block doubled", inserts=at(141, B1, r1))
e("root block doubled at once", inserts=at(138, B1, r1))
e("chain doubled", inserts=at(141, B2, r2))
e("chain first, then root", drops=r1, inserts=at(141, B1, r1))
e("root block behind the null row", drops=r1, inserts=at(142, B1, r1))
e("root's guard true", edits={136: "    if (true) {"})
e("root's guard weaker", edits={136: ln(136).replace(">= write", "> none")})
e("bare unfold behind blocks", inserts=[(141, "    unfold acc(PL_node__0(v_h__0), write)", 137)])
e("bare unfold without acc", inserts=[(141, "    unfold PL_node__0(v_h__0)", 137)])
e("unfold behind a row on its line", edits={142: ln(142) + " unfold acc(PL_node__0(v_h__0), write)"})
e("unfold with two blanks", inserts=[(141, "    unfold  acc(PL_node__0(v_h__0), write)", 137)])
e("unfolding in a row", edits={144: "    assert unfolding acc(PL_node__0(v_c__2), write) in true"})
e("unfolding in the test", edits={154: ln(154).replace("if (!(", "if (!(unfolding acc(PL_node__0(v_h__0), write) in ", 1)})
e("unfold in an else", edits={138: "    } else { unfold acc(PL_node__0(v_c__2), write) }"})
e("fold before the test", inserts=[(153, "    fold acc(PL_node__0(v_c__2), write)", 0)])
e("half unfold", edits={137: ln(137).replace("write", "1/2")})
e("read of a node through v_h", inserts=[(141, "    assert loc(member(v_h__0, 1), 0).v_int == 3", 0)])
e("read through a copy of t__0", edits={151: "    t__9 := t__0"}, inserts=[(151, "    assert loc(member(loc(member(t__9, 0), 0).v_ptr_struct_0_node, 1), 0).d_int", 0)])
e("read two below, path", inserts=[(153, f"    assert loc(member(loc(member({C}, 0), 0).v_ptr_struct_0_node, 1), 0).d_int", 0)])
e("read two below, temp", inserts=[(153, "    assert loc(member(loc(member(t__1, 0), 0).v_ptr_struct_0_node, 1), 0).d_int", 0)])
e("read before the root block, blanks", inserts=[(135, "    assert loc( member( v_c__2, 1), 0).d_int", 0)])
e("read before the root block, other index", inserts=[(135, "    assert loc(member(v_c__2, 1), 0+0).d_int", 0)])
e("read before the root block, ghost copy", inserts=[(135, "    assert loc(member(w_p_0, 1), 0).d_int", 0)])
e("read before, header of an if", inserts=[(135, "    if (loc(member(v_c__2, 1), 0).d_int) {", 0), (135, "    }", 0)])
e("cursor assigned before the test", inserts=[(153, "    v_c__2 := t__0", 0)])
e("cursor assigned null before the test", inserts=[(141, "    v_c__2 := null", 0)])
e("test over t__0", edits={154: "    if (!t__0) {"})
e("test over an undeclared t__9", edits={154: "    if (!t__9) {"})
e("test over t__9 set to true", edits={154: "    if (!t__9) {"}, inserts=[(153, "    t__9 := true", 0)])
e("test over false in parens", edits={154: "    if (!(false)) {"})
e("test is a or", edits={154: "    if (!(false) || (true)) {"})
e("test dropped", drops=(154,155,156))
e("test doubled as t__9", inserts=[(156, "    if (!t__9) {", 154), (156, "      goto l_brk__1", 155), (156, "    }", 156)])
e("t__9 test in front of the real one", inserts=[(153, "    if (!t__9) {", 154), (153, "      goto l_brk__1", 155), (153, "    }", 156)])
res = {k: h.lint(L4, *lm.apply(ls, mp, m)) for k, m in N.items()}
L1 = h.load("c1")
for k, m in N.items():
    r1_ = h.lint(L1, *lm.apply(ls, mp, m)); r4 = res[k]
    print(f"{k:45} c4={'ACCEPTED' if not r4 else 'refused '} c1={'ACCEPTED' if not r1_ else 'refused '} {r4[0][:150] if r4 else ''}")
