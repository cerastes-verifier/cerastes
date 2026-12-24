import re, sys
L = open(sys.argv[1]).read().split("\n"); out = []; n = 0
links = {}
for i, l in enumerate(L):
    m = re.match(r"^predicate (PL_\w+)\(p: Ref\)", l)
    if m:
        ls = re.findall(r"acc\((PL_\w+)\(loc\(member\(p, (\d+)\), 0\)\.(v_\w+)\), write\)", L[i+1])
        links[m.group(1)] = ls
field = {}   # link field type -> (predicate of its pointee, first link of that)
for p, ls in links.items():
    for c, k, f in ls: field[f] = c
for i, l in enumerate(L):
    m = re.match(r"^(\s*)(t__\d+) := (loc\(member\(\w+, \d+\), 0\)\.(v_\w+))$", l)
    if m and m.group(4) in field and any(x.strip() == f"assert {m.group(2)} != null" for x in L[i+1:i+3]):
        ind, h, q = m.group(1), m.group(3), field[m.group(4)]
        _, k0, f0 = links[q][0]
        out += [f"{ind}if ((({h} != null) && (perm(loc(member({h}, {k0}), 0).{f0}) == none)) && (perm({q}({h})) >= write)) {{", f"{ind}  unfold acc({q}({h}), write)", f"{ind}}}"]; n += 1
    out.append(l)
open(sys.argv[2], "w").write("\n".join(out)); print(sys.argv[1].split("/")[-1], "loaded unfolds", n)
