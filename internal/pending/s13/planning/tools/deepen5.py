#!/usr/bin/env python3
"""deepen.py <in.vpr> <out.vpr> <depth>: make every fold on demand of a node predicate recursive to <depth> levels.
Writes <out.vpr>.lines: for each output line, the input line it stands for.  Prints counts."""
import re, sys
ID = r"[A-Za-z_][A-Za-z0-9_]*"
PRED = r"PL_[A-Za-z0-9_]*__[0-9]+"
CNT = 0
def dflag(lk):
    i = lk.rindex(".v_"); return lk[:i] + ".d_" + lk[i+3:]
def main():
    src, out, depth = sys.argv[1], sys.argv[2], int(sys.argv[3])
    L = open(src).read().split("\n")
    # links of each predicate, in member order
    links = {}
    for i, l in enumerate(L):
        m = re.match(rf"^predicate ({PRED})\(p: Ref\)", l)
        if m:
            body = L[i+1]
            links[m.group(1)] = [(c, k, f) for c, k, f in re.findall(rf"acc\(({PRED})\(loc\(member\(p, (\d+)\), 0\)\.(v_\w+)\), write\)", body)]
    head = re.compile(rf"^(\s*)if \(perm\(({PRED})\((.+)\)\) < write\) \{{\s*$")
    def block(i):
        ind = head.match(L[i]).group(1)
        j = i + 1
        while L[j] != ind + "}":
            j += 1
        return j
    # templates: predicate -> list of body lines with the argument replaced by \0
    tmpl = {}
    def subst(line, a, b):
        if re.fullmatch(ID, a):
            return re.sub(rf"(?<![\w.]){re.escape(a)}(?!\w)", lambda m: b, line)
        return line.replace(a, b)
    for i, l in enumerate(L):
        m = head.match(l)
        if m and m.group(2) not in tmpl and m.group(3) != "null":
            j = block(i)
            ind = len(m.group(1))
            tmpl[m.group(2)] = [subst(x[ind:], m.group(3), "\0") for x in L[i+1:j]]
    import json, os
    G = json.load(open(os.environ['TMPL'])) if os.environ.get('TMPL') and os.path.exists(os.environ['TMPL']) else {}
    if os.environ.get('TMPL_OUT'):
        bodies = {}
        for i, l in enumerate(L):
            m = re.match(rf"^predicate ({PRED})\(p: Ref\)", l)
            if m: bodies[m.group(1)] = L[i+1].strip()
        print(json.dumps({p + '|' + bodies[p]: t for p, t in tmpl.items()})); return
    for i, l in enumerate(L):
        m = re.match(rf"^predicate ({PRED})\(p: Ref\)", l)
        if m and m.group(1) not in tmpl and m.group(1) + '|' + L[i+1].strip() in G:
            tmpl[m.group(1)] = G[m.group(1) + '|' + L[i+1].strip()]
    owner = {}
    cur = None; ms = [i for i, l in enumerate(L) if l.startswith("method ")] + [len(L)]
    CAP = int(os.environ.get("CAP", "8"))
    for a, b in zip(ms, ms[1:]):
        t = "\n".join(L[a:b]); B = 0
        for v in set(re.findall(r"if \(\(\((v_\w+) != null\) && \(perm\(loc\(member\(\1, \d+\), 0\)\.v_\w+\) == none\)\)", t)):
            B += max(1, len(re.findall(rf"(?m)^\s*{v} := ", t)) - len(re.findall(rf"(?m)^\s*f_free__\d+\({v}\)", t)))
        B += len(set(re.findall(r"unfold acc\(PL_\w+\((loc\(member\(.*)\), write\)", t)))
        for i in range(a, b): owner[i] = min(max(B, 1), CAP)
    SNAP = os.environ.get("SNAP", "1") == "1"
    res, lines, stats = [], [], {"blocks": 0, "deep": 0, "notmpl": 0}
    def emit(text, n):
        res.append(text); lines.append(n)
    SITES = []
    def body(pred, a, rows, ind, d, origin):
        """rows: (text, line or None).  With d > 1: every link's empty instance and nested block first, in member order, then every link's rows (held, liveness), then the rest"""
        ls = links.get(pred, [])
        rows = [(t.strip() if n is None else t.strip(), n) for t, n in rows]
        held = {f"assert ({a} != null) ==> (perm({c}(loc(member({a}, {k}), 0).{f})) >= write)": (c, f"loc(member({a}, {k}), 0).{f}") for c, k, f in ls}
        def out(t, n, extra=""): emit(ind + extra + t, n if n is not None else origin)
        if d <= 1 or a == "null":
            deep = 0
            for t, n in rows:
                if t.startswith("}"): deep -= 1
                out(t, n, "  " * deep)
                if t.endswith("{"): deep += 1
            return
        first = next(i for i, (t, n) in enumerate(rows) if t.startswith("if ("))          # the first link's null fold
        pre, rest = rows[:first], rows[first:]
        segs, i = [], 0
        while i < len(rest) and rest[i][0].startswith("if ("):
            segs.append((rest[i:i+3], rest[i+3:i+5])); i += 5
        tail = rest[i:]
        for t, n in pre: out(t, n)
        for nf, hl in segs:
            c, lk = held[hl[0][0]]; o = hl[0][1] if hl[0][1] is not None else origin
            out(nf[0][0], nf[0][1]); out(nf[1][0], nf[1][1], "  "); out(nf[2][0], nf[2][1])
            if c not in tmpl: stats["notmpl"] += 1; continue
            stats["deep"] += 1
            out(f"if ((((({a} != null) && (perm({lk}) > none)) && {dflag(lk)}) && ({lk} != null)) && (perm({c}({lk})) < write)) {{", o)
            for q in SITES: out(f"assert ({lk} != null) ==> (block_of({lk}) != block_of({q}))", o, "  ")
            body(c, lk, [(x.replace("\0", lk), None) for x in tmpl[c]], ind + "  ", d - 1, o)
            out("}", o)
        for nf, hl in segs:
            for t, n in hl: out(t, n)
        for t, n in tail: out(t, n)
    i = 0
    while i < len(L):
        m = head.match(L[i])
        if m:
            j = block(i)
            stats["blocks"] += 1
            SITES.clear(); q = i - 1
            while q >= 0 and (sm := re.match(r"^\s*(?:assert \((.+) != null\) ==> \(block_of\((.+)\) != block_of\((\w+)\)\)|if .*|fold .*|\}|assert .*)\s*$", L[q])) is not None and i - q < 60:
                if sm.group(3) and sm.group(1) == m.group(3) and sm.group(3) not in SITES: SITES.append(sm.group(3))
                if sm.group(3) is None and L[q].lstrip().startswith("assert ") and SITES: break
                q -= 1
            emit(L[i], i + 1)
            body(m.group(2), m.group(3), [(L[q], q + 1) for q in range(i + 1, j)], m.group(1) + "  ", owner.get(i, 1) if depth == 0 else depth, None)
            emit(L[j], j + 1)
            i = j + 1
        else:
            emit(L[i], i + 1); i += 1
    # declare the snapshots at the top of the method that uses them
    o2, l2 = [], []
    starts = [i for i, l in enumerate(res) if l.startswith("method ")] + [len(res)]
    for q, i in enumerate(starts[:-1] if starts[:-1] else []):
        pass
    pos = 0
    for q in range(len(starts) - 1):
        a, b = starts[q], starts[q + 1]
        o2 += res[pos:a]; l2 += lines[pos:a]
        seg = res[a:b]; sl = lines[a:b]
        used = sorted(set(re.findall(r"\bfd__\d+\b", "\n".join(seg))), key=lambda x: int(x[4:]))
        if used:
            br = seg.index("{")
            seg = seg[:br+1] + [f"  var {u}: Ref" for u in used] + seg[br+1:]; sl = sl[:br+1] + [sl[br]] * len(used) + sl[br+1:]
        o2 += seg; l2 += sl; pos = b
    if len(starts) > 1: res, lines = o2, l2
    open(out, "w").write("\n".join(res))
    open(out + ".lines", "w").write("\n".join(map(str, lines)))
    print(src.split("/")[-1], stats)
main()
