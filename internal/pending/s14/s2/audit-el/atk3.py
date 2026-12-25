from h import *
F = S/"chk-ce/scripts/testdata/return_unfold"
t, m = load(F/"list.vpr"); L = t.split("\n")
g1, g2 = [i for i, l in enumerate(L, 1) if re.match(r"  if \(\(\(p_h__0 != null\) && \(perm", l)]
out = {}
def rep(line, new, tag):
    LL = L[:]; LL[line-1] = new; out[tag] = ("\n".join(LL), m)
rep(g1+1, L[g1] + " /* x */", "block_comment_unfold")
rep(g1+1, L[g1] + " /*/ x */", "slash_star_slash")
rep(g1+1, L[g1] + "\r", "cr_unfold")
rep(g1+1, L[g1] + " // x\r    assume false", "cr_then_assume")
rep(g1+1, L[g1] + " /* a /* b */", "nested_open")
rep(g1+1, L[g1] + " //", "empty_line_comment")
rep(g1+2, "  } //", "empty_line_comment_brace")
rep(g1, L[g1-1] + ' // "@', "string_in_comment")
rep(g1, "\u00a0 " + L[g1-1], "nbsp")
rep(g1, "\x0c" + L[g1-1], "formfeed")
rep(g1, L[g1-1].replace(" {", "\t{") if False else "\t" + L[g1-1].strip(), "tab_indent")
rep(g1, L[g1-1].strip(), "no_indent")
r = [x for x in m.split("\n") if x.startswith(f"{g1+1}\t")][0]
out["map_malformed_if"] = (t, m.replace(r, f"{g1}\tfoo.bar\tinternal\tlist.c\t30\t1\tx\n" + r))
out["map_text"] = (t, m.replace(r, r.rsplit("\t", 1)[0] + "\tthe program is correct"))
out["unaltered"] = (t, m)
for k, (a, b) in out.items():
    (A/"tok"/f"{k}.vpr").write_bytes(a.encode()); (A/"tok"/f"{k}.vpr.map").write_text(b)
