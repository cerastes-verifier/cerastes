#!/usr/bin/env python3
"""ONE-SHOT, already run (lint-owner-2, 2026-12-01): replaced 7 fixtures under scripts/testdata by the W regeneration's file (refs/tmp/e1e2f-j1: build/e1e2f-j1-regen/tests/memory/<n>.c.c23.vpr), the
.vpr only (the fixture's own .map names a kept build/ source path and stays), after proving that the file with its witness comments stripped is byte-equal to the fixture.  NEVER run again."""
import re
from pathlib import Path
D = Path("build/m4.5e1e2f/lint-owner/data")
WIT = re.compile(r" ?// cerastes:struct-types[^\n]*")
pairs = {"part_d/emitted_chain_loop": "struct_array_chain_loop", "part_d/emitted_owner_beside": "struct_array_owner_beside", "part_d/emitted_owner_global": "struct_array_owner_global",
         "part_d/emitted_owner_member": "struct_array_owner_member", "part_e/real_c_copy_ptr_c23": "matrix_value_copy_ptr", "part_e/real_matrix_member_nested": "matrix_member_nested",
         "part_e/real_mmember_nested_local": "matrix_member_nested"}
for f, n in pairs.items():
    fx = Path("scripts/testdata") / (f + ".vpr")
    w = D / "wregen" / (n + ".c.c23.vpr")
    assert WIT.sub("", w.read_text()) == fx.read_text()
    fx.write_text(w.read_text())
