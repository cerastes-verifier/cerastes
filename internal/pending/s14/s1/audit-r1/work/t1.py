from m1 import *
for n in ("a1_last", "a4_break", "a5_return", "n1_rounds", "inner_return", "walk_in_walk", "c4_two_walks"):
    f = F(D / (n + ".vpr")); r = f.r
    try_(f"{n} base", f, r)
    gb = f.ix(GB); ge = f.end(gb)
    le = f.ix(r"^  label l_end"); 
    ends = [i for i in range(le + 1, len(r)) if r[i][0].strip().startswith("assert")]
    # B1 at the method's end: between each pair of rows and behind the last
    nested = len(re.match(" *", r[gb][0]).group(0)) > 2
    if not nested:
        for k in range(1, len(ends) + 1):
            to = ends[k] if k < len(ends) else ends[-1] + 1
            try_(f"{n} giveback behind end row {k}", f, move(r, gb, ge, to))
        try_(f"{n} giveback right behind label l_end before the rows", f, move(r, gb, ge, le + 1))
    # each end row moved before the label
    for k, e in enumerate(ends):
        try_(f"{n} end row {k} before label l_end", f, move(r, e, e, le))
        try_(f"{n} end row {k} before the walk's give-back", f, move(r, e, e, gb))
    # the ghost w_r
    wr = f.ix(r"w_r_0 := true"); w0 = f.ix(r"w_r_0 := false")
    try_(f"{n} w_r true dropped", f, r[:wr] + r[wr + 1:])
    try_(f"{n} w_r true twice", f, ins(r, wr, [r[wr]]))
    try_(f"{n} w_r true behind the package", f, move(r, wr, wr, wr + 2))
    try_(f"{n} w_r true at the start", f, r[:w0] + [(r[w0][0].replace("false", "true"), r[w0][1])] + r[w0 + 1:])
    try_(f"{n} w_r false dropped", f, r[:w0] + r[w0 + 1:])
    try_(f"{n} w_r false between walk and give-back", f, move(r, w0, w0, gb))
    try_(f"{n} w_r false again between walk and give-back", f, ins(r, gb, [r[w0]]))
    try_(f"{n} w_r false behind the entry", f, move(r, w0, w0, wr + 2))
    g = r[gb][0]
    for lab, new in (("conjunct dropped", re.sub(r"w_r_0 && \((.*)\)\) \{", r"\1) {", g)), ("|| for &&", g.replace("w_r_0 &&", "w_r_0 ||")), ("negated", g.replace("w_r_0 &&", "!w_r_0 &&")), ("w_r of another walk", g.replace("w_r_0", "w_r_1")),
                     (">= none", g.replace("> none", ">= none"))):
        try_(f"{n} guard {lab}", f, r[:gb] + [(new, r[gb][1])] + r[gb + 1:])
    try_(f"{n} w_r in a row", f, ins(r, gb, [("  assert w_r_0", [])]))
    try_(f"{n} w_r in an if", f, ins(r, gb, [("  if (w_r_0) {", []), ("  }", [])]))
