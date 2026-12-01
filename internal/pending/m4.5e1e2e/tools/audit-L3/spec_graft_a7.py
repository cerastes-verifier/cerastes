# pa/a7_gcopy_local.c (struct Q { int n; int a[2]; }; static struct Q gq[3]; main: struct Q v[2]; copies between v and gq): the CONTROL with a LOCAL array's slot
# (from) pa/a4_gmatrix_beside.c (struct S { int a[5]; int n; }; static int gm[3][2]; static struct S gs[2]; main copies gs[0] = gs[1] and reads gm): grafts of a slot rooted at a decay local, a chain below it and rows over the chain
import re, sys
from pathlib import Path
L = Path(sys.argv[1]).read_text().split("\n")
main = next(i + 1 for i, l in enumerate(L) if l.startswith("method f_main__"))
VL = max(i + 1 for i, l in enumerate(L) if i + 1 > main and re.match(r"^\s*var \w+: \w+$", l))
FL = next(i + 1 for i, l in enumerate(L) if i + 1 > main and re.match(r"^\s*assert forall k: Int :: \{ loc\(block_of\((t__\d+)\), k\) \} \(\(0 <= k\) && \(k < \d+\)\) ==> loc\(block_of\(\1\), k\)\.d_\w+$", l))
N = re.search(r"\(k < (\d+)\)", L[FL - 1]).group(1)
GM = next(m.group(1) for l in L if (m := re.match(r"^\s*(\w+) := alloc_arr_struct_\w+\(2\)$", l)))
GS = next(m.group(1) for l in L if (m := re.match(r"^\s*(\w+) := loc\(GB_gq__\d+\(\), 0\)$", l)))
call = next(i + 1 for i, l in enumerate(L) if i + 1 > FL and re.match(r"^\s*copy_arr_", l))
AT = call  # the grafted statements go right after the copy call
F = "loc(block_of(u__9), k)"
def rows(n): return {
  "the flags row": f"  assert forall k: Int :: {{ {F} }} ((0 <= k) && (k < {n})) ==> {F}.d_int",
  "KEPT FLAG old(F.d) ==> F.d": f"  assert forall k: Int :: {{ {F} }} ((0 <= k) && (k < {n})) ==> (old({F}.d_int) ==> {F}.d_int)",
  "the type's range": f"  assert forall k: Int :: {{ {F} }} ((0 <= k) && (k < {n})) ==> (((-2147483648) <= {F}.v_int) && ({F}.v_int <= 2147483647))",
  "flag ==> range": f"  assert forall k: Int :: {{ {F} }} ((0 <= k) && (k < {n})) ==> ({F}.d_int ==> (((-2147483648) <= {F}.v_int) && ({F}.v_int <= 2147483647)))",
  "the flags row under a guard": f"  assert (0 <= 0) ==> (forall k: Int :: {{ {F} }} ((0 <= k) && (k < {n})) ==> {F}.d_int)",
  "exhale acc(F.v)": f"  exhale forall k: Int :: {{ {F} }} ((0 <= k) && (k < {n})) ==> acc({F}.v_int)",
}
def graft(ga, chain, row, n, extra_vars=()):
    ops = [("ins", VL, "  var x__9: Ref", None), ("ins", VL, "  var u__9: Ref", None)] + [("ins", VL, f"  var {v}: Ref", None) for v in extra_vars]
    ops += [("ins", AT, f"  x__9 := loc(block_of({ga}), offset_of({ga}) + 1)", None)] + [("ins", AT, c, None) for c in chain] + [("ins", AT, rows(n)[row], FL)]
    return ops
direct = ["  u__9 := loc(member(x__9, 1), 0)"]
nested = ["  w__9 := loc(member(x__9, 0), 0)", "  u__9 := loc(member(w__9, 1), 0)"]
GRAFTS = []
for tag, ga in (("SARR global gq (the admitted text)", GS), ("LOCAL array v (the older slot root)", GM)):
    for row in rows(2):
        GRAFTS.append((f"{tag}: slot, member 1 chain, {row}, k < 2", graft(ga, direct, row, 2)))
        GRAFTS.append((f"{tag}: slot, member 1 chain, the flags row, k < 3", graft(ga, direct, "the flags row", 3)))
for row in rows(2):
    GRAFTS.append((f"SARR gq: slot -> member 0 (cell n) -> member 1 chain, {row}, k < 2", graft(GS, nested, row, 2, ("w__9",))))
print(f"# real flags row {FL}: {L[FL - 1].strip()[:140]}; decay locals {GS} (sarr) {GM} (matrix)")

for row in rows(2):
    GRAFTS.append((f"LOCAL v: slot -> member 0 (cell n) -> member 1 chain, {row}, k < 2", graft(GM, nested, row, 2, ("w__9",))))
