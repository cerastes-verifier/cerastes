"""usage: lintcmp.py <new lint> <vpr> <out>.  Base and new lint over mutants of one file with the row: which texts does the NEW lint accept that the BASE lint refuses, and the reverse?"""
import importlib.util, sys, re, difflib, time
W = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14"; S = W + "/build/s14/s1"
sys.path.insert(0, S + "/base0-wt/scripts")
def load(name, path):
    sp = importlib.util.spec_from_file_location(name, path); m = importlib.util.module_from_spec(sp); sys.modules[name] = m; sp.loader.exec_module(m); return m
base = load("lint_base", S + "/base0-wt/scripts/lint_viper.py"); new = load("lint_new", sys.argv[1])
def amap(old, nw, text):
    where = {}
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, old, nw, autojunk=False).get_opcodes():
        if tag == "equal" or (tag == "replace" and i2 - i1 == j2 - j1):
            for k in range(i2 - i1): where[i1 + k + 1] = j1 + k + 1
    out = []
    for raw in text.split("\n"):
        if raw.strip() and int(raw.split("\t", 1)[0]) in where:
            h, r = raw.split("\t", 1); out.append(f"{where[int(h)]}\t{r}")
        elif not raw.strip(): out.append(raw)
    return "\n".join(out)
p = sys.argv[2]; L = open(p).read().split("\n"); M = open(p + ".map").read()
isrow = lambda l: re.match(r"^\s+assert \(", l) is not None and "!= block_of(" in l and l.count("!= null") == 2 and "block_of(loc(member(" in l
def verdict(m, nw): return m.lint_vpr("\n".join(nw), amap(L, nw, M), "t.vpr", "t.vpr.map")
rows = [i for i, l in enumerate(L) if isrow(l)]
# per block: head .. close
blocks = []
for i, l in enumerate(L):
    if re.match(r"\s+if \(perm\(PL_\w+\(.*\)\) < write\) \{$", l):
        c = next(k for k in range(i, len(L)) if L[k] == l[:len(l)-len(l.lstrip())] + "}"); blocks.append((i, c))
muts = {}
def add(name, nw):
    if nw != L: muts.setdefault("\n".join(nw), (name, nw))
strip = [l for i, l in enumerate(L) if i not in set(rows)]
add("all rows dropped (the base's text)", strip)
ids = sorted({m for l in L for m in re.findall(r"\b[pv]_\w+__\d+\b|\bres\b", l)})
for (h, c) in blocks:
    rs = [r for r in rows if h < r < c]
    if not rs: continue
    lo = h
    while "!= block_of(" in L[lo - 1]: lo -= 1
    for i in range(lo, c + 1):
        if not any(isrow(L[k]) or "!= block_of(" in L[k] for k in (i-1, i, i+1)): continue
        add(f"del {i+1}", L[:i] + L[i+1:]); add(f"dup {i+1}", L[:i+1] + L[i:]); 
        if i < c: add(f"swap {i+1}", L[:i] + [L[i+1], L[i]] + L[i+2:])
    for r in rs:
        rest = L[:r] + L[r+1:]
        for j in range(lo, c + 3): add(f"move {r+1}->{j+1}", rest[:j] + [L[r]] + rest[j:])
        for j in range(lo, c + 3): add(f"copy {r+1}->{j+1}", L[:j] + [L[r]] + L[j:])
        for a, b in (("!= block_of(", "== block_of("), ("==> (block_of", "==> true || (block_of"), ("assert ", "inhale "), ("assert ", "assume "), ("assert ", "exhale "), ("!= null) ==> ((", "== null) ==> (("), (" ==> (block_of", " && (block_of"), ("assert (", "assert  ("), (".v_ptr", ".d_ptr")):
            t = L[r].replace(a, b, 1); add(f"edit {r+1} {a!r}->{b!r}", L[:r] + [t] + L[r+1:])
        for q in ids + ["null"]:
            t = re.sub(r"!= block_of\(\w+\)\)\)$", f"!= block_of({q})))", L[r]); add(f"site {r+1} {q}", L[:r] + [t] + L[r+1:])
            t = L[r].replace(re.match(r"\s*assert \((.*?) != null\)", L[r]).group(1), q); add(f"arg {r+1} {q}", L[:r] + [t] + L[r+1:])
    add(f"rows of block {h+1} dropped", [l for i, l in enumerate(L) if i not in rs])
    add(f"rows of block {h+1} reversed", [L[rs[len(rs)-1-rs.index(i)]] if i in rs else l for i, l in enumerate(L)])
    seps = list(range(lo, h))
    for s in seps:
        q = re.search(r"!= block_of\((\w+)\)", L[s]).group(1)
        drop = {s} | {r for r in rs if L[r].endswith(f"!= block_of({q})))")}
        add(f"site {q} dropped at the root and in block {h+1}", [l for i, l in enumerate(L) if i not in drop])
    if seps: add(f"every site dropped, block {h+1}", [l for i, l in enumerate(L) if i not in set(seps) | set(rs)])
t0 = time.time(); tab = {}; news = []
print(p.split("/")[-1], "lines", len(L), "rows", len(rows), "blocks", len(blocks), "mutants", len(muts), "| clean: base", len(verdict(base, L)), "new", len(verdict(new, L)))
print("  base's text: base", len(verdict(base, strip)), "new", len(verdict(new, strip)))
import random; order = list(muts.values()); random.Random(1208).shuffle(order); done = 0
for name, nw in order:
    if time.time() - t0 > float(sys.argv[3]): print('  STOPPED at the time limit after', done); break
    done += 1
    b, n = verdict(base, nw), verdict(new, nw)
    k = ("base " + ("accepts" if not b else "refuses"), "new " + ("accepts" if not n else "refuses")); tab[k] = tab.get(k, 0) + 1
    if not n:
        less = [l for l in nw if not isrow(l)]; b2 = verdict(base, less); k2 = "base without the rows " + ("ACCEPTS too" if not b2 else "REFUSES <=="); tab[k2] = tab.get(k2, 0) + 1
        print("   NEW ACCEPTS:", name, "|", k2, "| base refuses:" if b else "| base accepts", (b or [""])[0][:200], flush=True); news.append((name, "base refuses" if b else "base accepts", (b or [""])[0][:160]))
print("  ", tab, f"{time.time()-t0:.0f}s")
