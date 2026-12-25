from m1 import *
def steps(f): return [(i, f.end(i)) for i, (t, _e) in enumerate(f.r) if re.match(r" *if \(v_\w+ != w_p_\d+\) \{", t)]
def gbs(f): return [(i, f.end(i)) for i, (t, _e) in enumerate(f.r) if re.match(r" *if \(w_r_\d+ && ", t)]
# S2: gotos out of the walk; N1 forms
for n in ("a4_break", "a5_return", "inner_return", "n1_rounds", "c4_two_walks"):
    f = F(D / (n + ".vpr")); r = f.r; st = steps(f); gb = gbs(f)
    body = f.ix(r"^ *w_p_0 := v_") ; ind = re.match(" *", r[body][0]).group(0)
    end = f.ix(r"^  goto l_end", -1); le = f.ix(r"^  label l_end")
    for lab in ("l_end", "l_cont__1", "l_user_x__1", "l_brk__9", "l_ret__9", "l_sw__1"):
        try_(f"{n} goto {lab} in the walk", f, ins(r, body + 1, [(ind + "if (v_n__0 == null) {", []), (ind + "  goto " + lab, []), (ind + "}", [])]))
        try_(f"{n} goto {lab} in the walk, its label behind the loop", f, ins(ins(r, gb[-1][1] + 1, [("  label " + lab, [])]), body + 1, [(ind + "if (v_n__0 == null) {", []), (ind + "  goto " + lab, []), (ind + "}", [])]))
    for a, b in gb:
        i2 = re.match(" *", r[a][0]).group(0)
        try_(f"{n} giveback {a+1} dropped", f, r[:a] + r[b + 1:])
        try_(f"{n} giveback {a+1} twice", f, ins(r, b + 1, r[a:b + 1]))
        try_(f"{n} giveback {a+1} under true", f, r[:a] + [(i2 + "if (true) {", [])] + r[a:b + 1] + [(i2 + "}", [])] + r[b + 1:])
        try_(f"{n} giveback {a+1} under a condition", f, r[:a] + [(i2 + "if (v_n__0 == null) {", [])] + r[a:b + 1] + [(i2 + "}", [])] + r[b + 1:])
        try_(f"{n} giveback {a+1} under a condition with goto l_end", f, r[:a] + [(i2 + "if (v_n__0 == null) {", [])] + r[a:b + 1] + [(i2 + "  goto l_end", []), (i2 + "}", [])] + r[b + 1:])
        for k in range(a + 1, b + 1):
            t = r[k][0].strip()
            if t.startswith(("fold acc(PW", "apply", "unfold acc(PW", "assert perm(PL_node__0(w_c", "assert (w_c_0 != null) ==> (perm(lvloc")):
                try_(f"{n} giveback {a+1} line dropped: {t[:60]}", f, r[:k] + r[k + 1:])
    for a, b in st:
        try_(f"{n} step {a+1} dropped", f, r[:a] + r[b + 1:])
        try_(f"{n} step {a+1} twice", f, ins(r, b + 1, r[a:b + 1]))
        try_(f"{n} step {a+1} and w_c before the last goto l_end", f, ins(r, end, r[a:b + 1] + [("  w_c_0 := v_n__0", [])]))
        try_(f"{n} step {a+1} and w_c behind the last goto", f, ins(r, le, r[a:b + 1] + [("  w_c_0 := v_n__0", [])]))
        for k in range(a + 1, b):
            t = r[k][0].strip()
            if re.match(r"assert \(w_p_\d+ != null\) (&&|==> \(perm\((lvloc|PL_))|(un)?fold acc\(P[LW]_node__0\((w_p|v_n)|apply|package", t) and not t.endswith("{"):
                try_(f"{n} step {a+1} line {k+1} dropped: {t[:70]}", f, r[:k] + r[k + 1:])
    # a leak row that a condition or a jump hides
    for k in range(le + 1, len(r)):
        if r[k][0].strip().startswith("assert"):
            try_(f"{n} end row {k+1} dropped", f, r[:k] + r[k + 1:])
