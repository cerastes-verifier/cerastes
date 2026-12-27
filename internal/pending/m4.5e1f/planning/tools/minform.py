#!/usr/bin/env python3
"""Planning spike for M4.5e1f (question 238): rewrite the emitted Viper of a call that lends a read range of scalars so that
its amount takes the least permission over the range (two fresh locals per field, declared in place, defined by two tagged
inhales) where the base text takes the first slot's.  Writes <out> and <out>.origin (new line -> base line, 0 for a new line)."""
import re, sys
FIRST = re.compile(r"^(\s*)assert !\(\((t__\d+) > 0\) && \(\(perm\(loc\(block_of\((t__\d+)\), offset_of\(\3\)\)\.v_(\w+)\) == none\) \|\| "
                   r"\(perm\(loc\(block_of\(\3\), offset_of\(\3\)\)\.d_\4\) == none\)\)\)$")
TAG = "// cerastes:inhale-ok the least share over a range (record 0080 item 1)"
def main(src, dst):
    lines = open(src).read().split("\n")
    out, origin, pending, n = [], [], [], 0
    for i, line in enumerate(lines, 1):
        m = FIRST.match(line)
        if m:
            pending.append((m.group(1), m.group(2), m.group(3), m.group(4)))
            out.append(line); origin.append(i); continue
        hit = None
        for p in pending:
            ind, c, b, f = p
            first = f"loc(block_of({b}), offset_of({b}))"
            if re.match(r"^\s*t__\d+ := ", line) and f"perm({first}.v_{f})" in line:
                hit = p; break
        if hit:
            ind, c, b, f = hit
            pending.remove(hit)
            first = f"loc(block_of({b}), offset_of({b}))"
            rng = f"((offset_of({b}) <= k) && (k < (offset_of({b}) + {c})))"
            new = line
            for fld in ("v_", "d_"):
                lm, lw = f"lm__{n}", f"lw__{n}"; n += 1
                wr = f"((offset_of({b}) <= {lw}) && ({lw} < (offset_of({b}) + {c})))"
                grp = [f"{ind}var {lm}: Perm", f"{ind}var {lw}: Int",
                       f"{ind}inhale ({c} > 0) ==> (forall k: Int :: {{ loc(block_of({b}), k) }} {rng} ==> ({lm} <= perm(loc(block_of({b}), k).{fld}{f}))) {TAG}",
                       f"{ind}inhale ({c} > 0) ==> ({wr} && ({lm} == perm(loc(block_of({b}), {lw}).{fld}{f}))) {TAG}"]
                out.extend(grp); origin.extend([0] * 4)
                new = new.replace(f"perm({first}.{fld}{f})", lm)
            out.append(new); origin.append(i); continue
        out.append(line); origin.append(i)
    if pending:
        sys.exit(f"{src}: {len(pending)} first-slot row(s) with no amount assignment found")
    open(dst, "w").write("\n".join(out))
    open(dst + ".origin", "w").write("\n".join(str(x) for x in origin))
    print(f"{dst}: {n // 2} range lend(s) rewritten")
main(sys.argv[1], sys.argv[2])
