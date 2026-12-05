M = {}
def _dels(a, b):
    return [("del", n) for n in range(a, b + 1)]
# the same instance twice in one contract under a let-bound alias (A12 should-fix 3 by another name)
M["c_let_req_dup"] = [("ins", 106, ["  requires let b == (p_c__0) in true && b != null && acc(P_cell__3(b), write) && acc(lvloc(block_of(b)).lv, write)"], [(1, "not.wellformed", "internal", "x")]),
                      ("ins", 116, ["  assert false"], [(1, "assert.failed", "internal", "internal check: probe")])]
# an instance named like a local of the body
M["c_let_ens_local"] = [("set", 107, "  ensures let v_c__0 == (p_c__0) in true && v_c__0 != null && acc(P_cell__3(v_c__0), write) && acc(lvloc(block_of(v_c__0)).lv, write)"),
                        ("set", 138, "  assert forperm x: Ref [P_cell__3(x)] :: x == v_c__0")]
# number spellings elsewhere in the body
M["b_len01"] = [("sub", 33, "(len(block_of(p)) == 1)", "(len(block_of(p)) == 01)")]
M["b_two_members"] = [("sub", 33, ") && loc(member(p, 0), 0).d_int", ") && loc(member(p, 0), 0).d_int && (len(member(p, 1)) == 1) && acc(loc(member(p, 1), 0).v_int) && acc(loc(member(p, 1), 0).d_int) && (loc(member(p, 1), 0).d_int ==> (((-2147483648) <= loc(member(p, 1), 0).v_int) && (loc(member(p, 1), 0).v_int <= 2147483647))) && loc(member(p, 1), 0).d_int")]
# the let trick in the body and rows (expected refused)
M["b_let"] = [("sub", 33, "  ((((((((((p != null)", "  let q == (p) in ((((((((((p != null)")]
M["row_let"] = [("set", 138, "  assert let y == (p_c__0) in forperm x: Ref [P_cell__3(x)] :: x == y")]
