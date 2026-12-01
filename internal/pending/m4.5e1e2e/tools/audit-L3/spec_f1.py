# f1/f2: the groups of program_start AFTER the array of structures gq: plain (int[4]), x, y; lines read from the file named in argv[1]
import re, sys
from pathlib import Path
L = Path(sys.argv[1]).read_text().split("\n")
def find(pred): return [i + 1 for i, l in enumerate(L) if pred(l)]
ps = next(i + 1 for i, l in enumerate(L) if l.startswith("method program_start"))
pe = next(i + 1 for i, l in enumerate(L) if i + 1 > ps and l.strip() == "decreases _")
MUTS = []
xrow = next(i for i in range(ps, pe) if "acc(loc(GB_x__" in L[i - 1])
yrow = next(i for i in range(ps, pe) if "acc(loc(GB_y__" in L[i - 1])
MUTS.append(("x: initial value 7 -> 8", xrow, ".v_int == 7", ".v_int == 8"))
MUTS.append(("x: value dropped to an unknown range 0..0", xrow, ".v_int == 7", ".v_int == 7 || true") )
MUTS.append(("y's row replaced by a second row of x (two full permissions)", yrow, None, L[xrow - 1]))
MUTS.append(("y: `false` appended", yrow, "acc(lvloc(GB_y", "false && acc(lvloc(GB_y"))
for i in range(ps, pe):
    l = L[i - 1]
    if "GB_plain__" in l and l.strip().startswith("ensures forall"):
        m = re.search(r"\(k < (\d+)\)", l)
        MUTS.append((f"plain:{i} count k+1", i, f"(k < {m.group(1)})", f"(k < {int(m.group(1)) + 1})"))
        if ".v_int)" in l: MUTS.append((f"plain:{i} acc v->d", i, ".v_int)", ".d_int)"))
    if "GB_plain__" in l and re.search(r"\.v_int == \d+$", l.strip()):
        MUTS.append((f"plain:{i} value +1", i, None, re.sub(r"== (\d+)$", lambda m: f"== {int(m.group(1)) + 1}", l)))
    if "GB_gq__" in l and l.strip().startswith("ensures forall") and "len(member" not in l and "(k < 2)" in l:
        MUTS.append((f"gq:{i} count k+1 (control: the first group)", i, "(k < 2)", "(k < 3)"))
MUTS.append(("program_start: `ensures false` in place of y's row", yrow, None, "  ensures false"))
