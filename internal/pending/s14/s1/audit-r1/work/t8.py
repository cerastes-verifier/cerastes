from m1 import *
f = F(R / "cout/w8_leak_in_if.vpr"); r = f.r
try_("Q w8 base", f, r)
gi = [(i, f.end(i)) for i, (t, _e) in enumerate(r) if re.match(r" *if \(w_r_0 && ", t)]; a, b = gi[0]
x = [i for i, (t, _e) in enumerate(r) if re.fullmatch(r"    w_[hpc]_0 := null|    w_r_0 := false", t)]
print([i + 1 for i in x], a + 1, b + 1, f.ix(r"^    assert forperm t") + 1)
rows = f.ix(r"^    assert forperm t", 0, b)
try_("Q w8 resets right before the enclosing rows", f, move(r, x[0], x[-1], rows))
try_("Q w8 w_h reset right before the enclosing rows", f, move(r, x[0], x[0], rows))
try_("Q w8 resets before the give-back", f, move(r, x[0], x[-1], a))
