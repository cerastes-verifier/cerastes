#!/usr/bin/env python3
"""LW3 audit, item 1(f): hand mutants aimed at the pinning (a group's rows written at the OTHER type's count with the entry intact, with the length facts that would refuse them in every run
restated, dropped or left), judged by base, lint47 and weak1.  A mutant that lint47 refuses and weak1 accepts is one the pinning decides.
usage (lane container): python3 build/audit-LW3/pinmut.py <fixture.vpr> <method head prefix> <root> <from> <to>"""
import sys, re
sys.dont_write_bytecode = True
sys.path.insert(0, "scripts")
import lintcmp
L = {n: lintcmp.load_lint(p, n) for n, p in (("base", "build/audit-LW/base"), ("lint47", "scripts"), ("weak1", "build/audit-LW3/weak1"))}
path, head, root, a, b = sys.argv[1:6]
text, mp = lintcmp.read_pair(path)
lines = text.split("\n")
s = next(i for i, l in enumerate(lines) if l.startswith(head))
e = next(i for i in range(s + 1, len(lines)) if lines[i].startswith("}") or lines[i].startswith("method ") or lines[i].startswith("// C/C++"))
fact_re = re.compile(r"(len\(member\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*, 1\)\) == )" + a + r"\b")
def is_row(l):
    return root in l and re.search(r"\(j < " + a + r"\)", l) is not None
def is_fact(l):
    return root in l and fact_re.search(l) is not None and not is_row(l)
def mutant(rows, facts):
    t = list(lines)
    for i in range(s + 1, e):
        l = t[i]
        if not l.lstrip().startswith(("requires", "ensures", "assert", "exhale", "invariant")):
            continue
        if rows and is_row(l):
            l = l.replace(f"(j < {a})", f"(j < {b})")
        if is_fact(l):
            q = re.match(r"\s*\w+ forall", l) is not None
            if facts == "restate" or (facts == "restate-q" and q) or (facts == "restate-unq" and not q):
                l = fact_re.sub(lambda m: m.group(1) + b, l)
            elif facts == "drop":
                l = re.sub(r"^(\s*\w+)\s.*$", r"\1 true", l)
        t[i] = l
    return "\n".join(t)
print(f"{path} {head} {root}: rows {sum(is_row(l) for l in lines[s+1:e])}, facts {sum(is_fact(l) for l in lines[s+1:e])}")
import os
ent = os.environ.get("ENTRY")
if ent is not None:
    h = lines[s]
    lines[s] = h.replace(f" {root}=" + re.search(root + r"=(struct_[0-9]+_[A-Za-z0-9_]+)", h).group(1), "" if ent == "drop" else f" {root}={ent}")
    print("head:", lines[s][-120:])
for rows in (True, False):
    for facts in ("keep", "restate", "restate-q", "restate-unq", "drop"):
        t = mutant(rows, facts)
        res = {n: lintcmp.lint_text(m, t, mp, "M.vpr") for n, m in L.items()}
        flag = "PIN-DECIDES" if res["lint47"] and not res["weak1"] else ""
        print(f"  rows={'restated' if rows else 'kept':8s} facts={facts:8s} " + " ".join(f"{n}={len(r)}" for n, r in res.items()) + f" {flag} | {(res['lint47'] or [''])[0][:150]}")
