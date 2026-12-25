import re, m1
src = open(m1.R / "work/t3.py").read()
src = src[:src.index("    for a, b in gb:")]
exec(src)
from m1 import *
# the same gotos behind the walk's test (so the test is still the first goto), the user's break as the test, several gotos
for n in ("a4_break", "a5_return", "inner_return", "n1_rounds"):
    f = F(D / (n + ".vpr")); r = f.r
    top = f.ix(r"^ *w_p_0 := v_"); ind = re.match(" *", r[top][0]).group(0)
    test = f.ix(r"^ *goto l_brk", 0, top) + 1
    for lab in ("l_end", "l_cont__1", "l_brk__1", "l_brk__2", "l_ret__1"):
        try_(f"{n} goto {lab} behind the test", f, ins(r, test + 1, [(ind + "if (v_n__0 == null) {", []), (ind + "  goto " + lab, []), (ind + "}", [])]))
    # the walk's first row block: a backward jump to a label atop the body
    try_(f"{n} label atop the walk's body and goto it", f, ins(ins(r, test + 1, [(ind + "if (v_n__0 == null) {", []), (ind + "  goto l_cont__77", []), (ind + "}", [])]), top + 1, [(ind + "label l_cont__77", [])]))
    # w_c elsewhere, w_h set again, w_r reset inside the walk
    for g in ("w_r_0 := false", "w_r_0 := true", "w_c_0 := v_n__0", "w_c_0 := null", "w_h_0 := v_n__0", "w_h_0 := null", "w_p_0 := null", "w_p_0 := v_n__0"):
        try_(f"{n} `{g}` behind the test", f, ins(r, test + 1, [(ind + g, [])]))
        e = f.ix(r"^  label l_end")
        try_(f"{n} `{g}` before label l_end", f, ins(r, e, [("  " + g, [])]))
        try_(f"{n} `{g}` behind label l_end", f, ins(r, e + 1, [("  " + g, [])]))
    v = f.ix(r"var w_r_0: Bool")
    try_(f"{n} w_r undeclared", f, r[:v] + r[v + 1:])
    try_(f"{n} w_r of type Int", f, r[:v] + [("  var w_r_0: Int", [])] + r[v + 1:])
    try_(f"{n} w_r declared before w_c", f, move(r, v, v, v - 1))
