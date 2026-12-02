#!/usr/bin/env python3
"""LW3 audit: lint47 (the lane's scripts/) against weak1 (build/audit-LW3/weak1: the pinning removed) and the base (build/audit-LW/base) over corpora; prints every file where lint47 and weak1 differ,
with the base's verdict.  usage: python3 build/audit-LW3/diffw.py <jobs> <dir or file>..."""
import sys, multiprocessing
sys.dont_write_bytecode = True
sys.path.insert(0, "scripts")
import lintcmp
L = {}
def init():
    L["n"] = lintcmp.load_lint("scripts", "n"); L["w"] = lintcmp.load_lint("build/audit-LW3/weak1", "w"); L["b"] = lintcmp.load_lint("build/audit-LW/base", "b")
def job(p):
    t, m = lintcmp.read_pair(p)
    n = lintcmp.lint_text(L["n"], t, m, p); w = lintcmp.lint_text(L["w"], t, m, p)
    if n == w:
        return (p, len(n), None, None)
    b = lintcmp.lint_text(L["b"], t, m, p)
    return (p, len(n), w, b, n)
if __name__ == "__main__":
    files = []
    for c in sys.argv[2:]:
        files += lintcmp.corpus_files(c)
    nd = 0; nref = 0
    with multiprocessing.Pool(int(sys.argv[1]), initializer=init) as pool:
        for r in pool.imap_unordered(job, files, chunksize=4):
            if r[1]:
                nref += 1
            if r[2] is not None:
                nd += 1
                p, _, w, b, n = r
                print(f"DIFF {p}: lint47 {len(n)} lines, weak1 {len(w)}, base {len(b)}")
                for x in sorted(set(n) - set(w)):
                    print(f"   +lint47 {x[:300]}")
                for x in sorted(set(w) - set(n)):
                    print(f"   +weak1 {x[:300]}")
    print(f"files {len(files)}, refused by lint47 {nref}, lint47 != weak1 {nd}")
