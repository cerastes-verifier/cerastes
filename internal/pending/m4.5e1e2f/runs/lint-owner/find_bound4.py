import sys, os, re, collections, multiprocessing
sys.path.insert(0, "scripts")
import lint_viper as L

def work(p):
    text = open(p).read()
    log = []
    state = {"in": False, "d": None}
    ob, ow, orap = L.bound_locals, L.witness_type_of, L.range_atom_row_problem
    def bl(src, d, *a, **k):
        state["in"] = True; state["d"] = d.name
        try:
            new = ob(src, d, *a, **k)
            L.witness_type_of, L.witness_global_types = (lambda *x: None), (lambda *x: {})
            try:
                old = ob(src, d, *a, **k)
            finally:
                L.witness_type_of, L.witness_global_types = state["wt"], state["wg"]
            for x in new:
                if new[x] != old[x]:
                    log.append(("differs", p, d.name, x, new[x], old[x]))
            return new
        finally:
            state["in"] = False
    def wt(src, decls, gb, name, root):
        r = ow(src, decls, gb, name, root)
        if state["in"] and r is not None:
            log.append(("witnessed", p, name, root, r))
        return r
    def rap(kw, guard, q, pf, bound=None):
        def b(x):
            r = bound(x) if bound else None
            if r is not None:
                log.append(("consulted", p, x, tuple(sorted(r[0])), r[1][:50]))
            return r
        return orap(kw, guard, q, pf, b if bound else None)
    state["wt"], state["wg"] = wt, L.witness_global_types
    L.bound_locals, L.witness_type_of, L.range_atom_row_problem = bl, wt, rap
    try:
        L.lint_vpr(text, None, "t.vpr", None)
    finally:
        L.bound_locals, L.witness_type_of, L.range_atom_row_problem = ob, ow, orap
    return log

if __name__ == "__main__":
    files = []
    for root in sys.argv[1:]:
        for dp, dn, fn in os.walk(root):
            files += [os.path.join(dp, f) for f in fn if f.endswith(".vpr")]
    with multiprocessing.Pool(16) as pool:
        logs = pool.map(work, files, chunksize=20)
    cons = collections.Counter(); wit = collections.defaultdict(set)
    for lg in logs:
        for e in lg:
            if e[0] == "witnessed":
                wit[e[1]].add((e[2], e[3], e[4]))
    nconsult_wit = 0
    for lg in logs:
        names = {(e[1]) for e in lg if e[0] == "witnessed"}
        for e in lg:
            if e[0] == "consulted":
                cons[(len(e[3]), bool(e[4]))] += 1
    print("files with a witnessed-root bound-local typing:", len(wit))
    both = [p for lg in logs for p in {e[1] for e in lg if e[0]=="consulted"} if p in wit]
    print("files where a witnessed typing AND a consult both happen:", len(set(both)))
    for p in sorted(set(both))[:15]:
        print(p, sorted(wit[p])[:3])
    print(cons)
    diffs = [e for lg in logs for e in lg if e[0] == "differs"]
    print("bound locals whose count differs from the union reading:", len(diffs))
    for e in diffs[:20]: print(e)
    # a differing local that is also consulted
    hit = [e for lg in logs for e in lg if e[0]=="differs" for c in lg if c[0]=="consulted" and c[1]==e[1] and c[2]==e[3]]
    print("differing AND consulted:", len(hit))
