#!/usr/bin/env python3
"""ONE-SHOT, already run (lint-owner-2): the three fixtures that held no witness comment although a witnessed byte-equal (comment stripped) counterpart exists in il02/W vir. NEVER run again."""
import re
from pathlib import Path
D = Path("build/m4.5e1e2f/lint-owner/data/il02sel2")
WIT = re.compile(r" ?// cerastes:struct-types[^\n]*")
for f, n in (("part_d/load_array_read", "e1e2d_load_array_read"), ("part_e/real_gstruct_member_main", "e1e2c2_gstruct_member_main"), ("part_e/real_scopy_pointer_place", "e1e2e_sarr_copy_element_into_a_pointer_place")):
    fx = Path("scripts/testdata") / (f + ".vpr")
    new = (D / (n + ".vpr")).read_text()
    assert WIT.sub("", new) == fx.read_text(), f
    fx.write_text(new)
