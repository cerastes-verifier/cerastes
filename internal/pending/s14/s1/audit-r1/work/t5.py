from m1 import *
f = F(R / "cout/w7_double.vpr"); r = f.r
try_("w7 base", f, r)
for pat in ("w_r_0 := false", "w_h_0 := null", "w_p_0 := null", "w_c_0 := null"):
    hits = [i for i, (t, _e) in enumerate(r) if t.strip() == pat]
    print(pat, len(hits))
    for i in hits: try_(f"w7 {pat} at row {i+1} dropped", f, r[:i] + r[i + 1:])
    gb = f.ix(GB)
    for i in hits: try_(f"w7 {pat} at row {i+1} moved before the give-back", f, move(r, i, i, gb))
for i, (t, _e) in enumerate(r):
    if re.match(r" *assert (forperm|\(+w_h_\d+ != null)", t): try_(f"w7 row {i+1} dropped: {t.strip()[:60]}", f, r[:i] + r[i + 1:])
