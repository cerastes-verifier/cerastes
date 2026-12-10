import os, re
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = open(os.path.join(R, "b/b_steps2.vpr")).read()
def rep(s, a, b, n=1):
    assert s.count(a) == n, (a[:100], s.count(a))
    return s.replace(a, b)
def SV(x): return "((%s == %s) ? pg_stack_values__1(%s) : sq_empty())" % (x, x, x)
S = SV("p_s__0")
SM = SV("v_s__0")
PUSHC = "sq_cat(sq_one(p_value__1), old(%s))" % S
POPC = "(res == sq_at(old(%s), 0))" % S
G = "(!((sq_len(p_s__0) == 0) || (2147483647 < sq_len(p_s__0))))"
DESC0 = "S60 (b) twin of s60_b_sum_full: "
POPR = "requires (((p_s__0 != null) && acc(P_stack__3(p_s__0), write)) && acc(lvloc(block_of(p_s__0)).lv, write)) && (0 < sq_len(%s))" % S
DISR = "(%s == sq_empty())" % S
CLAUSE = "sq_len(((v_n__2 == v_n__2) ? pg_node_values__0(v_n__2) : sq_empty())) < 2147483647"

def firstdesc(): pass
FIX = {
 "s60_b_sum_full": (BASE, ["S60 (b): VeriFast's tutorial_solutions/sum_full.c whole in emitted form (record 0074): the predicate nodes with the length clause `cerastes_seq_len(node_values(n->next)) < INT_MAX` (item 3), the getters node_values and stack_values (Seq[Int]), `seq_sum` written total (its length guard `len == 0 || INT_MAX < len` inside its body, no `requires`; its ensures `INT_MAX < len || INT_MIN * len <= r <= INT_MAX * len` under item 6, so its two length conversions are guarded), create_stack, nodes_get_sum (`r == seq_sum(node_values(n))` with the entry-value equality; measure `cerastes_seq_len(node_values(n))`), stack_get_sum, stack_push (`stack_values(s) == concat(of(v), old(stack_values(s)))` under `len < INT_MAX`), stack_pop (`requires 0 < len`; `values == drop(old, 1)` and `r == at(old, 0)`), stack_dispose (`requires stack_values(s) == empty`), main with two written steps (`seq_sum([10]) == 10`, `seq_sum([20, 10]) == 30`) before the check `sum == 30`, the __wf methods of every contract and seq_sum's definition check. Built from the real emitted tests/memory/verifast/sum.c (its rows) with the count getters replaced; the prelude is s60/prelude.vpr."], "verified"),
 "s60_b_sum_wrong_fail": (rep(BASE, "assert ((v_sum__1 == 30) ? 1 : 0) != 0", "assert ((v_sum__1 == 31) ? 1 : 0) != 0"), [DESC0 + "main checks `sum == 31`: fails at the check."], "error"),
 "s60_b_no_steps_fail": (rep(BASE, "  assert sq_in(sq_cat(sq_one(10), sq_empty()), (-2147483648), 2147483647)\n  assert ((pf_seq_sum__2(sq_cat(sq_one(10), sq_empty())) == 10) ? 1 : 0) != 0\n", ""), [DESC0 + "the first written step (`seq_sum([10]) == 10`) is left out: `sum == 30` is not proved from the second step alone (a concrete value needs one step per element; the limit pure_check_unfold_limit.c pins); fails at the check `sum == 30`."], "error"),
 "s60_b_push_swapped_fail": (rep(BASE, PUSHC, "sq_cat(old(%s), sq_one(p_value__1))" % S, 2), [DESC0 + "stack_push's content clause has the operands of the concatenation swapped (its ensures and its check): the body does not establish it (fails at the check at the end of stack_push), and main, which uses the swapped contract, fails its `result1 == 20` check."], "error"),
 "s60_b_pop_at1_fail": (rep(BASE, POPC, "(res == sq_at(old(%s), 1))" % S, 2), [DESC0 + "stack_pop's ensures reads element 1 of the entry value instead of element 0: the body does not establish it (fails at the check at the end of stack_pop); main's checks fail too."], "error"),
 "s60_b_nodes_sum_dropped_fail": (rep(BASE, "    v_result__1 := v_result__1 + loc(member(v_n__0, 1), 0).v_int\n", "    v_result__1 := v_result__1\n"), [DESC0 + "nodes_get_sum does not add the node's value (`result += n->value` left out): the content clause `r == seq_sum(node_values(n))` fails at the check at the end of nodes_get_sum."], "error"),
}
def dropline(t, startswith, contains, n=1):
    L = t.split("\n")
    idx = [k for k, l in enumerate(L) if l.lstrip().startswith(startswith) and contains in l]
    assert len(idx) == n, (startswith, contains, idx)
    for k in reversed(idx):
        del L[k]
    return "\n".join(L)
SVM = "(((v_s__0 == v_s__0) ? pg_stack_values__1(v_s__0) : sq_empty()) == sq_empty())"
# dispose without `values == empty`
t = rep(BASE, " && (" + S + " == sq_empty())\n  decreases\n{\n  var v_s__0: Ref\n  var v_head__1: Ref", "\n  decreases\n{\n  var v_s__0: Ref\n  var v_head__1: Ref")
t = rep(t, "  assert true && " + SVM + "\n  f_stack_dispose__10", "  f_stack_dispose__10")
FIX["s60_b_dispose_not_empty_fail"] = (t, [DESC0 + "stack_dispose without `stack_values(s) == empty` in its requires (and the row in main): the head node may be live, `unfold nodes(head)` leaves it, and the leak row at the end of stack_dispose fails."], "error")
# push without the length bound
t = rep(BASE, " && (sq_len(" + S + ") < 2147483647)\n  ensures", "\n  ensures")
t = rep(t, "  assert true && (sq_len(((v_s__0 == v_s__0) ? pg_stack_values__1(v_s__0) : sq_empty())) < 2147483647)\n", "", 2)
FIX["s60_b_push_no_bound_fail"] = (t, [DESC0 + "stack_push without `requires cerastes_seq_len(stack_values(s)) < INT_MAX` (and the rows in main): the fold of nodes(n) cannot prove the predicate's length clause; fails at the clause's row before that fold."], "error")
# pop without `0 < len`
t = rep(BASE, " && (0 < sq_len(" + S + "))\n  ensures", "\n  ensures")
t = rep(t, "  assert true && (0 < sq_len(((v_s__0 == v_s__0) ? pg_stack_values__1(v_s__0) : sq_empty())))\n", "", 2)
FIX["s60_b_pop_no_requires_fail"] = (t, [DESC0 + "stack_pop without `requires 0 < cerastes_seq_len(stack_values(s))` (and the rows in main): the head may be null; the first dereference row of stack_pop fails."], "error")
# seq_sum without its length guard: the definition check's addition row
GUARD = "(!((sq_len(p_s__0) == 0) || (2147483647 < sq_len(p_s__0))))"
t = rep(BASE, "((sq_len(p_s__0) == 0) || (2147483647 < sq_len(p_s__0))) ? 0 :", "(sq_len(p_s__0) == 0) ? 0 :")
t = rep(t, GUARD, "(!(sq_len(p_s__0) == 0))", 4)
FIX["s60_b_seq_sum_no_guard_fail"] = (t, [DESC0 + "seq_sum without the `INT_MAX < len` guard in its body (the Viper function and its postcondition still verify): the long long addition `at(s, 0) + seq_sum(drop(s, 1))` has no bound once the length may exceed INT_MAX; fails at the addition row of seq_sum's definition check (pf_seq_sum__2__wf)."], "error")
# seq_sum's ensures without the guard: the length conversions of the definition check
t = rep(BASE, "  assert (!(2147483647 < sq_len(p_s__0))) ==> (sq_len(p_s__0) <= 18446744073709551615)\n", "  assert sq_len(p_s__0) <= 18446744073709551615\n", 2)
FIX["s60_b_seq_sum_len_row_fail"] = (t, [DESC0 + "seq_sum's ensures has the length in arithmetic with no guard (`(long long)INT_MIN * len(s) <= r` without `INT_MAX < len ||` before it): item 6's conversion row `len(s) fits size_t` is not provable for an arbitrary sequence; fails at the first conversion row of the definition check."], "error")
# wf: the element range of the getter application left out
NP = "hva_f_nodes_get_sum__6__pg_node_values__0_post(p_n__0)"
NQ = "hva_f_nodes_get_sum__6__pg_node_values__0_pre(p_n__0)"
t = rep(BASE, "  requires sq_in(" + NP + ", (-2147483648), 2147483647)\n  requires sq_in(" + NQ + ", (-2147483648), 2147483647)\n", "", 1)
FIX["s60_b_wf_no_fact_fail"] = (t, [DESC0 + "the contract well-formedness of nodes_get_sum without fact (i) of the getter application and of its entry value (`requires sq_in(hva_post(n))` and `sq_in(hva_pre(n))`): the row at `seq_sum`'s application (its implied requires) fails."], "error")
