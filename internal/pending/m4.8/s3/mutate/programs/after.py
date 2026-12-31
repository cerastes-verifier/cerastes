import json, collections, random
import load, mutate as mu
ex = {r["id"]: r for r in map(json.loads, open("exec.jsonl"))}
fz, drive = {}, {}
for f in ("fuzz.jsonl", "fuzz2.jsonl"):
    for r in map(json.loads, open(f)):
        if "functions" in r:
            drive.setdefault(r["file"], set()).update(r["functions"])
    for r in map(json.loads, open(f)):
        if "id" in r and set(r["in"]) & drive.get(r["id"].split(":")[0], set()) and any(v[0] in ("clean", "timeout") or v[0].startswith("bad") for v in r["res"].values()):
            fz[r["id"]] = r
S = load.survivors()
def bymain(i): return i in ex and (ex[i]["hits"] or 0) > 0
print("| place | survivors | run: main reaches the line | run: only by the bounded-input harness | not run |")
print("|---|---|---|---|---|")
tot = [0, 0, 0, 0]
for p in ["statement", "condition", "requires", "ensures", "invariant", "check", "pure/predicate body", "other"]:
    sub = [t for t in S if (t[3] == p if p != "other" else t[3].startswith(("other", "outside")))]
    a = sum(bymain(t[2].id) for t in sub)
    b = sum(not bymain(t[2].id) and t[2].id in fz for t in sub)
    row = [len(sub), a, b, len(sub) - a - b]
    tot = [x + y for x, y in zip(tot, row)]
    print(f"| {p} | " + " | ".join(map(str, row)) + " |")
print("| total | " + " | ".join(map(str, tot)) + " |")
left = [t for t in S if t[3] == "statement" and not bymain(t[2].id) and t[2].id not in fz]
print("statement survivors not run:", len(left))
rng = random.Random(20261231)
pick = rng.sample(sorted(left, key=lambda t: t[2].id), 30)
with open("sample30.txt", "w") as f:
    for i, t in enumerate(pick):
        m, src = t[2], t[1].source
        line = src.splitlines()[m.line - 1]
        f.write(f"{i+1}. {m.id.split('examples/')[-1]}\n    {line.strip()}   [col {m.column}]\n")
# annotations that a mutant may have made stronger, not run: read by hand
def stronger(m):
    return m.op in ("literal", "relop", "swap-arms", "swap-bitwise") or (m.op == "swap-logic" and m.original == "||")
strong = [t for t in S if t[3] in ("ensures", "invariant", "check") and stronger(t[2]) and not bymain(t[2].id) and t[2].id not in fz]
print("possibly-stronger annotation survivors not run:", len(strong), collections.Counter((t[3], t[2].op) for t in strong))
with open("strong.txt", "w") as f:
    for t in strong:
        m, src = t[2], t[1].source
        col = m.column - 1
        line = src.splitlines()[m.line - 1]
        f.write(f"{m.path.split('examples/')[-1]}:{m.line} {t[3][:3]} {m.original}->{m.new} | {line[:col].lstrip()}<<{line[col:col+len(m.original)]}>>{line[col+len(m.original):]}\n")

# --- the table again, an annotation counted as run when the function it belongs to is executed
cov = json.load(open("cov.json"))
def fn_run(t):
    s, m = t[1], t[2]
    rel = str(s.path.relative_to(load.TREE))
    if rel not in cov:
        return False
    hit = {int(k): v for k, v in cov[rel].items()}
    for sig in mu.function_signatures(s.source):
        if sig.decl_start <= m.start < sig.body_end:
            a, b = s.source.count("\n", 0, sig.decl_start) + 1, s.source.count("\n", 0, sig.body_end) + 1
            return any(hit.get(l, 0) > 0 for l in range(a, b + 1))
    return False
def reached(t):
    if t[2].id not in ex:
        return False
    if t[3] in ("requires", "ensures", "invariant", "check"):
        return fn_run(t) and bool(set(ex[t[2].id]["res"]) & {"cxx", "g1", "g2", "asan", "inv"})
    return (ex[t[2].id]["hits"] or 0) > 0
print("\nTABLE2\n| place | survivors | run: main reaches it | run: only by the bounded-input harness | not run |")
print("|---|---|---|---|---|")
tot = [0, 0, 0, 0]
for p in ["statement", "condition", "requires", "ensures", "invariant", "check", "pure/predicate body", "other"]:
    sub = [t for t in S if (t[3] == p if p != "other" else t[3].startswith(("other", "outside")))]
    a = sum(reached(t) for t in sub)
    b = sum(not reached(t) and t[2].id in fz for t in sub)
    row = [len(sub), a, b, len(sub) - a - b]
    tot = [x + y for x, y in zip(tot, row)]
    print(f"| {p} | " + " | ".join(map(str, row)) + " |")
print("| total | " + " | ".join(map(str, tot)) + " |")
import re
old = [t for t in S if t[3] in ("ensures", "invariant", "check", "requires") and reached(t) and stronger(t[2])]
def clause(t):
    c = mu.contract_clause(t[1].source, t[2].start)
    return t[1].source[c[1]:c[2]] if c else t[1].source.splitlines()[t[2].line - 1]
uneval = [t for t in old if re.search(r"cerastes_old|cerastes_seq|_values\(|cerastes_owns|cerastes_reads|cerastes_live", clause(t)) and t[3] != "requires"]
print("reached, possibly stronger, in a clause the run build may not evaluate:", len(uneval))
for t in uneval:
    m, src = t[2], t[1].source
    line = src.splitlines()[m.line - 1]; col = m.column - 1
    print(f"{m.path.split('examples/')[-1]}:{m.line} {t[3][:3]} {m.original}->{m.new} | {line[:col].lstrip()}<<{line[col:col+len(m.original)]}>>{line[col+len(m.original):]}"[:220])
