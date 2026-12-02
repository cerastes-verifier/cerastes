#!/usr/bin/env python3
"""LW item 5: the two-edit test (M1: restated, entry intact; M2: restated + the root's entry dropped) for the CANDIDATES of split.py only, one job per (file, method, root, mutant),
NEW lint only.  usage: twoedit_t.py <split.out> <dir of the files> <out.tsv> <jobs>"""
import sys, re, multiprocessing
sys.dont_write_bytecode = True
sys.path.insert(0, "scripts")
import lint_mutate as lm, lintcmp
L = {}
def init(): L["new"] = lintcmp.load_lint("scripts", "new")
def drop_entry(head, root):
    w = lm.witness_of(head); before, entries, after = w
    return lm.rebuild(before, [e for e in entries if e.partition("=")[0] != root], after)
def jobs_of(path, meth, root):
    text, mp = lintcmp.read_pair(path); lines = text.split("\n")
    head_i = next(i for i, l in enumerate(lines) if l.startswith(f"method {meth}("))
    out = []
    for m in lm.generate(lines, frozenset({"count-restated"}), "contracts"):
        if m.desc.startswith(f"{meth} [{root}]:"):
            out.append((path, meth, root, head_i, m.desc, m.edits))
    return out
def run(job):
    path, meth, root, head_i, desc, edits = job
    text, mp = lintcmp.read_pair(path); lines = text.split("\n")
    for n, t in edits.items(): lines[n - 1] = t
    n1 = lintcmp.lint_text(L["new"], "\n".join(lines), mp, "F")
    lines[head_i] = drop_entry(lines[head_i], root)
    n2 = lintcmp.lint_text(L["new"], "\n".join(lines), mp, "F")
    return (path, meth, root, desc, "M1refused" if n1 else "M1clean", "M2refused" if n2 else "M2clean")
if __name__ == "__main__":
    cands = set()
    for l in open(sys.argv[1]):
        f = l.rstrip("\n").split("\t")
        if len(f) == 6 and f[0].startswith("witness-") and "te=0" in f[5]:
            for part in f[5].split(" | "):
                cands.add((sys.argv[2] + "/" + f[1], f[2], part.split(":")[0]))
    js = [j for c in sorted(cands) for j in jobs_of(*c)]
    print("candidates", len(cands), "mutants", len(js), flush=True)
    with multiprocessing.Pool(int(sys.argv[4]), initializer=init) as pool, open(sys.argv[3], "w") as fo:
        for r in pool.imap_unordered(run, js):
            fo.write("\t".join(r) + "\n"); fo.flush()
