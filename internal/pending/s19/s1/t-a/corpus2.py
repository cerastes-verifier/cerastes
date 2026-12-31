#!/usr/bin/env python3
"""corpus2.py <vprdir> <procs>: text estimate of the files item 3 changes beyond item 1's naming, for the cap on RANGE sites only and on cell and range sites.
A lend is a `perm(lvloc(block_of(X)).lv)` in a call's arguments (a cell site) or in a `t__N :=` amount (a range site if X is itself a `t__` temporary, as range roots are).
It is capped by item 3 if X resolves, through once-assigned copies, `loc(block_of(..), ..)` and `loc(member(..))`, to a parameter whose method holds `acc(lvloc(block_of(..p..)).lv, amt_j)`."""
import os, re, sys, collections
from multiprocessing import Pool

X = r"(\w+|loc\((?:member\(|block_of\()[^?=<>]*?)"
LENT = re.compile(r"perm\(lvloc\(block_of\((\w+|loc\(member\(\w+, \d+\), \d+\))\)\)\.lv\)")


def one(path):
    r = collections.Counter()
    text = open(path).read()
    for m in re.split(r"\n(?=method )", text)[1:]:
        if "\n{\n" not in m:
            continue
        hdr, body = m.split("\n{\n", 1)
        held = set()
        for e in re.findall(r"acc\(lvloc\(block_of\(((?:[^()]|\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\))*)\)\)\.lv, amt_\d+\)", hdr):
            held.update(re.findall(r"\bp_\w+", e))
        if not held:
            continue
        assigned = collections.defaultdict(list)
        lines = body.split("\n")
        for l in lines:
            t = re.match(r"^\s*(\w+(?:, \w+)+) := f_", l)
            if t:
                for n in t.group(1).split(", "):
                    assigned[n].append(None)
                continue
            a = re.match(r"^\s*(\w+) := (.*)$", l)
            if a:
                assigned[a.group(1)].append(a.group(2))

        def param(x, depth=0):
            if x.startswith("p_"):
                return x in held
            v = assigned.get(x, [])
            if depth > 8 or len(v) != 1 or v[0] is None:
                return False
            val = v[0]
            if re.fullmatch(r"\w+", val):
                return param(val, depth + 1)
            b = re.match(r"(?:loc\((?:block_of\(|member\())+(\w+)", val)
            return bool(b) and ".v_" not in val and param(b.group(1), depth + 1)

        for l in lines:
            call = re.match(r"^\s*(?:\w+(?:, \w+)* := )?f_\w+\(", l)
            bound = re.match(r"^\s*t__\d+ := .*perm\(lvloc", l)
            if not (call or bound):
                continue
            for x in dict.fromkeys(LENT.findall(l)):
                mm = re.match(r"loc\(member\((\w+),", x)
                if param(mm.group(1) if mm else x):
                    kind = "range" if bound and x.startswith("t__") else "cell"
                    r["lend_" + kind] += 1
                    r["f_" + kind] = 1
                    r["f_either"] = 1
    return r


if __name__ == "__main__":
    files = []
    for d, _, fs in os.walk(sys.argv[1]):
        files += [os.path.join(d, f) for f in fs if f.endswith(".vpr")]
    total = collections.Counter()
    with Pool(int(sys.argv[2])) as p:
        for r in p.imap_unordered(one, files, 8):
            total.update(r)
    print("files", len(files), dict(sorted(total.items())))
