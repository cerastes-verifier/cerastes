# admission (1), variant b (rows placed after the copy call): rows of other kinds over the chain of a slot of a global array of structures (real text: a global element copy); lines are found by pattern in the file argv[1]
import re, sys
from pathlib import Path
L = Path(sys.argv[1]).read_text().split("\n")
fl = next(i + 1 for i, l in enumerate(L) if re.match(r"^\s*assert forall k: Int :: \{ loc\(block_of\((t__\d+)\), k\) \} \(\(0 <= k\) && \(k < \d+\)\) ==> loc\(block_of\(\1\), k\)\.d_\w+$", l))
m = re.match(r"^(\s*)assert forall k: Int :: \{ (loc\(block_of\((t__\d+)\), k\)) \} (\(\(0 <= k\) && \(k < (\d+)\)\)) ==> .*\.d_(\w+)$", L[fl - 1])
ind, F, T, R, N, ty = m.groups()
src_bind = next(i + 1 for i, l in enumerate(L) if re.match(rf"^\s*{re.escape(T)} := loc\(member\((t__\d+), (\d+)\), 0\)$", l))
bm = re.match(rf"^\s*{re.escape(T)} := loc\(member\((t__\d+), (\d+)\), 0\)$", L[src_bind - 1])
SLOT, K = bm.groups()
slot_bind = next(i + 1 for i, l in enumerate(L) if re.match(rf"^\s*{re.escape(SLOT)} := loc\(block_of\((\w+)\), offset_of\(\w+\) \+ ", l))
GA = re.match(rf"^\s*{re.escape(SLOT)} := loc\(block_of\((\w+)\)", L[slot_bind - 1]).group(1)
ga_bind = next(i + 1 for i, l in enumerate(L) if re.match(rf"^\s*{re.escape(GA)} := loc\(GB_", l))
dst = [i + 1 for i, l in enumerate(L) if i + 1 > fl and i + 1 <= fl + 3 and "acc(" in l and "forall" in l]
srcacc = [i + 1 for i, l in enumerate(L) if fl - 3 <= i + 1 < fl and "acc(" in l and "forall" in l]
pv = re.search(r", (t__\d+)\)$", L[srcacc[0] - 1]).group(1) if srcacc else "write"
H = f"forall k: Int :: {{ {F} }} {R} ==> "
rng = f"(((-2147483648) <= {F}.v_{ty}) && ({F}.v_{ty} <= 2147483647))"
call = next(i + 1 for i, l in enumerate(L) if i + 1 > fl and re.match(r'^\s*copy_arr_', l))
AT = next(i + 1 for i, l in enumerate(L) if i + 1 > call and l.strip().startswith('assert '))
ORIG_FL = fl
fl = AT
MUTS = [
 ("a SECOND copy of the real flags row", fl, None, L[ORIG_FL - 1]),
 ("flags row: count +1", fl, None, L[ORIG_FL - 1].replace(f"(k < {N})", f"(k < {int(N) + 1})")),
 ("flags row: count -1", fl, None, L[ORIG_FL - 1].replace(f"(k < {N})", f"(k < {int(N) - 1})")),
 ("flags row: lower bound 1", fl, None, L[ORIG_FL - 1].replace("(0 <= k)", "(1 <= k)")),
 ("flags row: negated", fl, None, f"{ind}assert {H}(!{F}.d_{ty})"),
 ("flags row: under a guard (0 <= 0)", fl, None, f"{ind}assert (0 <= 0) ==> ({H}{F}.d_{ty})"),
 ("flags row: under a heap guard", fl, None, f"{ind}assert {T}.d_{ty} ==> ({H}{F}.d_{ty})"),
 ("flags row: extra antecedent", fl, None, f"{ind}assert forall k: Int :: {{ {F} }} ({R} && (k != 0)) ==> {F}.d_{ty}"),
 ("flags row as `exhale`", fl, None, L[ORIG_FL - 1].replace("assert forall", "exhale forall")),
 ("flags row as `inhale`", fl, None, L[ORIG_FL - 1].replace("assert forall", "inhale forall")),
 ("flags row as `assume`", fl, None, L[ORIG_FL - 1].replace("assert forall", "assume forall")),
 ("KEPT FLAG `old(F.d) ==> F.d` (assert)", fl, None, f"{ind}assert {H}(old({F}.d_{ty}) ==> {F}.d_{ty})"),
 ("KEPT FLAG with a label old[lh_0]", fl, None, f"{ind}assert forall k: Int :: {{ {F} }} ({R} && old[lh_0]({F}.d_{ty})) ==> {F}.d_{ty}"),
 ("the type's range (assert)", fl, None, f"{ind}assert {H}{rng}"),
 ("flag ==> range (assert)", fl, None, f"{ind}assert {H}({F}.d_{ty} ==> {rng})"),
 ("values kept v == old(v)", fl, None, f"{ind}assert {H}({F}.v_{ty} == old({F}.v_{ty}))"),
 ("value row v == 0", fl, None, f"{ind}assert {H}({F}.v_{ty} == 0)"),
 ("AMOUNT row: acc(F.v) no amount (assert)", fl, None, f"{ind}assert {H}acc({F}.v_{ty})"),
 ("AMOUNT row: acc(F.v, 1/2) (assert)", fl, None, f"{ind}assert {H}acc({F}.v_{ty}, 1/2)"),
 ("AMOUNT row: acc(F.v, wildcard) (assert)", fl, None, f"{ind}assert {H}acc({F}.v_{ty}, wildcard)"),
 ("AMOUNT row: acc(F.v, write) (assert)", fl, None, f"{ind}assert {H}acc({F}.v_{ty}, write)"),
 (f"AMOUNT row: a third acc(F.v, {pv}) (assert)", fl, None, f"{ind}assert {H}acc({F}.v_{ty}, {pv})"),
 ("exhale acc(F.v) over the source block", fl, None, f"{ind}exhale {H}acc({F}.v_{ty})"),
 ("exhale acc(F.v, 1/2)", fl, None, f"{ind}exhale {H}acc({F}.v_{ty}, 1/2)"),
 ("inhale acc(F.v)", fl, None, f"{ind}inhale {H}acc({F}.v_{ty})"),
 ("flags row over a field the unit lacks (d_bool)", fl, None, f"{ind}assert {H}{F}.d_bool"),
 #("source bound to member 0 of the slot (the cell n)", src_bind, f"member({SLOT}, {K})", f"member({SLOT}, 0)"),
 #("source bound to slot 1 of the member block", src_bind, f", {K}), 0)", f", {K}), 1)"),
 #("the decay local bound to slot 1 of the global", ga_bind, "(), 0)", "(), 1)"),
 #("the slot without offset_of (a literal index)", slot_bind, None, re.sub(r"offset_of\(\w+\) \+ ", "", L[slot_bind - 1])),
]
if srcacc:
    MUTS += [] and [("source amount row: amount dropped", srcacc[0], f", {pv})", ")"), ("source amount row: amount 1/2", srcacc[0], f", {pv})", ", 1/2)"), ("source amount row: count +1", srcacc[0], f"(k < {N})", f"(k < {int(N) + 1})")]
if dst:
    MUTS += [] and [("dest row: amount 1/2 added", dst[0], f".v_{ty})", f".v_{ty}, 1/2)"), ("dest row: count +1", dst[0], f"(k < {N})", f"(k < {int(N) + 1})")]
print(f"# flags row {fl}: {L[fl - 1].strip()[:150]}"); print(f"# bindings: {L[ga_bind - 1].strip()} ; {L[slot_bind - 1].strip()} ; {L[src_bind - 1].strip()}")
