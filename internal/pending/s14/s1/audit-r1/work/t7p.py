import sys, m1, importlib
sys.path.insert(0, str(m1.R / "k3p/scripts")); del sys.modules["lint_viper"]; m1.L = importlib.import_module("lint_viper")
from m1 import *
f = F(R / "d/d2_break_behind_inner.c23.vpr"); r = f.r
gi = [(i, f.end(i)) for i, (t, _e) in enumerate(r) if re.match(r" *if \(w_r_1 && ", t)]
a, b = gi[1]
for g in ("w_r_1 := false", "w_h_1 := null", "w_c_1 := null", "w_p_1 := null"):
    x = f.ix("^    " + re.escape(g))
    try_(f"R d2 `{g}` moved right before the inner give-back at the place", f, move(r, x, x, a))
    try_(f"R d2 `{g}` moved right behind the inner give-back at the place", f, move(r, x, x, b + 1))
    y = f.ix("^  " + re.escape(g)); top = f.ix(r"^  while")
    print("   method start", y + 1)
# four of them together, behind the give-back and before the outer's rows
xs = [f.ix("^    " + re.escape(g)) for g in ("w_h_1 := null", "w_p_1 := null", "w_c_1 := null", "w_r_1 := false")]
try_("R d2 all four resets moved before the inner give-back", f, move(r, xs[0], xs[-1], a))
f = F(R / "cout/w5_two_walks_if.vpr"); r = f.r
x = f.ix(r"^  w_r_0 := false"); e = f.ix(r"^  goto l_end")
try_("R w5 the method's `w_r_0 := false` moved behind the walk's if", f, move(r, x, x, e))
