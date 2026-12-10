import os, re
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = open(os.path.join(R, "d_wf.vpr")).read()
D0 = "S60 (d) twin of s60_d_lemma_wf: "
def rep(s, a, b, n=1):
    assert s.count(a) == n, (a[:100], s.count(a))
    return s.replace(a, b)
FIX = {
 "s60_d_lemma_wf": (BASE, ["S60 (d): the contract well-formedness methods (`__wf`) of the two lemmas of s60_d_lemmas, in the shape of record 0062 item 8 and record 0074 item 4: the rows at each application of seq_sum (its implied `requires sq_in(arg)`), `at`'s and `drop`'s bounds rows under the path condition of the contract, and the long long addition row, with the element range of each sequence-valued application as fact (i) and seq_sum's written ensures as fact (ii) under its `requires`."], "verified"),
 "s60_d_lemma_wf_no_bound_fail": (rep(BASE, "  requires sq_len(p_a__0) <= 1073741823\n  requires sq_len(p_b__1) <= 1073741823\n", ""), [D0 + "sum_cat's two length bounds left out of its requires: fact (ii) says nothing for lengths above INT_MAX, so the addition row `seq_sum(a) + seq_sum(b)` (long long) fails."], "error"),
 "s60_d_lemma_wf_no_fact_fail": (rep(BASE, "  requires sq_in(hva_f_lemma_nodes_unroll__4__pg_node_values__0_post(p_n__0), (-2147483648), 2147483647)\n  requires sq_in(hva_f_lemma_nodes_unroll__4__pg_node_values__0_pre(p_n__0), (-2147483648), 2147483647)\n", ""), [D0 + "nodes_unroll's wf without fact (i) of its getter application and entry value: the row at `at`'s element range / seq_sum's implied requires fails."], "error"),
}
