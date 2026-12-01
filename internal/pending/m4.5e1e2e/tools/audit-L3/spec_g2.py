# scripts/testdata/lint_step/real_five_global_shapes_g2.vpr (round A1's G2.cpp: gm matrix 65-69, gu struct with a matrix member 70-74, gp struct with an array member 75-79, gq array of structures of scalars 80-88,
# gpa array of structures with an array member 89-97; all length facts first, 60-64)
import re, sys
from pathlib import Path
L = Path(sys.argv[1]).read_text().split("\n")
assert "GB_gpa__4" in L[88] and "GB_gq__3" in L[79] and "GB_gm__0" in L[64], "the fixture's lines moved"
GRAFTS = []
GRAFTS.append(("gpa's group rows 89-97 blanked (its length facts 64 kept)", [("rep", n, None, "") for n in range(89, 98)]))
GRAFTS.append(("gpa's length facts 64 blanked (its rows kept)", [("rep", 64, None, "")]))
GRAFTS.append(("a row of gq (82) in place of gpa's flag row 91", [("rep", 91, None, L[81])]))
GRAFTS.append(("gpa's first row 89 names gq instead (the row then names another global)", [("rep", 89, "GB_gpa__4", "GB_gq__3")]))
GRAFTS.append(("the groups of gq (80-88) and gpa (89-97) exchanged", [("rep", 80 + i, None, L[88 + i]) for i in range(9)] + [("rep", 89 + i, None, L[79 + i]) for i in range(9)]))
GRAFTS.append(("the group of gm (65-69) moved after gu's and gp's (65-79 rotated)", [("rep", 65 + i, None, (L[69:79] + L[64:69])[i]) for i in range(15)]))
for name, rng in (("gm", range(65, 69)), ("gu", range(71, 75)), ("gp", range(76, 80)), ("gq", range(80, 88)), ("gpa", range(89, 97))):
    for n in rng:
        GRAFTS.append((f"{name}:{n} first count k+1", [("rep", n, "(k < 2)", "(k < 3)")]))
    GRAFTS.append((f"{name}: `ensures false` in place of row {rng[1]}", [("rep", rng[1], None, "  ensures false")]))
for n in (69, 88, 97):
    GRAFTS.append((f"liveness row {n} doubled in place of the row before it", [("rep", n - 1, None, L[n - 1])]))
