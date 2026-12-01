import re, sys
from pathlib import Path
L = Path(sys.argv[1]).read_text().split("\n")
MUTS = []
a = next(i for i, l in enumerate(L) if l.startswith("method f_f__0("))
b = next(i for i, l in enumerate(L) if l.startswith("method f_g__1("))
fl = [i + 1 for i in range(a, b) if "len(member(p_p__0, 1)) == 4" in L[i]]
gl = [i + 1 for i in range(b, len(L)) if "len(member(p_q__0, 1)) == 9" in L[i] and not L[i].startswith("method")]
print("# f lines with the fact of member 1 (== 4):", fl[:6], " g lines (== 9):", gl[:6])
print("# f's first such line:", L[fl[0] - 1].strip()[:330])
for ln in fl[:2]:
    MUTS.append((f"f:{ln} len(member(p, 1)) == 4 -> 9 (K states 9 at member 1)", ln, "len(member(p_p__0, 1)) == 4", "len(member(p_p__0, 1)) == 9"))
    MUTS.append((f"f:{ln} len(member(p, 1)) == 4 -> 5 (no allocation states 5)", ln, "len(member(p_p__0, 1)) == 4", "len(member(p_p__0, 1)) == 5"))
MUTS.append(("f: == 4 -> 9 on EVERY line of f and its wf (consistent)", [(i + 1, "len(member(p_p__0, 1)) == 4", "len(member(p_p__0, 1)) == 9") for i in range(len(L)) if "len(member(p_p__0, 1)) == 4" in L[i]]))
MUTS.append(("f: == 4 -> 5 on EVERY line (consistent, a count no allocation states)", [(i + 1, "len(member(p_p__0, 1)) == 4", "len(member(p_p__0, 1)) == 5") for i in range(len(L)) if "len(member(p_p__0, 1)) == 4" in L[i]]))
for ln in gl[:1]:
    MUTS.append((f"g:{ln} len(member(q, 1)) == 9 -> 4 (M states 4 at member 1)", ln, "len(member(p_q__0, 1)) == 9", "len(member(p_q__0, 1)) == 4"))
MUTS.append(("g: == 9 -> 4 on EVERY line (consistent; M states 4 at member 1)", [(i + 1, "len(member(p_q__0, 1)) == 9", "len(member(p_q__0, 1)) == 4") for i in range(len(L)) if "len(member(p_q__0, 1)) == 9" in L[i]]))
MUTS.append(("g: == 9 -> 3 on EVERY line (3 is no count at member 1)", [(i + 1, "len(member(p_q__0, 1)) == 9", "len(member(p_q__0, 1)) == 3") for i in range(len(L)) if "len(member(p_q__0, 1)) == 9" in L[i]]))
