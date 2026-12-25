import os, re, sys, difflib
ROW = re.compile(r"^\s+assert \((?P<a>.+?) != null\) ==> \(\(loc\(member\((?P<b>.+), (\d+)\), 0\)\.v_(ptr_\w+) != null\) ==> \(block_of\(loc\(member\((?P<c>.+), \3\), 0\)\.v_\4\) != block_of\(\w+\)\)\)$")
def walk(r):
    o = {}
    for d, _, fs in os.walk(r):
        for f in fs:
            p = os.path.join(d, f); o[os.path.relpath(p, r)] = p
    return o
def main(b, n):
    A, B = walk(b), walk(n)
    print("files", len(A), len(B)); print("only base", sorted(set(A)-set(B))[:20]); print("only new", sorted(set(B)-set(A))[:20])
    same = 0; ch = []
    for k in sorted(set(A) & set(B)):
        x, y = open(A[k], "rb").read(), open(B[k], "rb").read()
        if x == y: same += 1
        else: ch.append((k, x.decode(), y.decode()))
    print("same", same, "changed", len(ch))
    for k, x, y in ch:
        X, Y = x.split("\n"), y.split("\n")
        ins = []; bad = 0
        for t, i1, i2, j1, j2 in difflib.SequenceMatcher(None, X, Y, autojunk=False).get_opcodes():
            if t == "equal": continue
            if t != "insert": bad += 1; continue
            ins += list(range(j1, j2))
        if k.endswith(".vpr") or not k.endswith(".map"):
            rows = [Y[j] for j in ins]
            okrow = 0; place = 0
            for j in ins:
                m = ROW.match(Y[j])
                if m and m["a"] == m["b"] == m["c"]: okrow += 1
                q = j
                while q in ins: q += 1
                if Y[q].strip().startswith("fold acc("): 
                    if m and ("(" + m["a"] + ")") in Y[q]: place += 1
            print(("OK " if not bad and okrow == place == len(ins) else "?? "), k, "ins", len(ins), "rowshape", okrow, "right-before-own-fold", place, "nonins", bad)
        else:
            print("map", k, "ins", len(ins), "nonins", bad)
main(sys.argv[1], sys.argv[2])
