import sys, re, os, collections
root = sys.argv[1]
heads = collections.Counter(); ex = {}; nrows = 0; files = 0; binds = collections.Counter()
other_asserts_forall_nonvar = []
for dp, dn, fn in os.walk(root):
    for f in fn:
        if not f.endswith(".vpr.map"): continue
        mp = open(os.path.join(dp, f)).read()
        rows = [int(l.split("\t")[0]) for l in mp.split("\n") if l and ", which may point outside the structures this function holds" in l.split("\t")[-1]]
        if not rows: continue
        files += 1
        path = os.path.join(dp, f[:-4]); lines = open(path).read().split("\n")
        for r in rows:
            nrows += 1
            L = lines[r-1]; q = "forall" in L
            m = re.match(r"\s*assert \(\((.*?) == null\) \|\|", L)
            if not m:
                k = ("NOMATCH", q, L.strip()[:80])
            else:
                h = re.sub(r"\b(?:v|p|ga|t|b|res)_\w*?__\d+|\bt__\d+|\bb__\d+", lambda mm: "B" if mm.group(0).startswith("b__") else "V", m.group(1))
                h = re.sub(r"offset_of\(V\) ([+-]) \w+", r"offset_of(V) \1 E", h)
                k = (h, q)
            heads[k] += 1; ex.setdefault(k, os.path.relpath(path, root))
            prev = lines[r-2].strip()
            if q and not re.match(r"b__\d+ :=", prev) and not (m and re.fullmatch(r"V|res|B", k[0])):
                other_asserts_forall_nonvar.append((os.path.relpath(path, root), r, k[0]))
            if re.match(r"b__\d+ :=", prev): binds[re.sub(r"\b\w+__\d+", "V", prev.split(":=",1)[1].strip())] += 1
print("files", files, "rows", nrows)
for k, c in heads.most_common(): print(c, k, ex[k])
print("bindings by rhs:", dict(binds))
print("quantified rows whose subject is not a variable/res/binding:", other_asserts_forall_nonvar[:10], len(other_asserts_forall_nonvar))
