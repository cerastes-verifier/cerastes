import os
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = open(os.path.join(R, "d_ok.vpr")).read().rstrip("\n") + "\n"
HEAD = open(os.path.join(R, "b/head.txt")).read()
def rep(s, a, b, n=1):
    assert s.count(a) == n, (a[:120], s.count(a))
    return s.replace(a, b)
D0 = "S60 (d) twin of s60_d_lemmas: "
CALL1 = "    f_lemma_sum_cat__3(v_rest__2, v_b__1)\n"
SUMC = "pf_seq_sum__2(sq_cat(p_a__0, p_b__1)) == (pf_seq_sum__2(p_a__0) + pf_seq_sum__2(p_b__1))"
BAD1 = HEAD + """
// C/C++ function `bad` (a lemma with `ensures false` that calls itself with no measure)
method f_lemma_bad__3(p_n__0: Int)
  ensures false
  decreases
{
  f_lemma_bad__3(p_n__0)
}
"""
BAD2 = HEAD + """
// C/C++ function `bad` (a lemma with `ensures false` and a measure that the call does not decrease)
method f_lemma_bad__3(p_n__0: Int)
  requires 0 <= p_n__0
  ensures false
  decreases p_n__0
{
  f_lemma_bad__3(p_n__0)
}
"""
BAD3 = HEAD + """
// C/C++ function `bad` (a lemma with `ensures false` and a decreasing call: the call's precondition fails at n == 0)
method f_lemma_bad__3(p_n__0: Int)
  requires 0 <= p_n__0
  ensures false
  decreases p_n__0
{
  f_lemma_bad__3(p_n__0 - 1)
}
"""
BAD4 = HEAD + """
// C/C++ function `bad` (a lemma with `ensures false` and no call: the postcondition fails)
method f_lemma_bad__3(p_n__0: Int)
  ensures false
  decreases
{
}
"""
GOOD = HEAD + """
// C/C++ function `count_down` (control: a recursive lemma that terminates, its measure decreases)
method f_lemma_count_down__3(p_n__0: Int)
  requires 0 <= p_n__0
  ensures 0 <= p_n__0
  decreases p_n__0
{
  if (p_n__0 != 0) {
    f_lemma_count_down__3(p_n__0 - 1)
  }
}
"""
FIX = {
 "s60_d_lemmas": (BASE, ["S60 (d): items 15 to 18 as Viper methods with bodies (record 0074): (1) a recursive lemma over sequences, `sum_cat(a, b)`: `seq_sum(a ++ b) == seq_sum(a) + seq_sum(b)` under `len(a), len(b) <= 2^30 - 1`, `decreases len(a)`, its recursive call preceded by its precondition rows (item 18: the rows at the ghost statement's line); (2) a recursive lemma over a predicate, `nodes_unroll(n)`: unfold, a local (`next`), the recursive call, fold, `ensures nodes(n) && node_values(n) == old && len <= INT_MAX && (len == 0 || seq_sum(v) == at(v, 0) + seq_sum(drop(v, 1)))`, `decreases len(node_values(n))`; (3) `nodes_sum_dispose(p)`: a predicate loop that consumes the list and calls `nodes_unroll(n)` in every iteration (and once before the loop), invariant `r + seq_sum(node_values(n)) == seq_sum(old(node_values(p)))`; (4) `fill_ones(n)`: a ghost local `g` of type Seq[Int] assigned in a loop and named in its invariant, with a call of `sum_cat(g, [1])` in every iteration. The lemma bodies verify with no written step beyond the call; the prelude is s60/prelude.vpr."], "verified"),
 "s60_d_sum_cat_wrong_fail": (rep(BASE, SUMC, SUMC + " + 1", 2), [D0 + "sum_cat's ensures claims `seq_sum(a ++ b) == seq_sum(a) + seq_sum(b) + 1` (the contract and its check): the body does not establish it; fails at the check at the end of the lemma."], "error"),
 "s60_d_sum_cat_no_call_fail": (rep(BASE, CALL1, ""), [D0 + "the recursive call of sum_cat left out: the induction hypothesis is not available; (the result shows whether Silicon proves the equation without it)."], "error"),
 "s60_d_sum_cat_no_decrease_fail": (rep(BASE, CALL1, "    f_lemma_sum_cat__3(v_a__0, v_b__1)\n"), [D0 + "sum_cat calls itself with the same `a`: its measure `len(a)` does not decrease; fails termination."], "error"),
 "s60_d_fill_wrong_invariant_fail": (rep(BASE, "    invariant pf_seq_sum__2(v_g__2) == v_i__1\n", "    invariant pf_seq_sum__2(v_g__2) == (v_i__1 + 1)\n"), [D0 + "fill_ones's invariant claims `seq_sum(g) == i + 1`: fails on entry (g is empty)."], "error"),
 "s60_d_fill_no_lemma_fail": (rep(BASE, "    f_lemma_sum_cat__3(v_g__2, sq_one(1))\n", ""), [D0 + "the lemma call left out of fill_ones's loop: the invariant `seq_sum(g) == i` is not preserved by `g = g ++ [1]` without it."], "error"),
 "s60_d_bad_lemma_fail": (BAD1, ["S60 (d): a lemma with `ensures false` that calls itself with an empty `decreases` (no measure): must fail termination (the plan's last row: if this verifies, STOP)."], "error"),
 "s60_d_bad_lemma_measure_fail": (BAD2, ["S60 (d): a lemma with `ensures false`, `decreases n` and a call with the same argument: must fail termination."], "error"),
 "s60_d_bad_lemma_decrease_fail": (BAD3, ["S60 (d): a lemma with `ensures false` and `decreases n` whose call decreases it (`n - 1`): the call's `requires 0 <= n` fails at n == 0 (the measure is fine, false is not provable)."], "error"),
 "s60_d_bad_lemma_nocall_fail": (BAD4, ["S60 (d): a lemma with `ensures false` and an empty body: the postcondition fails (the lemma's ensures is proved, not assumed)."], "error"),
 "s60_d_lemma_terminates": (GOOD, ["S60 (d): control: a recursive lemma whose call decreases the measure verifies."], "verified"),
}

# nodes_unroll: its recursive call on the node itself (not on next): the precondition row fails (the instance is unfolded)
i0 = BASE.index("    v_next__1 := t__0\n") + len("    v_next__1 := t__0\n")
i1 = BASE.index("    f_lemma_nodes_unroll__4(v_next__1)\n") + len("    f_lemma_nodes_unroll__4(v_next__1)\n")
t = BASE[:i0] + BASE[i0:i1].replace("v_next__1", "v_n__0") + BASE[i1:]
FIX["s60_d_nodes_unroll_self_call_fail"] = (t, [D0 + "nodes_unroll's recursive call is on n itself, not on its next: n's instance is unfolded at the call, so the held row `perm(nodes(n)) >= write` before the call fails."], "error")
# the predicate loop without its lemma calls
t = BASE
L = t.split("\n")
out = []
i = 0
while i < len(L):
    l = L[i]
    if l.strip() == "f_lemma_nodes_unroll__4(v_p__0)" or l.strip() == "f_lemma_nodes_unroll__4(v_n__2)":
        i += 1
        continue
    out.append(l)
    i += 1
FIX["s60_d_dispose_no_lemma_fail"] = ("\n".join(out), [D0 + "nodes_sum_dispose without its two lemma calls (before the loop and in the loop): the loop's addition has no bound on the length and the invariant lacks `len(old(node_values(p))) <= INT_MAX`; fails at the first fact the lemma supplied."], "error")
# the in-loop lemma call on a node that is not held (p instead of n)
j1 = BASE.index("    f_lemma_nodes_unroll__4(v_n__2)\n") + len("    f_lemma_nodes_unroll__4(v_n__2)\n")
j0 = BASE.rindex("    assert WFN_START", 0, j1) if False else BASE.rindex("      assert (((v_n__2 == null) ||", 0, j1)
FIX["s60_d_dispose_call_wrong_arg_fail"] = (BASE[:j0] + BASE[j0:j1].replace("v_n__2", "v_p__0") + BASE[j1:], [D0 + "the lemma call in nodes_sum_dispose's loop names p (freed in the first iteration) instead of n: the call's held row `perm(nodes(p)) >= write` fails in an arbitrary iteration."], "error")
