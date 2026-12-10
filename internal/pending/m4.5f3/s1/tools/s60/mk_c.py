#!/usr/bin/env python3
"""Build the (c) bodies from the (a) reverse-loop fixture: strip sequences. Writes src_c/*.body"""
import re, os
root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
src = open(os.path.join(root, "fixtures/s60_a_reverse_loop.vpr")).read().split("\n")
# drop the header comment lines (until the "// cerastes: Viper emitted" line)
i = next(k for k, l in enumerate(src) if l.startswith("// cerastes: Viper emitted"))
body = src[i:]
# cut the prelude and the pg_/pf_ functions: from "function sq_empty" up to the line before "// C/C++ function `stack_reverse`"
a = next(k for k, l in enumerate(body) if l.startswith("function sq_empty"))
b = next(k for k, l in enumerate(body) if l.startswith("// C/C++ function `stack_reverse`"))
body = body[:a] + body[b:]
out = []
for l in body:
    if "pf_seq_reverse__2(old(" in l and l.strip().startswith("invariant"):
        continue  # the value invariant
    if l.strip().startswith("assert true && ((("):
        continue  # the ensures row of the equation
    if l.strip().startswith("ensures") and "pf_seq_reverse__2" in l:
        l = "  ensures ((p_s__0 != null) && acc(P_stack__3(p_s__0), write)) && acc(lvloc(block_of(p_s__0)).lv, write)"
    out.append(l)
os.makedirs(os.path.join(root, "src_c"), exist_ok=True)
open(os.path.join(root, "src_c/rev.body"), "w").write("\n".join(out))
