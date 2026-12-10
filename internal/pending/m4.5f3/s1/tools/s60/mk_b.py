#!/usr/bin/env python3
"""Build s60 (b): sum_full.c whole in emitted form, from the real emitted tests/memory/verifast/sum.c (b/sum_real.vpr)."""
import re, os, sys
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
B = os.path.join(R, "b")
s = open(os.path.join(B, "sum_real.vpr")).read()
s = s.replace('pg_nodes_count__0', 'pg_node_values__0').replace('pg_stack_count__2', 'pg_stack_values__1')
s = re.sub(r'(\(\((\w+) == \2\) \? pg_\w+\(\2\)) : 0\)', r'\1 : sq_empty())', s)
s = re.sub(r'\((\w+) == \1\) \? pg_node_values__0\(\1\) : 0', r'((\1 == \1) ? pg_node_values__0(\1) : sq_empty())', s)
# the length clause (item 3): g(next) < INT_MAX over an integer getter becomes sq_len(g(next)) < INT_MAX
PAR = r'(?:[^()]|\((?:[^()]|\([^()]*\))*\))*'
s = re.sub(r'(pg_node_values__0\(' + PAR + r'\)) < 2147483647', r'sq_len(\1) < 2147483647', s)
bl = s.split('\n\n')
IMIN, IMAX = "(-2147483648)", "2147483647"
def NV(x): return "((%s == %s) ? pg_node_values__0(%s) : sq_empty())" % (x, x, x)
def SV(x): return "((%s == %s) ? pg_stack_values__1(%s) : sq_empty())" % (x, x, x)
def SQIN(x): return "sq_in(%s, %s, %s)" % (x, IMIN, IMAX)
def rep(text, a, b, count=1):
    assert text.count(a) == count, (a, text.count(a))
    return text.replace(a, b)
def rep_line(text, startswith, new, count=1):
    L = text.split("\n")
    idx = [i for i, l in enumerate(L) if l.lstrip().startswith(startswith)]
    assert len(idx) == count, (startswith, idx)
    for i in idx:
        ind = L[i][:len(L[i]) - len(L[i].lstrip())]
        L[i] = ind + new
    return "\n".join(L)
def block(i): return bl[i]
LV = lambda p: "acc(lvloc(block_of(%s)).lv, write)" % p
STK = lambda p: "(((%s != null) && acc(P_stack__3(%s), write)) && %s)" % (p, p, LV(p))
NOD = lambda p: "(acc(P_nodes__1(%s), write) && ((%s != null) ==> %s))" % (p, p, LV(p))
prelude = open(os.path.join(R, "prelude.vpr")).read().rstrip("\n")
fix = open(os.path.join(R, "fixtures/s60_a_prelude_fns.vpr")).read()
def grab(src, start, end_marker=None):
    i = src.index(start)
    j = src.index("\n\n", i)
    return src[i:j]
getters = grab(fix, "// C/C++ function `node_values`") + "\n\n" + grab(fix, "// C/C++ function `stack_values`")
getters = getters.replace("pg_stack_values__1", "pg_stack_values__1")
SUMFN = """// C/C++ function `seq_sum` (a `pure` function over a sequence, total: its length guard is inside its body, no `requires`)
function pf_seq_sum__2(p_s__0: Seq[Int]): Int // cerastes:result -9223372036854775808 9223372036854775807
  requires sq_in(p_s__0, (-2147483648), 2147483647)
  ensures (2147483647 < sq_len(p_s__0)) || ((((-2147483647) - 1) * sq_len(p_s__0)) <= result) && (result <= (2147483647 * sq_len(p_s__0)))
  decreases sq_len(p_s__0)
{
  ((sq_len(p_s__0) == 0) || (2147483647 < sq_len(p_s__0))) ? 0 : (sq_at(p_s__0, 0) + 
  pf_seq_sum__2(sq_drop(p_s__0, 1)))
}"""
SUMFN = SUMFN.replace("(2147483647 < sq_len(p_s__0)) || ((((-2147483647) - 1) * sq_len(p_s__0)) <= result) && (result <= (2147483647 * sq_len(p_s__0)))",
                      "(2147483647 < sq_len(p_s__0)) || (((((-2147483647) - 1) * sq_len(p_s__0)) <= result) && (result <= (2147483647 * sq_len(p_s__0))))")
PSUM = lambda a: "pf_seq_sum__2(%s)" % a
# ---- methods
create = block(7)
create = rep(create, "pg_stack_values__1(res) : sq_empty()) == 0)", "pg_stack_values__1(res) : sq_empty()) == sq_empty())", 2)
nsum = block(9)
nsum = rep_line(nsum, "ensures (((acc(P_nodes__1(p_n__0), write)", "ensures ((%s && (%s == old(%s))) && (res == %s))" % (NOD("p_n__0"), NV("p_n__0"), NV("p_n__0"), PSUM(NV("p_n__0"))))
nsum = rep_line(nsum, "decreases", "decreases sq_len(%s)" % NV("p_n__0"))
nsum = rep_line(nsum, "assert ((true && (((p_n__0 == p_n__0)", "assert (true && (%s == old(%s))) && (res == %s)" % (NV("p_n__0"), NV("p_n__0"), PSUM(NV("p_n__0"))))
ssum = block(10)
ssum = rep_line(ssum, "ensures (((p_s__0 != null) && acc(P_stack__3(p_s__0), write))", "ensures (%s && (%s == old(%s))) && (res == %s)" % (STK("p_s__0"), SV("p_s__0"), SV("p_s__0"), PSUM(SV("p_s__0"))))
ssum = rep_line(ssum, "assert true && (", "assert (true && (%s == old(%s))) && (res == %s)" % (SV("p_s__0"), SV("p_s__0"), PSUM(SV("p_s__0"))))
push = block(11)
push = rep_line(push, "requires (((p_s__0 != null) && acc(P_stack__3(p_s__0), write))", "requires %s && (sq_len(%s) < 2147483647)" % (STK("p_s__0"), SV("p_s__0")))
push = rep_line(push, "ensures (((p_s__0 != null) && acc(P_stack__3(p_s__0), write))", "ensures %s && (%s == sq_cat(sq_one(p_value__1), old(%s)))" % (STK("p_s__0"), SV("p_s__0"), SV("p_s__0")))
push = rep_line(push, "assert true && (", "assert true && (%s == sq_cat(sq_one(p_value__1), old(%s)))" % (SV("p_s__0"), SV("p_s__0")))
pop = block(12)
pop = rep_line(pop, "requires (((p_s__0 != null) && acc(P_stack__3(p_s__0), write))", "requires %s && (0 < sq_len(%s))" % (STK("p_s__0"), SV("p_s__0")))
pop = rep_line(pop, "ensures (((p_s__0 != null) && acc(P_stack__3(p_s__0), write))", "ensures (%s && (%s == sq_drop(old(%s), 1))) && (res == sq_at(old(%s), 0))" % (STK("p_s__0"), SV("p_s__0"), SV("p_s__0"), SV("p_s__0")))
pop = rep_line(pop, "assert true && (", "assert (true && (%s == sq_drop(old(%s), 1))) && (res == sq_at(old(%s), 0))" % (SV("p_s__0"), SV("p_s__0"), SV("p_s__0")))
open(os.path.join(B, "parts.py"), "w").write("")
parts = dict(create=create, nsum=nsum, ssum=ssum, push=push, pop=pop, prelude=prelude, getters=getters, sumfn=SUMFN)
import pickle
pickle.dump((bl, parts), open(os.path.join(B, "parts.pkl"), "wb"))
print("ok")
