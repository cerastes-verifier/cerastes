import sys, re
sys.path.insert(0, "/tmp/claude-1000/s/477356763462/scratchpad/ql")
import h
from pathlib import Path
lv = h.lv
D = Path(h.W) / "scripts/testdata/q668_lends"
tot = {"paren-dropped-before-div": [0, 0], "div-appended": [0, 0]}
examples = {}
for p in sorted(D.glob("lend_*.vpr")):
    text = h.read(p); mp = h.read_map(p)
    src, decls, _p, _b = lv.masked_source(text)
    lines = text.split("\n")
    for d in decls:
        if d.kind != "method" or not d.has_body:
            continue
        live, cells = lv._held_lend_rows(src, d)
        for n in range(d.body_line + 1, d.end_line + 1):
            code = lines[n - 1]
            if "? (write" not in code or lv.SNAPSHOT_ASSIGN_RE.match(code):
                continue
            done = set()
            for start, end, kind, x, field in lv._lend_heads(code):
                first, last, terms = lv._lend_chain_parse(code, start, end)
                if not terms:
                    continue
                muts = []
                if first > 0 and last < len(code) and code[first - 1] == "(" and code[last] == ")" and code[last + 1:last + 4] == " / ":
                    muts.append(("paren-dropped-before-div", code[:first - 1] + code[first:last] + code[last + 1:]))
                if not (first > 0 and code[first - 1] == "(" and last < len(code) and code[last] == ")"):
                    # unparenthesized chain (the whole right-hand side or an argument): a division appended
                    muts.append(("div-appended", code[:last] + " / 3" + code[last:]))
                for cls, new in muts:
                    if tot[cls][0] >= 60:
                        continue
                    t2 = "\n".join(lines[:n - 1] + [new] + lines[n:])
                    probs = lv.lint_vpr(t2, mp, "t.vpr", "t.vpr.map")
                    tot[cls][0] += 1
                    if not probs:
                        tot[cls][1] += 1
                        examples.setdefault(cls, (p.name, n, new.strip()[:260]))
for cls, (n, acc) in tot.items():
    print(f"{cls}: {n} mutants, ACCEPTED by the full lint (no problem at all): {acc}")
for cls, ex in examples.items():
    print("example", cls, ex)
