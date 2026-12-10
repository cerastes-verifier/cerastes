import os
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
def rd(n): return open(os.path.join(R, n)).read().rstrip("\n") + "\n"
def rep(s, a, b):
    assert s.count(a) == 1, a
    return s.replace(a, b)
FNS = rd("a_fns.vpr")
REVI = rd("a_reverse_inst.vpr")
REVL = rd("a_reverse_len.vpr")
WF = rd("a_wf_ok.vpr")
E = rd("e_ok.vpr")
GETTER_ENS = "ensures sq_in(result, (-2147483648), 2147483647)\n  decreases P_nodes__1(p_n__0)"
REV_REQ = "function pf_seq_reverse__2(p_s__0: Seq[Int]): Seq[Int]\n  requires sq_in(p_s__0, (-2147483648), 2147483647)\n"
RNG_ELEM = "sq_one(loc(block_of(p_a__0), offset_of(p_a__0) + (p_n__1 - 1)).v_int)"
INV = "invariant pf_seq_reverse__2(old("
GV = "(((v_n__1 == v_n__1) || (v_n__1 == v_m__2)) ? pg_node_values__0(v_n__1) : sq_empty())"
GM = "(((v_m__2 == v_m__2) || (v_m__2 == v_n__1)) ? pg_node_values__0(v_m__2) : sq_empty())"
REVBODY = "sq_cat(pf_seq_reverse__2(" + GV + "), " + GM + ")"
FIX = {
 "s60_a_prelude_fns": (FNS, ["S60 (a): the total prelude (record 0074 item 11) and the four sequence functions of the ports in emitted form: the getter node_values (a pg_ function over nodes), seq_reverse and seq_sum (pf_ functions, measure sq_len(s)), seq_of_range (a pf_ function over a pointer and a length). Each sequence parameter has the implied `requires sq_in(s, lo, hi)` and each sequence result the implied `ensures sq_in(result, lo, hi)` (item 4); every function verifies, the recursion terminates."], "verified"),
 "s60_a_getter_range_fail": (rep(FNS, GETTER_ENS, "ensures sq_in(result, 0, 2147483647)\n  decreases P_nodes__1(p_n__0)"), ["S60 (a) twin of s60_a_prelude_fns: the getter claims its values are non-negative; the implied ensures is checked against the predicate's cell facts and fails (postcondition of the getter)."], "error"),
 "s60_a_reverse_no_requires_fail": (rep(FNS, REV_REQ, "function pf_seq_reverse__2(p_s__0: Seq[Int]): Seq[Int]\n"), ["S60 (a) twin: seq_reverse without the implied `requires sq_in` on its parameter: the implied ensures on its result is no longer provable (postcondition), so the requires is what carries the range."], "error"),
 "s60_a_range_elem_fail": (rep(FNS, RNG_ELEM, "sq_one(loc(block_of(p_a__0), offset_of(p_a__0) + (p_n__1 - 1)).v_int + 1)"), ["S60 (a) twin: seq_of_range builds each element as the cell plus one; the implied ensures sq_in(result, int range) fails (postcondition): the element range of a sequence built from cells is proved from the cells' range clause."], "error"),
 "s60_a_reverse_loop": (REVI, ["S60 (a): reverse.c's loop in emitted form: stack_reverse unfolds stack(s), the loop holds nodes(n) and nodes(m) (item 10's pair row `n != m || n == null` and the counted held row at the entry and the back edge, no fold inserted), the invariant `seq_reverse(old(stack_values(s))) == seq_concat(seq_reverse(node_values(n)), node_values(m))`, the measure is the instance P_nodes(n); the ensures `stack_values(s) == seq_reverse(old(stack_values(s)))` follows; no lemma. Over the total prelude with sq_in preconditions and postconditions."], "verified"),
 "s60_a_reverse_loop_len": (REVL, ["S60 (a): as s60_a_reverse_loop with the measure `cerastes_seq_len(node_values(n))` (item 9): `decreases sq_len(<getter application>)`."], "verified"),
 "s60_a_reverse_loop_swapped_fail": (rep(REVI, REVBODY, "sq_cat(" + GM + ", pf_seq_reverse__2(" + GV + "))"), ["S60 (a) twin of s60_a_reverse_loop: the concatenation operands are swapped in the invariant (it holds on entry, since m is empty, and is not preserved by the body)."], "error"),
 "s60_a_reverse_loop_no_invariant_fail": (REVI.replace(next(l for l in REVI.split("\n") if l.lstrip().startswith(INV)) + "\n", ""), ["S60 (a) twin of s60_a_reverse_loop: the value conjunct of the invariant is dropped, so the final `ensures` (stack_values(s) == seq_reverse(old(stack_values(s)))) is not proved."], "error"),
 "s60_a_wf": (WF, ["S60 (a): the __wf methods of `r == seq_sum(node_values(n))` and `stack_values(s) == seq_reverse(old(stack_values(s)))` in emitted shape: hva_ ghost functions of type Seq[Int], one per sequence-valued application, with the element range as fact (i) (`requires sq_in(ghost, lo, hi)`) and the long long range for seq_sum's result; the row that seq_sum's (seq_reverse's) implied requires holds at the application is proved from fact (i)."], "verified"),
 "s60_a_wf_no_fact_sum_fail": (rep(WF, "  requires sq_in(hva_f_node_sum__5__pg_node_values__0_post(p_n__0), (-2147483648), 2147483647)\n", ""), ["S60 (a) twin of s60_a_wf: fact (i) of the getter application is left out: the row `sq_in(node_values(n))` at seq_sum's application fails (without the fact `seq_sum(node_values(n))` in an ensures would be a false alarm)."], "error"),
 "s60_a_wf_no_fact_reverse_fail": (rep(WF, "  requires sq_in(hva_f_stack_reverse__6__pg_stack_values__1_pre(p_s__0), (-2147483648), 2147483647)\n", ""), ["S60 (a) twin of s60_a_wf: fact (i) of the entry-value ghost is left out: the row at seq_reverse's application fails."], "error"),
 "s60_a_wf_not_vacuous_fail": (rep(WF, "  assert true ==> sq_in(hva_f_node_sum__5__pg_node_values__0_post(p_n__0), (-2147483648), 2147483647)\n", "  assert true ==> sq_in(hva_f_node_sum__5__pg_node_values__0_post(p_n__0), (-2147483648), 2147483647)\n  assert sq_len(hva_f_node_sum__5__pg_node_values__0_post(p_n__0)) == 0\n"), ["S60 (a) twin of s60_a_wf: an extra row that is not implied by the facts (the length of the value is zero) fails: the facts of the __wf method do not make it vacuous."], "error"),
 "s60_e_old_label": (E, ["S60 (e): `old[lh_0](...)` and `old(...)` of a Seq[Int]-valued getter application in a loop invariant, and an hva_ ghost function of type Seq[Int] in a loop invariant (accepted; the loop changes nothing the value reads)."], "verified"),
 "s60_e_old_label_fail": (rep(E, "invariant hva_f_e__7__pg_node_values__0_pre(p_n__0) == hva_f_e__7__pg_node_values__0_pre(p_n__0)", "invariant old[lh_0]((p_n__0 == p_n__0) ? pg_node_values__0(p_n__0) : sq_empty()) == sq_empty()"), ["S60 (e) twin: the labeled old value is claimed to be the empty sequence: not established on entry (invariant-entry)."], "error"),
 "s60_a_sum_no_requires_fail": (rep(FNS, "function pf_seq_sum__3(p_s__0: Seq[Int]): Int // cerastes:result -9223372036854775808 9223372036854775807\n  requires sq_in(p_s__0, (-2147483648), 2147483647)\n", "function pf_seq_sum__3(p_s__0: Seq[Int]): Int // cerastes:result -9223372036854775808 9223372036854775807\n"), ["S60 (a) twin: seq_sum without the implied `requires sq_in` on its parameter: its written bound `INT_MIN * len <= result <= INT_MAX * len` is no longer provable (postcondition): the element range is consumed, not decoration."], "error"),
}
