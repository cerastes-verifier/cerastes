# a fix tried as a scan: (1) the condition of a keep row speaks of the ghost's own place, and not of that place against itself; (2) a tie `hvq_(i) == hv_e..` puts the ghost at loc(block_of(X), i){steps}
import sys, re; sys.path.insert(0, "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/audit-al2")
from h import *
norm = lambda s: re.sub(r"_(?:pre|post)(?![\w$'])", "_@", s)
def conds(c):
    """the alternatives of a keep condition"""
    s = lv._split_top(c[1:-1], " || ") if lv._one_group(c) else [c]
    return [x for y in s for x in conds(y)] if len(s) > 1 else [c]
def place_of(c):
    """the places a keep alternative may be about: E of a guard, the left side of a cover's test, a side of (A == B); [] where it compares a place with itself"""
    def conj(c):
        s = lv._split_top(c[1:-1], " && ") if lv._one_group(c) else [c]
        return [x for y in s for x in conj(y)] if len(s) > 1 else [c]
    out = []
    cs = conj(c)
    for x in cs:
        if not lv._one_group(x): continue
        s = lv._split_top(x[1:-1], " == ")
        if len(s) != 2: continue
        a, b = s
        if a.startswith("block_of(") and lv._group_end(a, 8) == len(a) - 1:
            e = a[9:-1]
            if b == a or f"(offset_of({e}) <= offset_of({e}))" in cs: continue
            out.append(e)
        elif re.fullmatch(r"GB_[\w$']+\(\)", a) and a == b:
            m = next((m for y in cs if (m := re.fullmatch(r"\(0 <= offset_of\((.+)\)\)", y))), None)
            if m: out.append(m.group(1))
        elif a != b:
            if any(p == f"loc(block_of({q}), offset_of({q}) + 0)" for p, q in ((a, b), (b, a))): continue
            out += [a, b]
    return out
def scan(text):
    lines = text.split("\n"); bad = []; i = 0
    while i < len(lines):
        if re.match(r"method [\w$']+__wf\(", lines[i]):
            j = i
            while lines[j] != "}" : j += 1
            req = [(n, lines[n].strip()[len("requires "):]) for n in range(i, j) if lines[n].startswith("  requires ")]
            body = "\n".join(lines[n] for n in range(i, j) if not lines[n].startswith("  requires "))
            places = {}
            for n, r in req:
                m = lv.RO_TIE_RE.fullmatch(r)
                if m and lv.ro_ghost_states(m["a"], m["b"]) == "same" and m["a"].startswith("hv_e"):
                    s = lv._split_top(m["cond"][1:-1], " == ")
                    if len(s) == 2:
                        for g, p in zip((m["a"], m["b"]), s): places.setdefault(re.sub(r"_(pre|post)$", "", g), norm(p))
            for n, r in req:
                m = lv.RO_TIE_RE.fullmatch(r)
                if m and lv.ro_ghost_states(m["a"], m["b"]) == "both" and m["a"].startswith("hv_e"):
                    g = re.sub(r"_(pre|post)$", "", m["a"])
                    for c in conds(m["cond"]):
                        ps = place_of(c); want = places.get(g)
                        if not ps or (want is not None and want not in [norm(p) for p in ps]) or (want is None and not any(p in body for p in ps)):
                            bad.append((n + 1, "keep", g, want, ps[:2]))
                q = re.fullmatch(r"hvq_[\w$']+?__(?P<x>p_[\w$']+?__[0-9]+)(?P<s>(?:_m[0-9]+)*)_(?:pre|post)\((?P<i>.+)\) == (?P<h>hv_e[0-9]+(?:_m[0-9]+)*)_(?:pre|post)", r)
                if q:
                    p = f"loc(block_of({q['x']}), {q['i']})"
                    for k in q["s"].split("_m")[1:]: p = f"loc(member({p}, {k}), 0)"
                    want = places.get(q["h"])
                    if want is not None and norm(p) != want: bad.append((n + 1, "hvq", q["h"], want, p))
            i = j
        i += 1
    return bad
if __name__ == "__main__":
    files = rows = 0
    for f in sys.argv[1:]:
        t = open(f).read()
        if "cerastes:read-only-global" not in t or "hv_e" not in t: continue
        files += 1; b = scan(t); 
        if b: rows += len(b); print(os.path.basename(f), len(b), str(b[0])[:420])
    print("files with a tag and an element ghost:", files, "rows reported:", rows)
