#!/usr/bin/env python3
"""LW audit, item 3 (question 437): does the PRESENCE of an entry ever take a looser path than its absence?  For every root a head declares that has NO entry (a Ref formal or
result of an `f_` method that is not a structure pointer; a `GB_` global of `program_start` whose cell is not a structure: a pointer global, a scalar, an array of scalars), and every
structure type T the file allocates:
  A  lint_mutate's count-restated mutants of that root's rows in that method (contracts scope), NO entry   (and the unmutated text, A0)
  B  the same mutant with the entry `root=T` added to the head                                            (and the entry alone, B0)
A HOLE: A refused and B clean (or A0 refused and B0 clean): an added entry made refused text clean.  usage: python3 build/audit-LW/addedit.py <out.tsv> <jobs> <file or dir>..."""
import sys, re, multiprocessing
sys.dont_write_bytecode = True
sys.path.insert(0, "scripts")
import lint_mutate as lm, lintcmp
L = {}
def init():
    L["new"] = lintcmp.load_lint("scripts", "new")
GB = re.compile(r"^\s*unique function (GB_[\w$']+)\(\)")
REF = re.compile(r"([\w$']+): Ref")
def job(path):
    text, mp = lintcmp.read_pair(path)
    lines = text.split("\n")
    if lintcmp.lint_text(L["new"], text, mp, "F"):
        return []
    types = lm.struct_types(lines)
    if not types:
        return []
    out = []
    meths = lm.methods_of(lines)
    gbs = [m.group(1) for l in lines if (m := GB.match(l))]
    muts = lm.generate(lines, frozenset({"count-restated"}), "contracts")
    for meth in meths:
        if not (meth.name.startswith("f_") or meth.name == "program_start"):
            continue
        head = lines[meth.line - 1]
        w = lm.witness_of(head)
        have = {e.partition("=")[0] for e in w[1]} if w else set()
        roots = gbs if meth.name == "program_start" else REF.findall(head.split("//", 1)[0])
        for r in roots:
            if r in have:
                continue
            mine = [m for m in muts if meth.line < m.line and all(meth.line < n for n in m.edits) and f"{meth.name} [{r}]" in m.desc]
            for T in types:
                h2 = lm.with_entry(head, f"{r}={T}")
                b0 = list(lines); b0[meth.line - 1] = h2
                vb0 = lintcmp.lint_text(L["new"], "\n".join(b0), mp, "F")
                out.append((path, meth.name, r, T, "-", "A0clean", "B0refused" if vb0 else "B0clean", ""))
                for m in mine:
                    a = list(lines)
                    for n, t in m.edits.items():
                        a[n - 1] = t
                    va = lintcmp.lint_text(L["new"], "\n".join(a), mp, "F")
                    b = list(a); b[meth.line - 1] = h2
                    vb = lintcmp.lint_text(L["new"], "\n".join(b), mp, "F")
                    out.append((path, meth.name, r, T, m.desc, "Arefused" if va else "Aclean", "Brefused" if vb else "Bclean", (vb[0] if vb else "")[:140]))
    return out
if __name__ == "__main__":
    files = lm.collect(sys.argv[3:])
    with multiprocessing.Pool(int(sys.argv[2]), initializer=init) as pool, open(sys.argv[1], "w") as fo:
        for rows in pool.imap_unordered(job, files, chunksize=4):
            for r in rows:
                fo.write("\t".join(r) + "\n")
    print("files", len(files))
