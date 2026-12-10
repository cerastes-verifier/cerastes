#!/usr/bin/env python3
import os, pickle, re, sys
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
B = os.path.join(R, "b")
exec(open(os.path.join(R, "tools/mk_b.py")).read().split("# ---- methods")[0])  # helpers, bl
bl2, parts = pickle.load(open(os.path.join(B, "parts.pkl"), "rb"))
# the variant: argv[1] = name of a variant (see VARIANTS at the bottom)
variant = sys.argv[1] if len(sys.argv) > 1 else "ok"
WFP = lambda p: "((%s == null) || (((%s == loc(block_of(%s), offset_of(%s))) && (0 <= offset_of(%s))) && (offset_of(%s) <= len(block_of(%s)))))" % ((p,) * 7)
WFS = lambda p: "(%s && (((%s != null) && (offset_of(%s) < len(block_of(%s)))) ==> (len(member(%s, 0)) == 1)))" % (WFP(p), p, p, p, p)
WFN = lambda p: "(%s && (((%s != null) && (offset_of(%s) < len(block_of(%s)))) ==> ((len(member(%s, 0)) == 1) && (len(member(%s, 1)) == 1))))" % (WFP(p), p, p, p, p, p)
# ---- dispose
d = bl2[13]
L = d.split("\n")
a = next(i for i, l in enumerate(L) if l == "  v_n__1 := t__0")
b = next(i for i, l in enumerate(L) if l.startswith("  assert ((v_s__0 == null) ||") and i > next(j for j, m in enumerate(L) if m == "  label l_brk__1"))
pre = L[:a + 1]
tail = L[b:]
mid = ["  assert perm(P_nodes__1(v_n__1)) >= write", "  unfold acc(P_nodes__1(v_n__1), write)", "  assert (v_n__1 != null) ==> (perm(lvloc(block_of(v_n__1)).lv) > none)"]
dl = "\n".join(pre + mid + tail).replace("v_n__1", "v_head__1")
dl = dl.replace("  var v_next__2: Ref\n", "").replace("  var t__1: Ref\n", "")
dl = rep_line(dl, "requires ((p_s__0 != null) && acc(P_stack__3(p_s__0), write))", "requires %s && (%s == sq_empty())" % (STK("p_s__0"), SV("p_s__0")))
dispose = dl
# ---- main
def rowsS(v, getter_row):
    r = ["  assert %s" % WFS(v), "  assert perm(P_stack__3(%s)) >= write" % v, "  assert %s != null" % v,
         "  assert perm(lvloc(block_of(%s)).lv) == write" % v, "  assert (%s != null) ==> (perm(lvloc(block_of(%s)).lv) > none)" % (v, v)]
    if getter_row:
        r.append("  assert perm(P_stack__3(%s)) > none" % v)
    return r
v = "v_s__0"
M = ["// C/C++ function `main`", "method f_main__11() returns (res: Int)", "  ensures ((-2147483648) <= res) && (res <= 2147483647)", "  decreases", "{",
     "  var v_s__0: Ref", "  var v_sum__1: Int", "  var v_result1__2: Int", "  var v_result2__3: Int",
     "  var t__0: Ref", "  var t__1: Int", "  var t__2: Int", "  var t__3: Int", "  var t__4: Int",
     "  t__0 := f_create_stack__4()", "  assert (t__0 != null) ==> (perm(lvloc(block_of(t__0)).lv) > none)", "  v_s__0 := t__0"]
M += rowsS(v, True) + ["  assert true && (sq_len(%s) < 2147483647)" % SV(v), "  f_stack_push__8(v_s__0, 10)"]
M += rowsS(v, True) + ["  assert true && (sq_len(%s) < 2147483647)" % SV(v), "  f_stack_push__8(v_s__0, 20)"]
M += rowsS(v, False) + ["  t__1 := f_stack_get_sum__7(v_s__0)", "  v_sum__1 := t__1"]
E0 = "sq_empty()"
E1 = "sq_cat(sq_one(10), sq_empty())"
E2 = "sq_cat(sq_one(20), sq_cat(sq_one(10), sq_empty()))"
def step(e, val):
    return ["  assert %s" % SQIN(e), "  assert ((pf_seq_sum__2(%s) == %d) ? 1 : 0) != 0" % (e, val)]
STEPS = {
 "ok": [],
 "steps3": step(E0, 0) + step(E1, 10) + step(E2, 30),
 "steps2": step(E1, 10) + step(E2, 30),
 "steps1": step(E2, 30),
}
M += STEPS.get(variant, [])
M += ["  assert ((v_sum__1 == 30) ? 1 : 0) != 0"]
M += rowsS(v, True) + ["  assert true && (0 < sq_len(%s))" % SV(v), "  t__2 := f_stack_pop__9(v_s__0)", "  v_result1__2 := t__2", "  assert ((v_result1__2 == 20) ? 1 : 0) != 0"]
M += rowsS(v, True) + ["  assert true && (0 < sq_len(%s))" % SV(v), "  t__3 := f_stack_pop__9(v_s__0)", "  v_result2__3 := t__3", "  assert ((v_result2__3 == 10) ? 1 : 0) != 0"]
M += rowsS(v, True) + ["  assert true && (%s == sq_empty())" % SV(v), "  f_stack_dispose__10(v_s__0)", "  res := 0", "  goto l_end", "  assert false", "  label l_end",
      "  assert forperm t: Ref [t.tok] :: false", "  assert forperm x: Ref [P_nodes__1(x)] :: false", "  assert forperm x: Ref [P_stack__3(x)] :: false", "}"]
main = "\n".join(M)
# ---- wf blocks
def hva(name, inputs):  # a domain with its functions
    return "// cerastes:domain-ok 0061\ndomain Hvq_%s {\n%s\n}" % (name, "\n".join("  function %s" % f for f in inputs))
RNG64 = lambda x: "(((-9223372036854775808) <= %s) && (%s <= 9223372036854775807))" % (x, x)
def ens_sum(arg): # fact (ii): seq_sum's written ensures over the ghost
    return "(2147483647 < sq_len(%s)) || (((((-2147483647) - 1) * sq_len(%s)) <= %s) && (%s <= (2147483647 * sq_len(%s))))"

wf = []
def sqin(x): return SQIN(x)
MIN1 = "((-2147483647) - 1)"
def noovf(e): return "(!((%s < (-9223372036854775808)) || (9223372036854775807 < %s)))" % (e, e)
# node_values getter
A = "hva_pg_node_values__0__pg_node_values__0_pre(hv_0_m0_pre)"
wf.append(hva("pg_node_values__0", ["hva_pg_node_values__0__pg_node_values__0_pre(x0: Ref): Seq[Int]"]))
wf.append(f"""// well-formedness of the contract of C/C++ function `node_values`
method pg_node_values__0__wf(p_n__0: Ref, res: Seq[Int], hv_0_m0_pre: Ref) // cerastes:struct-types p_n__0=struct_0_node
  requires {WFN("p_n__0")}
  requires {sqin("res")}
  requires (p_n__0 != null) ==> {WFN("hv_0_m0_pre")}
  requires {sqin(A)}
  requires (p_n__0 != null) ==> (sq_len({A}) < 2147483647)
  decreases
{{
  // the body has no operation with an obligation: sq_one of an int cell, sq_cat
  assert (p_n__0 != null) ==> {sqin("sq_cat(sq_one(0), " + A + ")")}
}}""")
B2 = "hva_pg_stack_values__1__pg_node_values__0_pre(hv_0_m0_pre)"
wf.append(hva("pg_stack_values__1", ["hva_pg_stack_values__1__pg_node_values__0_pre(x0: Ref): Seq[Int]"]))
wf.append(f"""// well-formedness of the contract of C/C++ function `stack_values`
method pg_stack_values__1__wf(p_s__0: Ref, res: Seq[Int], hv_0_m0_pre: Ref) // cerastes:struct-types p_s__0=struct_1_stack
  requires {WFS("p_s__0")}
  requires {sqin("res")}
  requires {WFN("hv_0_m0_pre")}
  requires {sqin(B2)}
  decreases
{{
  // the contract has nothing that can be undefined
}}""")
# seq_sum: the definition check (item 9): the rows of its body and of its ensures, under the body's path condition
G = "(!((sq_len(p_s__0) == 0) || (2147483647 < sq_len(p_s__0))))"
H = "hva_pf_seq_sum__2__pf_seq_sum__2_pre(sq_drop(p_s__0, 1))"
D1 = "sq_drop(p_s__0, 1)"
LEN = "sq_len(p_s__0)"
wf.append(hva("pf_seq_sum__2", ["hva_pf_seq_sum__2__pf_seq_sum__2_pre(x0: Seq[Int]): Int"]))
wf.append(f"""// well-formedness of the contract of C/C++ function `seq_sum` (its definition check)
method pf_seq_sum__2__wf(p_s__0: Seq[Int], res: Int)
  requires {sqin("p_s__0")}
  requires {RNG64("res")}
  requires {RNG64(H)}
  requires {sqin(D1)} ==> ((2147483647 < sq_len({D1})) || ((({MIN1} * sq_len({D1})) <= {H}) && ({H} <= (2147483647 * sq_len({D1})))))
  decreases
{{
  assert {G} ==> ((0 <= 0) && (0 < {LEN}))
  assert {G} ==> ((0 <= 1) && (1 <= {LEN}))
  assert {G} ==> {sqin(D1)}
  assert {G} ==> {noovf("(sq_at(p_s__0, 0) + " + H + ")")}
  assert (!(2147483647 < {LEN})) ==> ({LEN} <= 18446744073709551615)
  assert (!(2147483647 < {LEN})) ==> {noovf("(" + MIN1 + " * " + LEN + ")")}
  assert (!(2147483647 < {LEN})) ==> ({LEN} <= 18446744073709551615)
  assert ((!(2147483647 < {LEN})) && (({MIN1} * {LEN}) <= res)) ==> {noovf("(2147483647 * " + LEN + ")")}
}}""")
# the SQ rows of an application of seq_sum to a ghost
def sumfact(ghost):
    return f"(2147483647 < sq_len({ghost})) || ((({MIN1} * sq_len({ghost})) <= hva_SUM({ghost})) && (hva_SUM({ghost}) <= (2147483647 * sq_len({ghost}))))"
# create_stack
wf.append(hva("f_create_stack__4", ["hva_f_create_stack__4__pg_stack_values__1_post(x0: Ref): Seq[Int]"]))
wf.append(f"""// well-formedness of the contract of C/C++ function `create_stack`
method f_create_stack__4__wf(res: Ref) // cerastes:struct-types res=struct_1_stack
  requires {WFS("res")}
  requires {sqin("hva_f_create_stack__4__pg_stack_values__1_post(res)")}
  decreases
{{
  assert (res != null) ==> (res == res)
}}""")
# nodes_get_sum
NP = "hva_f_nodes_get_sum__6__pg_node_values__0_post(p_n__0)"
NQ = "hva_f_nodes_get_sum__6__pg_node_values__0_pre(p_n__0)"
NS = f"hva_f_nodes_get_sum__6__pf_seq_sum__2_post({NP})"
wf.append(hva("f_nodes_get_sum__6", ["hva_f_nodes_get_sum__6__pg_node_values__0_post(x0: Ref): Seq[Int]", "hva_f_nodes_get_sum__6__pg_node_values__0_pre(x0: Ref): Seq[Int]", "hva_f_nodes_get_sum__6__pf_seq_sum__2_post(x0: Seq[Int]): Int"]))
wf.append(f"""// well-formedness of the contract of C/C++ function `nodes_get_sum`
method f_nodes_get_sum__6__wf(p_n__0: Ref, res: Int) // cerastes:struct-types p_n__0=struct_0_node
  requires {WFN("p_n__0")}
  requires {RNG64("res")}
  requires {sqin(NP)}
  requires {sqin(NQ)}
  requires {RNG64(NS)}
  requires {sqin(NP)} ==> ({sumfact(NP).replace("hva_SUM(" + NP + ")", NS)})
  decreases
{{
  assert true ==> (p_n__0 == p_n__0)
  assert true ==> (p_n__0 == p_n__0)
  assert (true && ({NP} == {NQ})) ==> {sqin(NP)}
  assert (true && ({NP} == {NQ})) ==> (p_n__0 == p_n__0)
}}""")
# stack_get_sum
SP = "hva_f_stack_get_sum__7__pg_stack_values__1_post(p_s__0)"
SQ = "hva_f_stack_get_sum__7__pg_stack_values__1_pre(p_s__0)"
SS = f"hva_f_stack_get_sum__7__pf_seq_sum__2_post({SP})"
wf.append(hva("f_stack_get_sum__7", ["hva_f_stack_get_sum__7__pg_stack_values__1_post(x0: Ref): Seq[Int]", "hva_f_stack_get_sum__7__pg_stack_values__1_pre(x0: Ref): Seq[Int]", "hva_f_stack_get_sum__7__pf_seq_sum__2_post(x0: Seq[Int]): Int"]))
wf.append(f"""// well-formedness of the contract of C/C++ function `stack_get_sum`
method f_stack_get_sum__7__wf(p_s__0: Ref, res: Int) // cerastes:struct-types p_s__0=struct_1_stack
  requires {WFS("p_s__0")}
  requires {RNG64("res")}
  requires {sqin(SP)}
  requires {sqin(SQ)}
  requires {RNG64(SS)}
  requires {sqin(SP)} ==> ({sumfact(SP).replace("hva_SUM(" + SP + ")", SS)})
  decreases
{{
  assert ((p_s__0 != null) && (p_s__0 != null)) ==> (p_s__0 == p_s__0)
  assert ((p_s__0 != null) && (p_s__0 != null)) ==> (p_s__0 == p_s__0)
  assert (((p_s__0 != null) && (p_s__0 != null)) && ({SP} == {SQ})) ==> {sqin(SP)}
  assert (((p_s__0 != null) && (p_s__0 != null)) && ({SP} == {SQ})) ==> (p_s__0 == p_s__0)
}}""")
# stack_push
PQ = "hva_f_stack_push__8__pg_stack_values__1_pre(p_s__0)"
PP = "hva_f_stack_push__8__pg_stack_values__1_post(p_s__0)"
wf.append(hva("f_stack_push__8", [f"hva_f_stack_push__8__pg_stack_values__1_pre(x0: Ref): Seq[Int]", "hva_f_stack_push__8__pg_stack_values__1_post(x0: Ref): Seq[Int]"]))
wf.append(f"""// well-formedness of the contract of C/C++ function `stack_push`
method f_stack_push__8__wf(p_s__0: Ref, p_value__1: Int) // cerastes:struct-types p_s__0=struct_1_stack
  requires {WFS("p_s__0")}
  requires ((-2147483648) <= p_value__1) && (p_value__1 <= 2147483647)
  requires {sqin(PQ)}
  requires {sqin(PP)}
  decreases
{{
  assert (p_s__0 != null) ==> (p_s__0 == p_s__0)
  assert (((p_s__0 != null) && (sq_len({PQ}) < 2147483647)) && (p_s__0 != null)) ==> (p_s__0 == p_s__0)
  assert (((p_s__0 != null) && (sq_len({PQ}) < 2147483647)) && (p_s__0 != null)) ==> (((-2147483648) <= p_value__1) && (p_value__1 <= 2147483647))
}}""")
# stack_pop
OQ = "hva_f_stack_pop__9__pg_stack_values__1_pre(p_s__0)"
OP = "hva_f_stack_pop__9__pg_stack_values__1_post(p_s__0)"
wf.append(hva("f_stack_pop__9", ["hva_f_stack_pop__9__pg_stack_values__1_pre(x0: Ref): Seq[Int]", "hva_f_stack_pop__9__pg_stack_values__1_post(x0: Ref): Seq[Int]"]))
PC = f"(((p_s__0 != null) && (0 < sq_len({OQ}))) && (p_s__0 != null))"
wf.append(f"""// well-formedness of the contract of C/C++ function `stack_pop`
method f_stack_pop__9__wf(p_s__0: Ref, res: Int) // cerastes:struct-types p_s__0=struct_1_stack
  requires {WFS("p_s__0")}
  requires ((-2147483648) <= res) && (res <= 2147483647)
  requires {sqin(OQ)}
  requires {sqin(OP)}
  decreases
{{
  assert (p_s__0 != null) ==> (p_s__0 == p_s__0)
  assert {PC} ==> (p_s__0 == p_s__0)
  assert {PC} ==> ((0 <= 1) && (1 <= sq_len({OQ})))
  assert {PC} ==> ((0 <= 0) && (0 < sq_len({OQ})))
}}""")
# stack_dispose
DQ = "hva_f_stack_dispose__10__pg_stack_values__1_pre(p_s__0)"
wf.append(hva("f_stack_dispose__10", ["hva_f_stack_dispose__10__pg_stack_values__1_pre(x0: Ref): Seq[Int]"]))
wf.append(f"""// well-formedness of the contract of C/C++ function `stack_dispose`
method f_stack_dispose__10__wf(p_s__0: Ref) // cerastes:struct-types p_s__0=struct_1_stack
  requires {WFS("p_s__0")}
  requires {sqin(DQ)}
  decreases
{{
  assert (p_s__0 != null) ==> (p_s__0 == p_s__0)
}}""")
# ---- assemble: header blocks 0-4 (predicate nodes patched by the global substitution), prelude, getters, seq_sum, methods, library blocks, wf
out = []
out += bl2[0:5]
out.append(parts["prelude"])
out.append(parts["getters"])
out.append(parts["sumfn"])
out += [parts["create"], parts["nsum"], parts["ssum"], parts["push"], parts["pop"], dispose, main]
out += bl2[15:20]
out += wf
out += bl2[37:42]
text = "\n\n".join(out) + "\n"
if variant == "ok":
    pass
open(os.path.join(B, "b_%s.vpr" % variant), "w").write(text)
print("wrote", variant, len(text))
