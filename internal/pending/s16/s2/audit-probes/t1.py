import sys; sys.dont_write_bytecode = True
sys.path.insert(0, "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s2/audit-l5")
from both import *
g = "(!(p_s__0 == null))"
x, y, z = "loc(member(p_s__0, 0), 0)", "loc(member(p_s__0, 1), 0)", "loc(member(p_s__0, 2), 0)"
cell = "(p_p__1 == res)"
cond2 = f"{g} && ((res == {x}) || (res == {y}))"
cond3 = f"{g} && ((res == {x}) || (res == {y}) || (res == {z}))"
cov2 = cond2
cov2c = f"{cell} || ({cond2})"
cov3 = cond3
cov1 = f"{g} && (res == {x})"
cov1c = f"{cell} || ({cov1})"
chain2 = f"((res == {x}) ? {x}.v_int : {y}.v_int)"
chain3 = f"((res == {x}) ? {x}.v_int : ((res == {y}) ? {y}.v_int : {z}.v_int))"
rd = lambda c, ch, last="res.v_int": f"((({c}) ? {ch} : {last}) == 5)"
covers = {"none": None, "cell": cell, "one": cov1, "one+cell": cov1c, "two": cov2, "two+cell": cov2c, "three": cov3}
cases = {
 "right2": rd(cond2, chain2),
 "whole->framing x": f"(((res == {x}) ? {x}.v_int : 0) == 5)",
 "whole->framing y": f"(((res == {y}) ? {y}.v_int : 0) == 5)",
 "whole->framing under c": f"(((p_c__2 != 0) ? {x}.v_int : ((res == {x}) ? {x}.v_int : 0)) == 5)",
 "whole->G?x:framing": f"(({g} ? {x}.v_int : ((res == {x}) ? {x}.v_int : 0)) == 5)",
 "whole->cond2?x:framing": f"((({cond2}) ? {x}.v_int : ((res == {x}) ? {x}.v_int : 0)) == 5)",
 "last arm const": rd(cond2, f"((res == {x}) ? {x}.v_int : 0)"),
 "last arm const, else 0": rd(cond2, f"((res == {x}) ? {x}.v_int : 0)", "0"),
 "else 0": rd(cond2, chain2, "0"),
 "else framing": rd(cond2, chain2, f"((res == {x}) ? {x}.v_int : 0)"),
 "link dropped x": rd(cond2, f"{x}.v_int"),
 "link dropped y": rd(cond2, f"{y}.v_int"),
 "leaf swapped": rd(cond2, f"((res == {x}) ? {y}.v_int : {x}.v_int)"),
 "leaf swapped2": rd(cond2, f"((res == {y}) ? {x}.v_int : {y}.v_int)"),
 "cond with cell": rd(f"{cell} || ({cond2})", chain2),
 "cond cell only": rd(cell, chain2),
 "cond c": rd("p_c__2 != 0", chain2),
 "cond true": rd("true", chain2),
 "field changed chain": rd(cond2, f"((res == {x}) ? {x}.v_schar : {y}.v_schar)"),
 "field changed last": rd(cond2, chain2, "res.v_schar"),
 "field changed one": rd(cond2, f"((res == {x}) ? {x}.v_int : {y}.v_schar)"),
 "then cell": rd(cond2, "p_p__1.v_int"),
 "then const": rd(cond2, "6"),
 "then framing-link": rd(cond2, f"((res == {x}) ? {x}.v_int : 0)"),
 "cond c, then framing-link": rd("p_c__2 != 0", f"((res == {x}) ? {x}.v_int : 0)"),
 "cond c, then x": rd("p_c__2 != 0", f"{x}.v_int"),
 "cond c, then y": rd("p_c__2 != 0", f"{y}.v_int"),
 "cond cell, then x": rd(cell, f"{x}.v_int"),
 "cond cell||one, then x": rd(f"{cell} || ({cov1})", f"{x}.v_int"),
 "cond G only, then x": rd(g, f"{x}.v_int"),
 "cond G&&c, then x": rd(f"{g} && (p_c__2 != 0)", f"{x}.v_int"),
 "cond one, then x": rd(cov1, f"{x}.v_int"),
 "cond one, then y": rd(cov1, f"{y}.v_int"),
 "cond res==x reversed, then x": rd(f"{g} && ({x} == res)", f"{x}.v_int"),
 "cond2, chain framing tail nested": rd(cond2, f"((res == {x}) ? {x}.v_int : ((p_c__2 != 0) ? {x}.v_int : 0))"),
 "c ? framing(x) : chainless res": f"(((p_c__2 != 0) ? ((res == {x}) ? {x}.v_int : 0) : res.v_int) == 5)",
 "framing x with tail y-link": f"(((res == {x}) ? {x}.v_int : ((res == {y}) ? {y}.v_int : 0)) == 5)",
 "framing C?x : (res==y?y:0)": f"(((p_c__2 != 0) ? {x}.v_int : ((res == {y}) ? {y}.v_int : 0)) == 5)",
 "res==x ? y : 0": f"(((res == {x}) ? {y}.v_int : 0) == 5)",
 "res==x ? x : false-as-int": f"(((res == {x}) ? {x}.v_int : false) == 5)",
 "res==x ? x.v_ptr : 0": f"(((res == {x}) ? {x}.v_ptr_int : 0) == null)",
 "res==x ? x : (0)": f"(((res == {x}) ? {x}.v_int : (0)) == 5)",
 "res==x ? x : 0 + 0": f"(((res == {x}) ? {x}.v_int : (0 + 0)) == 5)",
 "res==x ? x : -1": f"(((res == {x}) ? {x}.v_int : (-1)) == 5)",
 "res==x ? x : 5": f"(((res == {x}) ? {x}.v_int : 5) == 5)",
 "res==x ? x : (true ? x : 0)": f"(((res == {x}) ? {x}.v_int : (true ? {x}.v_int : 0)) == 5)",
 "res==x ? x : (false ? x : 0)": f"(((res == {x}) ? {x}.v_int : (false ? {x}.v_int : 0)) == 5)",
 "res==x ? x : (res==y ? x : 0)": f"(((res == {x}) ? {x}.v_int : ((res == {y}) ? {x}.v_int : 0)) == 5)",
 "cond2 ? x : 0 (no res arm)": f"((({cond2}) ? {x}.v_int : 0) == 5)",
 "cond2 ? (res==x?x:0) : 0": f"((({cond2}) ? ((res == {x}) ? {x}.v_int : 0) : 0) == 5)",
 "user c?1:*r": "(((p_c__2 != 0) ? 1 : res.v_int) == 5)",
 "user c?1:routed": f"(((p_c__2 != 0) ? 1 : (({cond2}) ? {chain2} : res.v_int)) == 5)",
 "right3": rd(cond3, chain3),
 "3: link dropped mid": rd(cond3, f"((res == {x}) ? {x}.v_int : {z}.v_int)"),
 "3: last const": rd(cond3, f"((res == {x}) ? {x}.v_int : ((res == {y}) ? {y}.v_int : 0))"),
 "3: whole -> framing": f"(((res == {x}) ? {x}.v_int : 0) == 5)",
}
import collections
tab = collections.defaultdict(dict)
for cl, text in cases.items():
    for cn, cov in covers.items():
        h, n = rr(text, cov)
        tab[cl][cn] = ("C" if any("CRASH" in s for s in h) else "R" if h else "-") + ("C" if any("CRASH" in s for s in n) else "R" if n else "-")
print("cells: HEAD,patched; R refused, - clean, C crash.   R- = regression")
print(f"{'case':34}" + "".join(f"{c:>10}" for c in covers))
for cl in cases:
    print(f"{cl:34}" + "".join(f"{tab[cl][c]:>10}" for c in covers))
