import sys, m1, importlib
sys.path.insert(0, str(m1.R / "k3p/scripts")); del sys.modules["lint_viper"]; m1.L = importlib.import_module("lint_viper"); print(m1.L.__file__)
from m1 import *
f = F(R / "d/d1_return_behind_inner.c23.vpr"); r = f.r
try_("P d1 base", f, r)
la = f.ix(r"^  label l_ret__"); st = f.ix(r"^  if \(v_t__0 != w_p_0\)", 0, la); se = f.end(st); gi = f.ix(r"^  if \(w_r_1 && ", 0, la); ge = f.end(gi); go = f.ix(r"^  if \(w_r_0 && ", 0, la); oe = f.end(go)
try_("P d1 landing step and w_c dropped", f, r[:st] + r[se + 2:])
try_("P d1 landing step dropped, w_c kept", f, r[:st] + r[se + 1:])
try_("P d1 landing w_c dropped", f, r[:se + 1] + r[se + 2:])
try_("P d1 landing step before the inner give-back", f, move(r, st, se + 1, gi))
try_("P d1 landing step behind the outer give-back", f, move(r, st, se + 1, oe + 1))
try_("P d1 landing inner give-back dropped", f, r[:gi] + r[ge + 1:])
try_("P d1 landing outer give-back twice", f, ins(r, oe + 1, r[go:oe + 1]))
g = f.ix(r"^ *goto l_ret__"); ind = "      "
try_("P d1 step at the jump and in the landing", f, ins(r, g, [(ind + t.strip() if t.strip() else t, e) for t, e in r[st:se + 2]]))
