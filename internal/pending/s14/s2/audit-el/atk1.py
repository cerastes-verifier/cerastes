from h import *
F = S/"chk-ce/scripts/testdata/return_unfold"
t, m = load(F/"list.vpr"); L = t.split("\n")
show("list unaltered", t, m)
G = [i for i, l in enumerate(L, 1) if re.match(r"  if \(\(\(p_h__0 != null\) && \(perm", l)]
print("runs at", G)
g1, g2 = G
full = list(range(1, len(L)+1))
def rep(line, new, tag, mm=None):
    LL = L[:]; LL[line-1] = new; show(tag, "\n".join(LL), mm or m)
def ins(after, new, tag, mm=None):   # new lines after line `after`; map follows
    o = []
    for n in full:
        o.append(n)
        if n == after: o += new
    tt, mp = permute(t, m, o); show(tag, tt, mp if mm is None else mm(mp, after))
# 1 altered blocks
rep(g1+1, L[g1].replace("p_h__0", "v_h__0"), "unfold over local")
rep(g1+1, L[g1] + " // note", "comment on unfold")
rep(g1, L[g1-1] + " // cerastes:inhale-ok x", "inhale-ok tag comment on if")
rep(g1+2, "  } // c", "comment on }")
rep(g1+2, "  } /*", "open comment on } (next line in comment)")
LL = L[:]; LL[g1+1] = "  } /*"; LL[g1+2] = "*/" + L[g1+2]; show("open comment on }, closed on the first row's line", "\n".join(LL), m)
LL = L[:]; LL[g1-1] = "/* */" + L[g1-1]; show("comment before if", "\n".join(LL), m)
rep(g1+1, L[g1] + "; assume false", "second statement same line")
rep(g1+1, L[g1] + " inhale false", "second statement no semicolon")
rep(g1+1, L[g1] + "\r", "CR on unfold line")
rep(g1+1, L[g1].replace("write", "1/1"), "1/1")
rep(g1+1, L[g1].replace("write", "1/2"), "1/2")
rep(g1, L[g1-1].replace("== none", "> none"), "guard changed")
rep(g1, L[g1-1].replace(", 0), 0).v", ", 1), 0).v"), "guard other cell")
rep(g1, "  if (true) {", "guard true")
ins(g1+1, ["    assume false"], "assume in block")
ins(g1+1, ["    inhale acc(PL_node__0(p_h__0), write)"], "inhale in block")
ins(g1+2, ["  assume false"], "assume between block and first row")
ins(g1+2, [L[g1-1], L[g1], L[g1+1]], "duplicated block, no map row")
ins(g1+2, [""], "blank line after block")
ins(g1+2, ["  // hello"], "comment line after block")
ins(g1-1, [""], "blank before")
ins(g1+2, ["  else { assume false }"], "else after block")
# 3 displaced
blk = [g1, g1+1, g1+2]
def move(to_after, tag, b=blk):
    o = []
    for n in full:
        if n in b: continue
        o.append(n)
        if n == to_after: o += b
    tt, mp = permute(t, m, o); show(tag, tt, mp)
move(g1+3, "block after first row"); move(g1-1, "identity")
wh = next(i for i, l in enumerate(L, 1) if l.lstrip().startswith("while ("))
move(wh-1, "block before while"); 
br = next(i for i in range(wh, len(L)) if L[i-1] == "  {")
move(br, "block in while")
call = next(i for i, l in enumerate(L, 1) if "f_touch__1(v_h__0)" in l)
move(call-1, "before call"); move(call, "after call")
gl = next(i for i, l in enumerate(L, 1) if l.strip() == "goto l_ret__1"); move(gl-1, "in while before goto")
le = next(i for i, l in enumerate(L, 1) if l.strip() == "label l_end"); move(le, "after label l_end")
move(le+1, "between leak rows")
move(le+2, "after leak rows")
move(g2+2, "into the landing (duplicate there)")
move(g2-1, "into landing before its own")
# drop
o = [n for n in full if n not in blk]; tt, mp = permute(t, m, o); show("block dropped", tt, mp)
# leak rows before the run
def moveln(ls, to_after, tag):
    o = []
    for n in full:
        if n in ls: continue
        o.append(n)
        if n == to_after: o += ls
    tt, mp = permute(t, m, o); show(tag, tt, mp)
moveln([le+1], g2-1, "tok leak row before the landing's run"); moveln([le+1, le+2], g2-1, "both leak rows before landing's run")
moveln([le+1, le+2], g1-1, "both leak rows before first run"); moveln([le+2], g2-1, "PL leak row before landing's run")
ins(g1-1, [L[le]], "copy of tok leak row before run"); ins(g1-1, [L[le+1]], "copy of PL leak row before run")
# map attacks
ml = m.split("\n")
def mapins(rows, tag): show(tag, t, "\n".join(sorted([r for r in ml if r.strip()] + rows, key=lambda r: int(r.split("\t")[0]))) + "\n")
good = next(r for r in ml if r.startswith(f"{g1+1}\t"))
mapins([good], "second equal map row")
mapins([good.replace(f"{g1+1}\t", f"{g1}\t", 1)], "map row on if")
mapins([f"{g1}\tfoo.bar\tinternal\tlist.c\t30\t1\tx"], "malformed id on if")
mapins([f"{g1}\tassert.failed\tbogus\tlist.c\t30\t1\tx"], "bogus category on if")
mapins([f"{g1+1}\tassert.failed"], "short row on the unfold line")
mapins([f"{g1+2}\tassert.failed\tpermission\tlist.c\tx\t1\tx"], "bad C line on }")
mapins([f"{g1+1}\tunfold.failed[assertion.false]\tinternal\tlist.c\t30\t1\tx"], "marked bad row on the unfold line beside the good")
show("map text changed", t, m.replace(good, good.replace("Viper's own unfold of the list `h` owns", "whatever")))
show("map note added", t, m.replace(good, good + "\ta note"))
show("map row category permission", t, m.replace(good, good.replace("\tinternal\t", "\tpermission\t")))
show("map row other line", t, m.replace(good, good.replace("\t30\t1\t", "\t29\t1\t")))
show("no map", t, None)
