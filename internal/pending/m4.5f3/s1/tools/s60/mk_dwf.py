import os
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HEAD = open(os.path.join(R, "b/head.txt")).read()
WFP = lambda p: "((%s == null) || (((%s == loc(block_of(%s), offset_of(%s))) && (0 <= offset_of(%s))) && (offset_of(%s) <= len(block_of(%s)))))" % ((p,) * 7)
WFN = lambda p: "(%s && (((%s != null) && (offset_of(%s) < len(block_of(%s)))) ==> ((len(member(%s, 0)) == 1) && (len(member(%s, 1)) == 1))))" % (WFP(p), p, p, p, p, p)
Q = lambda x: "sq_in(%s, (-2147483648), 2147483647)" % x
RNG64 = lambda x: "(((-9223372036854775808) <= %s) && (%s <= 9223372036854775807))" % (x, x)
MIN1 = "((-2147483647) - 1)"
def fact2(g, h): return "%s ==> ((2147483647 < sq_len(%s)) || ((((%s * sq_len(%s)) <= %s) && (%s <= (2147483647 * sq_len(%s))))))" % (Q(g), g, MIN1, g, h, h, g)
def noovf(e): return "(!((%s < (-9223372036854775808)) || (9223372036854775807 < %s)))" % (e, e)
H = lambda m, x: "hva_%s__pf_seq_sum__2_post(%s)" % (m, x)
cat = "sq_cat(p_a__0, p_b__1)"
m = "f_lemma_sum_cat__3"
sumcat = f"""// cerastes:domain-ok 0061
domain Hvq_{m} {{
  function hva_{m}__pf_seq_sum__2_post(x0: Seq[Int]): Int
}}

// well-formedness of the contract of C/C++ function `sum_cat` (a lemma)
method {m}__wf(p_a__0: Seq[Int], p_b__1: Seq[Int])
  requires {Q("p_a__0")}
  requires {Q("p_b__1")}
  requires sq_len(p_a__0) <= 1073741823
  requires sq_len(p_b__1) <= 1073741823
  requires {RNG64(H(m, cat))}
  requires {RNG64(H(m, "p_a__0"))}
  requires {RNG64(H(m, "p_b__1"))}
  requires {fact2(cat, H(m, cat))}
  requires {fact2("p_a__0", H(m, "p_a__0"))}
  requires {fact2("p_b__1", H(m, "p_b__1"))}
  decreases
{{
  assert true ==> {Q(cat)}
  assert true ==> {Q("p_a__0")}
  assert true ==> {Q("p_b__1")}
  assert (true && ({H(m, cat)} == ({H(m, "p_a__0")} + {H(m, "p_b__1")}))) ==> true
  assert true ==> {noovf("(" + H(m, "p_a__0") + " + " + H(m, "p_b__1") + ")")}
}}
"""
n = "f_lemma_nodes_unroll__4"
V = "hva_%s__pg_node_values__0_post(p_n__0)" % n
Vp = "hva_%s__pg_node_values__0_pre(p_n__0)" % n
Dv = "sq_drop(%s, 1)" % V
nodes = f"""// cerastes:domain-ok 0061
domain Hvq_{n} {{
  function hva_{n}__pg_node_values__0_post(x0: Ref): Seq[Int]
  function hva_{n}__pg_node_values__0_pre(x0: Ref): Seq[Int]
  function hva_{n}__pf_seq_sum__2_post(x0: Seq[Int]): Int
}}

// well-formedness of the contract of C/C++ function `nodes_unroll` (a lemma over a predicate)
method {n}__wf(p_n__0: Ref) // cerastes:struct-types p_n__0=struct_0_node
  requires {WFN("p_n__0")}
  requires {Q(V)}
  requires {Q(Vp)}
  requires {RNG64(H(n, V))}
  requires {RNG64(H(n, Dv))}
  requires {fact2(V, H(n, V))}
  requires {fact2(Dv, H(n, Dv))}
  decreases
{{
  assert true ==> (p_n__0 == p_n__0)
  assert true ==> (p_n__0 == p_n__0)
  assert (true && ({V} == {Vp})) ==> (p_n__0 == p_n__0)
  assert (((true && ({V} == {Vp})) && (sq_len({V}) <= 2147483647)) && (!(sq_len({V}) == 0))) ==> ((0 <= 0) && (0 < sq_len({V})))
  assert (((true && ({V} == {Vp})) && (sq_len({V}) <= 2147483647)) && (!(sq_len({V}) == 0))) ==> {Q(V)}
  assert (((true && ({V} == {Vp})) && (sq_len({V}) <= 2147483647)) && (!(sq_len({V}) == 0))) ==> ((0 <= 1) && (1 <= sq_len({V})))
  assert (((true && ({V} == {Vp})) && (sq_len({V}) <= 2147483647)) && (!(sq_len({V}) == 0))) ==> {Q(Dv)}
  assert (((true && ({V} == {Vp})) && (sq_len({V}) <= 2147483647)) && (!(sq_len({V}) == 0))) ==> {noovf("(sq_at(" + V + ", 0) + " + H(n, Dv) + ")")}
}}
"""
body = HEAD.rstrip("\n") + "\n\n" + sumcat + "\n" + nodes
open(os.path.join(R, "d_wf.vpr"), "w").write(body)
