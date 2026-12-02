#!/usr/bin/env python3
"""LW audit: the TWO-EDIT battery (not a class of lint_mutate.py).  For every witnessed root r (an entry of a head) and every count-restated mutant of r's rows in that
method (lint_mutate's own `count-restated` generator, contracts scope, restricted to the receiver r), three texts are judged by this snapshot's lint (NEW):
  M1  the counts restated, the entry intact          (question 405's shape)
  M2  the counts restated AND r's entry dropped      (the whole comment when it is the only entry)
  M0  r's entry dropped alone                        (lint_mutate's witness-entry-dropped / witness-comment-dropped)
and M1/M2 by the BASE lint.  A HOLE: M1 refused, M2 clean (the entry is load-bearing, and deleting it passes).  usage (lane container):
  python3 build/audit-LW/twoedit.py <out.tsv> <jobs> <file or dir>..."""
import sys, re, multiprocessing
sys.dont_write_bytecode = True
sys.path.insert(0, "scripts")
import lint_mutate as lm, lintcmp
NEW, BASE = "scripts", "build/audit-LW/base"
L = {}
def init():
    L["new"] = lintcmp.load_lint(NEW, "new"); L["base"] = lintcmp.load_lint(BASE, "base")
def drop_entry(head, root):
    w = lm.witness_of(head)
    if w is None: return head
    before, entries, after = w
    return lm.rebuild(before, [e for e in entries if e.partition("=")[0] != root], after)
def job(path):
    text, mp = lintcmp.read_pair(path)
    lines = text.split("\n")
    out = []
    if lintcmp.lint_text(L["new"], text, mp, "F"):
        return [(path, "FILE-REFUSED", "", "", "", "", "", "", "")]
    meths = {m.line: m for m in lm.methods_of(lines)}
    muts = lm.generate(lines, frozenset({"count-restated"}), "contracts")
    for m in muts:
        meth = max((ml for ml in meths if ml <= m.line), default=None)
        if meth is None: continue
        head = lines[meth - 1]
        w = lm.witness_of(head)
        if w is None: continue
        recv = re.search(r"\[([^\]]*)\]", m.desc).group(1)
        roots = {e.partition("=")[0]: e.partition("=")[2] for e in w[1]}
        if recv not in roots: continue
        t1 = "\n".join(lines[i - 1] if i not in m.edits else m.edits[i] for i in range(1, len(lines) + 1))
        l2 = t1.split("\n"); l2[meth - 1] = drop_entry(head, recv); t2 = "\n".join(l2)
        l0 = list(lines); l0[meth - 1] = drop_entry(head, recv); t0 = "\n".join(l0)
        n1 = lintcmp.lint_text(L["new"], t1, mp, "F"); n2 = lintcmp.lint_text(L["new"], t2, mp, "F"); n0 = lintcmp.lint_text(L["new"], t0, mp, "F")
        b1 = lintcmp.lint_text(L["base"], t1, mp, "F")
        out.append((path, lm.kind_of(m.desc.split(":", 1)[0].split(" [", 1)[0]), m.desc, roots[recv], "M1refused" if n1 else "M1clean", "M2refused" if n2 else "M2clean",
                    "M0refused" if n0 else "M0clean", "B1refused" if b1 else "B1clean", (n1[0] if n1 else "")[:160]))
    return out
if __name__ == "__main__":
    files = lm.collect(sys.argv[3:])
    files = [f for f in files if "cerastes:struct-types" in open(f).read()]
    with multiprocessing.Pool(int(sys.argv[2]), initializer=init) as pool, open(sys.argv[1], "w") as fo:
        for rows in pool.imap_unordered(job, files, chunksize=4):
            for r in rows:
                fo.write("\t".join(r) + "\n")
    print("files", len(files))
