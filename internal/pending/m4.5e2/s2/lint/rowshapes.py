import sys, re, collections, os
base, new, names = sys.argv[1], sys.argv[2], sys.argv[3]
shapes = collections.Counter(); ex = {}
nrows = 0; files = 0
def norm(l):
    l = re.sub(r"v_\w+?__\d+|t__\d+|p_?\w*", "X", l)
    return l
for n in open(names).read().split():
    b = open(os.path.join(base, n + ".vpr")).read().split("\n")
    w = open(os.path.join(new, n + ".vpr")).read().split("\n")
    bc = collections.Counter(b)
    added = []
    for l in w:
        if bc[l] > 0: bc[l] -= 1
        else: added.append(l)
    files += 1
    for l in added:
        nrows += 1
        key = (l.strip()[:7], "forall" in l)
        shapes[key] += 1
        ex.setdefault(key, (n, l.strip()[:700]))
print(files, nrows)
for k, c in shapes.most_common():
    print(c, k, ex[k][0]); print("   ", ex[k][1])
