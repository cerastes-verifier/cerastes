# e1_two_sarr_explicit.c.c23.vpr: the SECOND sarr global's group (gr, struct R { int n; int a[5]; }, 1 element); lines read from the file
import re, sys
from pathlib import Path
f = "build/audit-L3/pe/e1_two_sarr_explicit.c.c23.vpr"
L = Path(f).read_text().split("\n")
MUTS = []
gr = [i + 1 for i, l in enumerate(L) if "GB_gr__1" in l and l.strip().startswith("ensures forall") and "len(member" not in l]
gq = [i + 1 for i, l in enumerate(L) if "GB_gq__0" in l and l.strip().startswith("ensures forall") and "len(member" not in l]
for tag, rows in (("gr", gr), ("gq", gq)):
    for ln in rows:
        l = L[ln - 1]
        m = re.search(r"\(k < (\d+)\)", l)
        MUTS.append((f"{tag}:{ln} count k+1", ln, f"(k < {m.group(1)})", f"(k < {int(m.group(1)) + 1})"))
        m2 = re.search(r"\(j < (\d+)\)", l)
        if m2: MUTS.append((f"{tag}:{ln} count j+1", ln, f"(j < {m2.group(1)})", f"(j < {int(m2.group(1)) + 1})"))
        if ".v_int)" in l and "acc(" in l: MUTS.append((f"{tag}:{ln} acc v->d (doubled flag)", ln, ".v_int)", ".d_int)"))
        if l.rstrip().endswith(".d_int") and "acc(" not in l: MUTS.append((f"{tag}:{ln} flag row negated", ln, "==> loc(", "==> !loc("))
