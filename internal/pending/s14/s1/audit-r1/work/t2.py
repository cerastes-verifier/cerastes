from m1 import *
def leak_rows(f, lp):   # the direct leak rows of the loop whose `while` stands on row lp
    o = next(i for i in range(lp, len(f.r)) if f.r[i][0].strip() == "{"); c = f.end(o)
    ind = re.match(" *", f.r[o][0]).group(0) + "  "
    rows = [i for i in range(o + 1, c) if re.match(re.escape(ind) + r"assert (forperm|\(+w_h_\d+ != null|perm\(.*<= write)", f.r[i][0])]
    return o, c, rows, ind
for n, back in (("a1_last", 0), ("n1_rounds", 0), ("n1_rounds", 1), ("walk_in_walk", 0), ("walk_in_walk", 1), ("inner_return", 0)):
    f = F(D / (n + ".vpr")); r = f.r
    lps = [i for i, (t, _e) in enumerate(r) if re.match(r" *while", t)]
    o, c, rows, ind = leak_rows(f, lps[back])
    tag = f"{n} loop{back}"
    print("--", tag, "while on", lps[back] + 1, "rows", [i + 1 for i in rows])
    if not rows: continue
    first = rows[0]
    for k, e in enumerate(rows):
        try_(f"{tag} row {k} first in the body", f, move(r, e, e, o + 1))
        try_(f"{tag} row {k} second in the body", f, move(r, e, e, o + 2))
        try_(f"{tag} label before row {k}", f, ins(r, e, [(ind + "label l_cont__99", [])]))
        try_(f"{tag} row {k} in an if", f, r[:e] + [(ind + "if (true) {", []), r[e], (ind + "}", [])] + r[e + 1:])
        try_(f"{tag} exm snapshot before row {k}", f, ins(r, e, [(ind + "exm_7 := null", [])]))
        try_(f"{tag} goto over the rows {k}", f, ins(ins(r, rows[-1] + 1, [(ind + "label l_cont__99", [])]), e, [(ind + "goto l_cont__99", [])]))
        try_(f"{tag} goto l_end before row {k}", f, ins(r, e, [(ind + "goto l_end", [])]))
    gbs = [i for i, (t, _e) in enumerate(r) if re.match(r" *if \(w_r_\d+ && ", t)]
    for g in gbs:
        e = f.end(g)
        for k in range(1, len(rows) + 1):
            to = rows[k] if k < len(rows) else rows[-1] + 1
            try_(f"{tag} giveback {g+1} behind row {k}", f, move(r, g, e, to))
            try_(f"{tag} giveback {g+1} again behind row {k}", f, ins(r, to, r[g:e + 1]))
            try_(f"{tag} giveback {g+1} in an if behind row {k}", f, ins(r, to, [(ind + "if (true) {", [])] + r[g:e + 1] + [(ind + "}", [])]))
    # all the rows of the block atop the body, behind the ghosts
    moved = [r[i] for i in rows]; rest = [x for i, x in enumerate(r) if i not in rows]
    at = o + 1
    while re.match(r" *w_[hpcr]_\d+ := ", rest[at][0]): at += 1
    try_(f"{tag} all rows atop the body", f, rest[:at] + moved + rest[at:])
    try_(f"{tag} all rows doubled atop the body", f, r[:at] + moved + r[at:])
