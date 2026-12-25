from m1 import *
def steps(f, n=0): return [(i, f.end(i)) for i, (t, _e) in enumerate(f.r) if re.match(r" *if \(v_\w+ != w_p_%d\) \{" % n, t)]
# what is still admitted of N1, and the exemptions as cover; a walk in a walk: inner give-back moved into the outer rows' block etc.
f = F(R / "d/d2_break_behind_inner.c23.vpr"); r = f.r
try_("d2 base", f, r)
gi = [(i, f.end(i)) for i, (t, _e) in enumerate(r) if re.match(r" *if \(w_r_1 && ", t)]
go = [(i, f.end(i)) for i, (t, _e) in enumerate(r) if re.match(r" *if \(w_r_0 && ", t)]
print("inner give-backs", [a + 1 for a, _ in gi], "outer", [a + 1 for a, _ in go], "outer steps", [a + 1 for a, _ in steps(f)])
for a, b in gi:
    try_(f"d2 inner give-back {a+1} dropped", f, r[:a] + r[b + 1:])
    e = f.ix(r"^  while") ; o = next(i for i in range(e, len(r)) if r[i][0].strip() == "{"); c = f.end(o)
    try_(f"d2 inner give-back {a+1} behind the outer loop", f, move(r, a, b, c + 2))
    try_(f"d2 inner give-back {a+1} behind the outer's own rows", f, move(r, a, b, c))
    try_(f"d2 inner give-back {a+1} at the method's end behind the rows", f, move(r, a, b, len(r) - 2))
s = steps(f)
for a, b in s:
    try_(f"d2 outer step {a+1} before the inner give-back", f, move(r, a, b, gi[0][0]))
for i, (t, _e) in enumerate(r):
    if re.match(r" *assert (forperm|\(+w_h_\d+ != null)", t): try_(f"d2 row {i+1} dropped: {t.strip()[:70]}", f, r[:i] + r[i + 1:])
# the give-back's guard reading the other walk's w_r
for a, _b in gi + go:
    g = r[a][0]; k = "w_r_1" if "w_r_1" in g else "w_r_0"; o = "w_r_0" if k == "w_r_1" else "w_r_1"
    try_(f"d2 give-back {a+1} asks {o}", f, r[:a] + [(g.replace(k, o), r[a][1])] + r[a + 1:])
x = f.ix(r"w_r_1 := true"); try_("d2 inner entry sets w_r_0", f, r[:x] + [(r[x][0].replace("w_r_1", "w_r_0"), [])] + r[x + 1:])
x = f.ix(r"w_r_1 := false", 1); try_("d2 the reset of w_r_1 atop the outer body dropped", f, r[:x] + r[x + 1:])
try_("d2 the reset of w_r_1 atop the outer body to the inner loop's front", f, move(r, x, x, f.ix(r"w_h_1 := v_")))
