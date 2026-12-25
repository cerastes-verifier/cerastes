from m1 import *
f = F(D / "inner_return.vpr"); r = f.r
la = f.ix(r"^  label l_ret__"); st = f.ix(r"^  if \(v_n__0 != w_p_0\)", 0, la); se = f.end(st); go = f.ix(r"^  if \(w_r_0 && ", 0, la); oe = f.end(go)
try_("inner_return landing step behind the give-back", f, move(r, st, se + 1, oe + 1))
try_("inner_return landing step doubled", f, ins(r, se + 2, r[st:se + 2]))
try_("inner_return landing give-back doubled", f, ins(r, oe + 1, r[go:oe + 1]))
g = f.ix(r"^ *goto l_ret__")
try_("inner_return landing step moved into the inner loop", f, move(r, st, se + 1, g))
