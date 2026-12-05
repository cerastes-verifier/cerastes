M = {}
B = 33
def _dels(a, b):
    return [("del", n) for n in range(a, b + 1)]
_consumer_only = _dels(264, 271) + _dels(191, 247) + _dels(56, 101)
_af = [("ins", 116, ["  assert false"], [(1, "assert.failed", "internal", "internal check: probe")])]
M["base"] = []
# --- body: a second leaf under another spelling of member 0 (`00`): the same location twice
_L = "loc(member(p, 00), 0)"
_tail = f" && (len(member(p, 00)) == 1) && acc({_L}.v_int) && acc({_L}.d_int) && ({_L}.d_int ==> (((-2147483648) <= {_L}.v_int) && ({_L}.v_int <= 2147483647))) && {_L}.d_int"
M["b_00"] = [("sub", B, ") && loc(member(p, 0), 0).d_int", ") && loc(member(p, 0), 0).d_int" + _tail)]
M["F_b00_af"] = _consumer_only + _af + M["b_00"]
M["F_control_af"] = _consumer_only + _af
# --- clause: prefix binders (let, forall) in front of the chain
M["c_forall_req"] = [("set", 106, "  requires forall i: Int :: true && p_c__0 != null && acc(P_cell__3(p_c__0), write) && acc(lvloc(block_of(p_c__0)).lv, write)")]
M["c_forall_ens"] = [("set", 107, "  ensures forall i: Int :: true && p_c__0 != null && acc(P_cell__3(p_c__0), write) && acc(lvloc(block_of(p_c__0)).lv, write)")]
M["c_let_ens_a"] = [("set", 107, "  ensures let a == (p_c__0) in true && a != null && acc(P_cell__3(a), write) && acc(lvloc(block_of(a)).lv, write)")]
M["c_let_ens_same"] = [("set", 107, "  ensures let x == (p_c__0) in true && x != null && acc(P_cell__3(x), write) && acc(lvloc(block_of(x)).lv, write)"),
                       ("set", 138, "  assert forperm x: Ref [P_cell__3(x)] :: x == x")]
M["c_req_false"] = [("set", 106, "  requires (((p_c__0 != null) && acc(P_cell__3(p_c__0), write)) && acc(lvloc(block_of(p_c__0)).lv, write)) && false")]
# --- the let-x leak: swap returns one instance under the name `x`, keeps the other; the row is `x == x`; main no longer disposes d
_letx = "  ensures let x == (p_a__0) in true && x != null && acc(P_cell__3(x), write) && acc(lvloc(block_of(x)).lv, write)"
M["L1_let_xx"] = [("set", 171, _letx), ("set", 188, "  assert forperm x: Ref [P_cell__3(x)] :: x == x")] + _dels(233, 239)
# control: the same swap, honest names: lint clean, Silicon must report the leak row of swap
M["L1_control"] = [("set", 171, "  ensures ((p_a__0 != null) && acc(P_cell__3(p_a__0), write)) && acc(lvloc(block_of(p_a__0)).lv, write)"),
                   ("set", 188, "  assert forperm x: Ref [P_cell__3(x)] :: x == p_a__0")] + _dels(233, 239)
# control: x == x without the let: the lint must refuse
M["L1_control_lint"] = [("set", 171, "  ensures ((p_a__0 != null) && acc(P_cell__3(p_a__0), write)) && acc(lvloc(block_of(p_a__0)).lv, write)"),
                        ("set", 188, "  assert forperm x: Ref [P_cell__3(x)] :: x == x")] + _dels(233, 239)
# the let binder parenthesised as the encoder parenthesises everything
M["L1_let_xx_paren"] = [("set", 171, "  ensures (let x == (p_a__0) in ((true && (x != null)) && acc(P_cell__3(x), write)) && acc(lvloc(block_of(x)).lv, write))"), ("set", 188, "  assert forperm x: Ref [P_cell__3(x)] :: x == x")] + _dels(233, 239)
# --- statements after the leak rows (rows are not the last statements)
M["r_after_create"] = [("ins", 245, ["  t__0 := f_create_cell__4()"], [])]
# --- other
M["e_exhale"] = [("ins", 116, ["  exhale acc(lvloc(block_of(v_c__0)).lv, write)"], [])]
M["p_null"] = [("set", 115, "  assert perm(P_cell__3(null)) >= write")]
M["x_ret_named_x"] = [("sub", 57, "returns (res: Ref)", "returns (x: Ref)")]
