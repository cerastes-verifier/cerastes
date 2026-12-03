import sys, re, collections, os
base, new, names = sys.argv[1], sys.argv[2], sys.argv[3]
heads = collections.Counter(); ex = {}
tails=collections.Counter()
for n in open(names).read().split():
    b = open(os.path.join(base, n + ".vpr")).read().split("\n")
    w = open(os.path.join(new, n + ".vpr")).read().split("\n")
    bc = collections.Counter(b)
    for l in w:
        if bc[l] > 0: bc[l] -= 1; continue
        if not l.strip().startswith("assert "): continue
        m = re.match(r"\s*assert \(\((.*?) == null\) \|\|", l)
        if not m: heads[("NOMATCH", l.strip()[:200])] += 1; continue
        h = m.group(1)
        h2 = re.sub(r"v_\w+?__\d+|t__\d+|\bv_\w+", "V", h)
        k = (h2, "forall" in l)
        heads[k] += 1; ex.setdefault(k, n)
for k, c in heads.most_common(): print(c, k, ex.get(k))
