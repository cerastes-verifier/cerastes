# usage: python3 -B mkflip.py <vpr of a FAILING program> <outdir>: regrouped mutants of ONE trusted clause each (tokens and order unchanged), written to <outdir> with the map (audit L3)
import sys, re, shutil
from pathlib import Path
f, out = sys.argv[1], Path(sys.argv[2]); out.mkdir(parents=True, exist_ok=True)
L = Path(f).read_text().split("\n")
def r1(l):
    m = re.match(r"^(\s*ensures forall k: Int :: \{ [^{}]* \} )\(\((0 <= k)\) && \((k < \w+)\)\) ==> (.*)$", l)
    return f"{m.group(1)}({m.group(2)}) && (({m.group(3)}) ==> {m.group(4)})" if m else None
def meth(name):
    a = next(i for i, l in enumerate(L) if l.startswith(f"method {name}"))
    b = next(i for i in range(a, len(L)) if L[i].strip().startswith("decreases"))
    return a, b
muts = {}
a, b = meth("program_start")
i = next(i for i in range(a, b) if "{ loc(GB_plain__" in L[i] and "==> acc(" in L[i]); muts["ps_acc_row_R1"] = (i, r1(L[i]))
an = next(l.split()[1].split("(")[0] for l in L if l.startswith("method alloc_arr_struct_"))
a, b = meth(an)
i = next(i for i in range(a, b) if "{ loc(block_of(r), k) }" in L[i] and "len(member(" in L[i]); muts["alloc_arr_struct_lens_R1"] = (i, r1(L[i]))
sn = next((l.split()[1].split("(")[0] for l in L if l.startswith("method alloc_struct_")), None)
for name, (i, nl) in muts.items():
    assert nl is not None, name
    M = L[:]; M[i] = nl
    (out / f"{name}.vpr").write_text("\n".join(M)); shutil.copy(f + ".map", out / f"{name}.vpr.map")
    print(f"{name}: line {i + 1}\n   was: {L[i].strip()[:230]}\n   now: {nl.strip()[:230]}")
(out / "base.vpr").write_text("\n".join(L)); shutil.copy(f + ".map", out / "base.vpr.map")
