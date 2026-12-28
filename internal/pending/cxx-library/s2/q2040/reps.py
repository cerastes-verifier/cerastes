#!/usr/bin/env python3
"""Step 4: for each pair and each name defined on both sides, the distinct (definition closure in fe, definition closure in cc):
two units with the same two closures give the same expansion, type and value.  A closure is the sorted definitions of the
name and of every macro its body names, transitively.  -> work/reps-<pair>.pickle = [(name, fe closure, cc closure, units)].
usage: reps.py [-j N]"""
import concurrent.futures, pickle, re, sys
from common import *

IDENT = re.compile(r"[A-Za-z_$][A-Za-z0-9_$]*")
STRLIT = re.compile(r'(?:u8|[uUL])?"(?:\\.|[^"\\])*"|(?:u8|[uUL])?\'(?:\\.|[^\'\\])*\'')


def refs_of(table):
    return [tuple(sorted(set(IDENT.findall(STRLIT.sub(" ", s))))) for s in table]


def closure(name, d, table, refs):
    seen, todo = {name}, [name]
    while todo:
        n = todo.pop()
        for m in refs[d[n]]:
            if m not in seen and m in d:
                seen.add(m)
                todo.append(m)
    return tuple((n, table[d[n]]) for n in sorted(seen))


def pair_reps(pair):
    f, c = pair
    tf, rf = pickle.loads((WORK / "dump" / f"{f}.pickle").read_bytes())
    tc, rc = pickle.loads((WORK / "dump" / f"{c}.pickle").read_bytes())
    xf, xc = refs_of(tf), refs_of(tc)
    reps = {}
    for u in rf:
        a, b = rf[u], rc[u]
        if isinstance(a, str) or isinstance(b, str):
            continue
        for n in a.keys() & b.keys():
            key = (n, closure(n, a, tf, xf), closure(n, b, tc, xc))
            reps.setdefault(key, []).append(u)
    out = [(n, a, b, us) for (n, a, b), us in reps.items()]
    (WORK / f"reps-{f}-{c}.pickle").write_bytes(pickle.dumps(out, protocol=pickle.HIGHEST_PROTOCOL))
    return pair, len(out), len({x[0] for x in out}), sum(1 for x in out if x[1] != x[2])


def main():
    jobs = int(sys.argv[sys.argv.index("-j") + 1]) if "-j" in sys.argv else 3
    with concurrent.futures.ProcessPoolExecutor(max_workers=jobs) as pool:
        pairs = [tuple(a.split(":")) for a in sys.argv[1:] if ":" in a] or PAIRS
        for pair, n, names, differ in pool.map(pair_reps, pairs):
            print(pair, "keys", n, "names", names, "with differing definitions", differ, flush=True)


if __name__ == "__main__":
    main()
