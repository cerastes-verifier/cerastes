"""Part X row mutants (lint-owner's scratch tool, not a test).  Usage: xmut.py <lint dir> <corpus dir> [names.txt]"""
import sys, re, os, importlib.util, collections
from pathlib import Path
lintdir, corpus = sys.argv[1], sys.argv[2]
names = None
if len(sys.argv) > 3:
    names = set(open(sys.argv[3]).read().split())
p = Path(lintdir) / "scripts" / "lint_viper.py"
sys.path.insert(0, str(p.parent))
spec = importlib.util.spec_from_file_location("lv", str(p)); lv = importlib.util.module_from_spec(spec); sys.modules["lv"] = lv; spec.loader.exec_module(lv)
MSG = re.compile(r"(passes|returns) .*which may point outside the structures this function holds|passes a pointer, which may point outside")
def lint(vpr, mp):
    return lv.lint_vpr(vpr, mp, "x.vpr", "x.vpr.map")
def parse_map(mt):
    return [l.split("\t") for l in mt.split("\n") if l]
def unparse(es):
    return "\n".join("\t".join(e) for e in es) + "\n"
def drop(lines, es, i):  # i 1-based
    nl = lines[:i-1] + lines[i:]
    ne = [[str(int(e[0]) - (1 if int(e[0]) > i else 0))] + e[1:] for e in es if int(e[0]) != i]
    return nl, ne
def swap_next(lines, es, i):
    nl = list(lines); nl[i-1], nl[i] = nl[i], nl[i-1]
    ne = []
    for e in es:
        n = int(e[0]); 
        if n == i: n = i + 1
        elif n == i + 1: n = i
        ne.append([str(n)] + e[1:])
    return nl, ne
res = collections.Counter(); clean = collections.defaultdict(list); total = 0; nfiles = 0
rowcount = 0
for f in sorted(os.listdir(corpus)):
    if not f.endswith(".vpr"): continue
    if names and f[:-4] not in names: continue
    text = open(os.path.join(corpus, f)).read(); mt = open(os.path.join(corpus, f + ".map")).read()
    base = lint(text, mt)
    es = parse_map(mt); lines = text.split("\n")
    rows = [int(e[0]) for e in es if MSG.search(e[-1]) and e[1].startswith("assert") and e[2] == "permission"]
    # only rows whose vpr line is an assert
    rows = [i for i in rows if i <= len(lines) and lines[i-1].strip().startswith("assert ")]
    if not rows: continue
    nfiles += 1
    for i in rows:
        rowcount += 1
        L = lines[i-1]; ind = L[:len(L)-len(L.lstrip())]
        muts = {}
        muts["drop"] = drop(lines, es, i)
        muts["true"] = (lines[:i-1] + [ind + "assert true"] + lines[i:], es)
        muts["swap_next"] = swap_next(lines, es, i) if i < len(lines) else None
        def sub(pat, rep, name):
            m2, n = re.subn(pat, rep, L, count=1)
            if n: muts[name] = (lines[:i-1] + [m2] + lines[i:], es)
        sub(r" == null\)", " != null)", "null_flipped")
        sub(r"\(0 <= offset_of\([^()]*(\([^()]*\))*[^()]*\)\)", "true", "lower_bound_dropped")
        sub(r"<= len\(block_of", "< len(block_of", "upper_strict")
        sub(r"==> ", "==> true || ", "conclusion_weak")
        sub(r"len\(member\((\w+), 0\)\) == 1", r"len(member(\1, 0)) == 9", "length_fact_wrong")
        sub(r"\(\(([^ ()]+) != null\) && \(offset_of\(\1\) < len\(block_of\(\1\)\)\)\) ==>", "false ==>", "guard_false")
        # map category changed
        es2 = [e[:2] + ["internal"] + e[3:] if int(e[0]) == i else e for e in es]
        muts["map_category"] = (lines, es2)
        for k, v in muts.items():
            if v is None: continue
            nl, ne = v
            pr = lint("\n".join(nl), unparse(ne))
            total += 1
            res[(k, "refused" if sorted(pr) != sorted(base) and len(pr) > len(base) else ("same" if sorted(pr) == sorted(base) else "diff"))] += 1
            if len(pr) <= len(base) and sorted(pr) == sorted(base): clean[k].append(f)
print("files", nfiles, "rows", rowcount, "mutants", total)
for (k, r), c in sorted(res.items()): print(f"{k:22s} {r:8s} {c}")
for k, v in clean.items(): print(k, "clean ex:", v[:2])
