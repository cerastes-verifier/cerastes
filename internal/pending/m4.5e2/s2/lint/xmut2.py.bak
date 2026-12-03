"""Part X binding mutants (lint-owner's scratch tool).  Usage: xmut2.py <lint dir> <corpus dir>"""
import sys, re, os, importlib.util, collections
from pathlib import Path
p = Path(sys.argv[1]) / "scripts" / "lint_viper.py"; corpus = sys.argv[2]
sys.path.insert(0, str(p.parent))
spec = importlib.util.spec_from_file_location("lv", str(p)); lv = importlib.util.module_from_spec(spec); sys.modules["lv"] = lv; spec.loader.exec_module(lv)
def lint(lines, es): return lv.lint_vpr("\n".join(lines), "\n".join("\t".join(e) for e in es) + "\n", "x.vpr", "x.vpr.map")
def pm(mt): return [l.split("\t") for l in mt.split("\n") if l]
def delete(lines, es, i):
    return lines[:i-1] + lines[i:], [[str(int(e[0]) - (1 if int(e[0]) > i else 0))] + e[1:] for e in es if int(e[0]) != i]
def insert_after(lines, es, i, text):
    return lines[:i] + [text] + lines[i:], [[str(int(e[0]) + (1 if int(e[0]) > i else 0))] + e[1:] for e in es]
def swap(lines, es, i):
    nl = list(lines); nl[i-1], nl[i] = nl[i], nl[i-1]
    return nl, [[str(i+1 if int(e[0]) == i else i if int(e[0]) == i+1 else int(e[0]))] + e[1:] for e in es]
res = collections.Counter(); clean = collections.defaultdict(list); nb = 0
BIND = re.compile(r"^(\s*)(b__\d+) := (.*)$")
for f in sorted(os.listdir(corpus)):
    if not f.endswith(".vpr"): continue
    lines = open(os.path.join(corpus, f)).read().split("\n"); es = pm(open(os.path.join(corpus, f + ".map")).read())
    base = sorted(lint(lines, es))
    for i, L in enumerate(lines, 1):
        m = BIND.match(L)
        if not m: continue
        nb += 1
        ind, b, rhs = m.groups()
        assert lines[i].strip().startswith("assert ") and b in lines[i], (f, i)
        decl = next(j for j, l in enumerate(lines, 1) if l.strip() == f"var {b}: Ref")
        others = [x for x in re.findall(r"v_\w+__\d+", L)]
        muts = {}
        muts["assign_dropped"] = delete(lines, es, i)
        muts["decl_dropped"] = delete(lines, es, decl)
        muts["rhs_null"] = (lines[:i-1] + [f"{ind}{b} := null"] + lines[i:], es)
        muts["rhs_other_offset"] = (lines[:i-1] + [re.sub(r"\+ (\d+)\)$", lambda mm: f"+ {int(mm.group(1)) + 5})", L)] + lines[i:], es) if re.search(r"\+ \d+\)$", L) else None
        muts["reassigned_between"] = insert_after(lines, es, i, f"{ind}{b} := null")
        muts["assigned_after_row"] = swap(lines, es, i)
        muts["row_over_other_local"] = (lines[:i] + [re.sub(rf"\b{b}\b", others[0], lines[i])] + lines[i+1:], es) if others else None
        muts["decl_type_int"] = (lines[:decl-1] + [lines[decl-1].replace(": Ref", ": Int")] + lines[decl:], es)
        # a second, unrelated binding of the same name
        muts["assigned_twice_other_rhs"] = insert_after(lines, es, i - 1, f"{ind}{b} := null")
        for k, v in muts.items():
            if v is None: continue
            pr = sorted(lint(*v)); nm = k
            r = "refused" if len(pr) > len(base) else ("same" if pr == base else "diff")
            res[(k, r)] += 1
            if r != "refused": clean[k].append(f)
print("bindings", nb)
for (k, r), c in sorted(res.items()): print(f"{k:26s} {r:8s} {c}")
for k, v in clean.items(): print(k, "not refused ex:", sorted(set(v))[:2])
