#!/usr/bin/env python3
"""LW item 6, on j2's lint (build/audit-LW/j2/scripts): the bound-local reader's boundary, with lint-owner-3's own hand-built fixture (BoundLocalRowTests.member_case).
p is a `struct S *` (member 1: 4 cells, entry p=struct_0_S); the unit also allocates struct U (member 1: 8 cells).  Each body binds a local to member 1 of some chain and states
the from-0 non-acc rows (`rows`, the flag and the range row) at 4 (S's) and at 8 (U's)."""
import sys, unittest
sys.dont_write_bytecode = True
sys.path.insert(0, "build/audit-LW/j2/scripts")
import test_lint_viper as T
t = T.BoundLocalRowTests("test_a_bound_locals_entry_edited_one_thing_at_a_time")
both = [*t.ALLOC_S, *t.alloc_u()]
cases = {
    "direct formal (control)": ["  var ma_0: Ref", "  ma_0 := loc(member(p, 1), 0)"],
    "copy of the formal": ["  var c: Ref", "  var ma_0: Ref", "  c := p", "  ma_0 := loc(member(c, 1), 0)"],
    "copy of a copy": ["  var c: Ref", "  var d: Ref", "  var ma_0: Ref", "  c := p", "  d := c", "  ma_0 := loc(member(d, 1), 0)"],
    "copy assigned twice": ["  var c: Ref", "  var ma_0: Ref", "  c := p", "  c := p", "  ma_0 := loc(member(c, 1), 0)"],
    "member of a member (nested chain)": ["  var ma_0: Ref", "  ma_0 := loc(member(loc(member(p, 1), 0), 1), 0)"],
}
for name, pre in cases.items():
    for hi in (4, 8):
        probs = t.strict(t.member_case([*pre, *t.rows("ma_0", hi=hi)], alloc=both))
        print(f"{name:40s} rows at {hi}: {'CLEAN' if not probs else 'refused: ' + probs[0][:170]}")
