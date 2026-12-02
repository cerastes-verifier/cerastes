import sys, re, importlib.util
from pathlib import Path
def load(root, tag):
    sp = importlib.util.spec_from_file_location(tag, f"{root}/scripts/lint_viper.py")
    m = importlib.util.module_from_spec(sp); sys.modules[sp.name] = m; sys.path.insert(0, f"{root}/scripts"); sp.loader.exec_module(m); sys.path.pop(0); return m
new = load(".", "lvnew"); weak = load("build/e1e2f-lw3/weak1", "lvweak")
D = Path("scripts/testdata")
FILTER = ("`decreases` clause", "`decreases _`", "without a `decreases`")
def pr(m, t, mp): return [p for p in m.lint_vpr(t, mp, "t.vpr", "t.vpr.map") if not any(x in p for x in FILTER)]
rels = sys.argv[1:]
for rel in rels:
    text = (D/f"{rel}.vpr").read_text(); mp = (D/f"{rel}.vpr.map").read_text()
    lines = text.split("\n")
    heads = [i for i,l in enumerate(lines) if l.startswith("method ") and "cerastes:struct-types" in l]
    for hi in heads:
        end = next((j for j in range(hi+1,len(lines)) if lines[j].startswith("method ")), len(lines))
        ents = lines[hi].split("cerastes:struct-types")[1].split()
        for e in ents:
            root = e.split("=")[0]
            nums = set()
            for j in range(hi+1,end):
                if root in lines[j]:
                    nums |= set(int(x) for x in re.findall(r"\([jk] < ([0-9]+)\)", lines[j]))
            for old in sorted(nums):
                for new_n in (2,3,4):
                    if new_n == old: continue
                    for mode in ("rows-only","rows+facts"):
                        t = list(lines); n=0
                        for j in range(hi+1,end):
                            if root in t[j] and t[j].lstrip().startswith(("requires","ensures")):
                                s = t[j]
                                s = s.replace(f"(j < {old})", f"(j < {new_n})").replace(f"(k < {old})", f"(k < {new_n})")
                                if mode == "rows+facts": s = re.sub(rf"(, [0-9]+\)\) == ){old}\b", rf"\g<1>{new_n}", s)
                                n += s != t[j]; t[j] = s
                        if not n: continue
                        tt = "\n".join(t)
                        a, b = pr(new, tt, mp), pr(weak, tt, mp)
                        flag = "KILLS" if a and not b else ("same-refused" if a else "both-clean")
                        print(rel, lines[hi][:40], root, old, "->", new_n, mode, flag, "|", (a[0][:110] if a else ""))
