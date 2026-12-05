M = {}
M["base"] = []
B = 33
# --- predicate body
M["b_false"] = [("sub", B, ") && loc(member(p, 0), 0).d_int", ") && loc(member(p, 0), 0).d_int && false")]
M["b_len2"] = [("sub", B, "(len(block_of(p)) == 1) &&", "((len(block_of(p)) == 1) && (len(block_of(p)) == 2)) &&")]
M["b_dupacc"] = [("sub", B, "&& acc(loc(member(p, 0), 0).v_int))", "&& (acc(loc(member(p, 0), 0).v_int) && acc(loc(member(p, 0), 0).v_int)))")]
M["b_range"] = [("sub", B, "(((-2147483648) <= loc(member(p, 0), 0).v_int) && (loc(member(p, 0), 0).v_int <= 2147483647))", "((5 <= loc(member(p, 0), 0).v_int) && (loc(member(p, 0), 0).v_int <= 3))")]
M["b_lv"] = [("sub", B, "&& acc(loc(member(p, 0), 0).v_int))", "&& (acc(loc(member(p, 0), 0).v_int) && acc(lvloc(block_of(p)).lv)))")]
M["b_extra_d"] = [("sub", B, ") && loc(member(p, 0), 0).d_int", ") && loc(member(p, 0), 0).d_int && p.d_int")]
M["b_nullp"] = [("sub", B, ") && loc(member(p, 0), 0).d_int", ") && loc(member(p, 0), 0).d_int && (p == null)")]
M["b_or"] = [("sub", B, ") && loc(member(p, 0), 0).d_int", ") && loc(member(p, 0), 0).d_int || true")]
M["b_len0"] = [("sub", B, "(len(member(p, 0)) == 1)", "((len(member(p, 0)) == 1) && (len(member(p, 0)) == 7))")]
M["b_2line"] = [("ins", B, ["  && false"], [])]
M["b_head2"] = [("sub", 32, "predicate P_cell__3(p: Ref) {", "predicate P_cell__3(p: Ref, q: Ref) {")]
M["b_abstract"] = [("set", 32, "predicate P_cell__3(p: Ref)"), ("del", 34), ("del", 33)]
M["b_second"] = [("ins", 34, ["predicate P_zz__9(p: Ref) {", "  false", "}"], [])]
M["b_badname"] = [("ins", 34, ["predicate Qzz(p: Ref) {", "  false", "}"], [])]
M["b_sameline"] = [("set", 34, "} predicate Qzz(p: Ref) { false }")]
# --- clauses
M["c_half"] = [("sub", 106, "acc(P_cell__3(p_c__0), write)", "acc(P_cell__3(p_c__0), 1/2)")]
M["c_wild"] = [("sub", 106, "acc(P_cell__3(p_c__0), write)", "acc(P_cell__3(p_c__0), wildcard)")]
M["c_noamt"] = [("sub", 106, "acc(P_cell__3(p_c__0), write)", "acc(P_cell__3(p_c__0))")]
M["c_bare"] = [("sub", 106, "acc(P_cell__3(p_c__0), write)", "P_cell__3(p_c__0)")]
M["c_guard_ens"] = [("set", 107, "  ensures false ==> (p_c__0 != null) && p_c__0 != null && acc(P_cell__3(p_c__0), write) && acc(lvloc(block_of(p_c__0)).lv, write)")]
M["c_guard_ens2"] = [("set", 107, "  ensures p_v__1 == 0 ==> p_c__0 != null && acc(P_cell__3(p_c__0), write) && acc(lvloc(block_of(p_c__0)).lv, write) && p_c__0 != null")]
M["c_guard_req"] = [("set", 106, "  requires p_v__1 == 0 ==> p_c__0 != null && acc(P_cell__3(p_c__0), write) && acc(lvloc(block_of(p_c__0)).lv, write) && p_c__0 != null")]
M["c_tern"] = [("set", 107, "  ensures p_v__1 == 0 ? true : p_c__0 != null && acc(P_cell__3(p_c__0), write) && acc(lvloc(block_of(p_c__0)).lv, write) && p_c__0 != null")]
M["c_wf"] = [("ins", 275, ["  requires ((p_c__0 != null) && acc(P_cell__3(p_c__0), write)) && acc(lvloc(block_of(p_c__0)).lv, write)"], [(1, "not.wellformed", "internal", "x")])]
M["c_dup2lines"] = [("ins", 106, ["  requires ((p_c__0 != null) && acc(P_cell__3(p_c__0), write)) && acc(lvloc(block_of(p_c__0)).lv, write)"], [(1, "not.wellformed", "internal", "x")])]
M["c_bodiless"] = [("ins", 54, ["", "// C/C++ function `mk`", "method f_mk__9(p_a__0: Ref)", "  ensures ((p_a__0 != null) && acc(P_cell__3(p_a__0), write)) && acc(lvloc(block_of(p_a__0)).lv, write)", "  decreases _"], [(4, "not.wellformed", "internal", "internal check: well-formedness of the contract of `mk`"), (4, "postcondition.violated", "internal", "internal check: Silicon's own check of the postcondition of `mk`")])]
M["c_old"] = [("sub", 107, "acc(P_cell__3(p_c__0), write)", "acc(P_cell__3(old(p_c__0)), write)")]
# --- perm rows
M["p_weak"] = [("set", 115, "  assert perm(P_cell__3(v_c__0)) >= none")]
M["p_impl"] = [("set", 115, "  assert false ==> perm(P_cell__3(v_c__0)) >= write")]
M["p_cont"] = [("ins", 115, ["    || true"], [])]
M["p_if"] = [("set", 115, "  if (perm(P_cell__3(v_c__0)) >= write) { }")]
M["p_del"] = [("del", 115)]
# --- fold / unfold
M["f_wf"] = [("ins", 277, ["  unfold acc(P_cell__3(p_c__0), write)"], [(1, "unfold.failed", "internal", "x")])]
M["f_half"] = [("set", 116, "  unfold acc(P_cell__3(v_c__0), 1/2)")]
M["f_noamt"] = [("set", 116, "  unfold acc(P_cell__3(v_c__0))")]
M["f_bare"] = [("set", 116, "  unfold P_cell__3(v_c__0)")]
M["f_unfolding"] = [("set", 133, "  assert unfolding acc(P_cell__3(p_c__0), write) in p_c__0 != null")]
M["f_mapcat"] = []
M["f_two"] = [("set", 116, "  unfold acc(P_cell__3(v_c__0), write) unfold acc(P_cell__3(v_c__0), write)")]
M["f_semi"] = [("set", 116, "  unfold acc(P_cell__3(v_c__0), write); assert false")]
# --- leak row
M["l_broad"] = [("set", 163, "  assert forperm x: Ref [P_cell__3(x)] :: x == p_c__0")]
M["l_xx"] = [("set", 99, "  assert forperm x: Ref [P_cell__3(x)] :: x == x")]
M["l_extra"] = [("set", 99, "  assert forperm x: Ref [P_cell__3(x)] :: (x == res) || (x == v_c__0)")]
M["l_true"] = [("set", 163, "  assert forperm x: Ref [P_cell__3(x)] :: true")]
M["l_cont"] = [("ins", 163, ["    || true"], [])]
M["l_cont2"] = [("ins", 99, ["    || true"], [])]
M["l_del"] = [("del", 245)]
M["l_tokdel"] = [("del", 244)]
M["l_wf"] = [("ins", 277, ["  assert forperm x: Ref [P_cell__3(x)] :: false"], [(1, "assert.failed", "leak", "x")])]
M["l_ie"] = [("set", 163, "  assert forperm x: Ref [P_cell__3(x)] :: [true, false]")]
M["l_ie2"] = [("set", 107, "  ensures [true, ((p_c__0 != null) && acc(P_cell__3(p_c__0), write)) && acc(lvloc(block_of(p_c__0)).lv, write)]")]
M["l_other"] = [("set", 163, "  assert forperm x: Ref [P_cell__3(x)] :: forperm y: Ref [P_cell__3(y)] :: false")]
M["l_tokpred"] = [("set", 162, "  assert forperm t: Ref [P_cell__3(t)] :: false")]
M["l_early"] = [("del", 163), ("ins", 147, ["  assert forperm x: Ref [P_cell__3(x)] :: false"], [(1, "assert.failed", "leak", "x")])]
# controls: continuation lines outside the predicate shapes (pre-existing behaviour?)
M["k_tokcont"] = [("ins", 162, ["    || true"], [])]
M["k_assertcont"] = [("ins", 117, ["    || true"], [])]
M["k_enscont"] = [("ins", 40, ["    && false"], [])]
M["k_reqcont"] = [("ins", 105, ["    && false"], [])]
M["k_foldcont"] = [("ins", 116, ["    assert false"], [(1, "assert.failed", "internal", "x")])]
M["k_af"] = [("ins", 116, ["  assert false"], [(1, "assert.failed", "internal", "internal check: x")])]
M["p_cont_and"] = [("ins", 115, ["    && false"], [])]
M["l_cont_impl"] = [("set", 163, "  assert false ==>"), ("ins", 163, ["  assert forperm x: Ref [P_cell__3(x)] :: false"], [(1, "assert.failed", "leak", "x")])]
def _dels(a, b):
    return [("del", n) for n in range(a, b + 1)]
_consumer_only = _dels(264, 271) + _dels(191, 247) + _dels(56, 101)
_af = [("ins", 116, ["  assert false"], [(1, "assert.failed", "internal", "internal check: probe")])]
# finding 1: a body no block atom has (two lengths), consumers only, a planted `assert false` after the unfold
M["F1_len2_af"] = _consumer_only + _af + M["b_len2"]
M["F1_dupacc_af"] = _consumer_only + _af + M["b_dupacc"]
M["F1_range_af"] = _consumer_only + _af + M["b_range"]
# control: same file, fixture body: the planted assert must fail
M["F1_control"] = _consumer_only + _af
# finding 2: a guarded instance through operator precedence; dispose keeps (leaks) the folded cell
_g = "  ensures false ==> p_c__0 != null && acc(P_cell__3(p_c__0), write) && acc(lvloc(block_of(p_c__0)).lv, write) && p_c__0 != null"
_grows = [(1, "not.wellformed", "internal", "internal check: well-formedness of the contract of `cell_dispose`"), (1, "postcondition.violated", "internal", "internal check: Silicon's own check of the postcondition of `cell_dispose`")]
M["F2_guard_leak"] = [("set", 163, "  assert forperm x: Ref [P_cell__3(x)] :: x == p_c__0")] + _dels(149, 160) + [("ins", 144, [_g], _grows)]
# control: the same leaking dispose without the guarded ensures: the lint must refuse the exemption
M["F2_control_lint"] = [("set", 163, "  assert forperm x: Ref [P_cell__3(x)] :: x == p_c__0")] + _dels(149, 160)
# control: the leaking dispose with the fixture's row: Silicon must report the leak
M["F2_control_sil"] = _dels(149, 160)
M["c_bodiless_tag"] = [("ins", 54, ["", "// C/C++ function `mk`", "// cerastes:trusted-contract probe", "method f_mk__9(p_a__0: Ref)", "  ensures ((p_a__0 != null) && acc(P_cell__3(p_a__0), write)) && acc(lvloc(block_of(p_a__0)).lv, write)", "  decreases _"], [(5, "not.wellformed", "internal", "internal check: well-formedness of the contract of `mk`"), (5, "postcondition.violated", "internal", "internal check: Silicon's own check of the postcondition of `mk`")])]
