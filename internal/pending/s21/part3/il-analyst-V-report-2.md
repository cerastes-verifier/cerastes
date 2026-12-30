# il-analyst-V report 2 (Part 3, check.cpp)
Done: the settled change is in W/src/vir/check.cpp (+13 lines, one hunk: `taken_owner_member` and its disjunct),
6 `rc` cases `ownsite_*` in selftest_cases124.inc (`define_owner_field_site_rejections`), the call in selftest.cpp.
format.sh --check: 192 files conform.

**Open, needs your decision: the change also admits two forms nobody wrote, and they end as exit 3.**
The encoder adds `v->data`'s `owns_block` atom as the CLOSURE of a written `owns(*v)` or `owns(v->data)`. That atom has
the admitted shape, and it was the only thing that refused those programs.
| program (address-taken owning `v`) | base 6a648313a2 | with the change, tree of 00:36 (lower.cpp 00:23) | `v` not taken, base |
|---|---|---|---|
| `v == NULL \|\| owns(*v)` (q1) | check_program 1 problem | exit 3, "internal check: an automatic permission invariant" | verified |
| `v == NULL \|\| owns(v->data)` (q3) | check_program 1 problem | exit 3, same | verified |
Programs: S/il-analyst-V/q{1,3}_*_f.c. Proposed narrowing, S/il-analyst-V/narrow.diff (check.cpp `loop_atom_sites`,
+22 lines: beside a site `v->data` of a taken `v` no other permission atom is rooted at `v`). Trial, then taken out:
q1 and q3 refused again (1 problem), p1 still 0 problems, self-test unchanged, format clean after clang-format.
My recommendation: apply it, unless il-analyst-O2's finished lowering makes q1 and q3 verify.

**A limit (fail closed):** `owns_block(v->next)` where the pointee of `next` has an owning member of its own stays
refused (q6): its closure adds `v->next->x`, two loads. So the admitted shape works only for a field whose pointee
has no owning member. Record 0087 item 4 and the Memory page do not say so.

| check | command | result |
|---|---|---|
| self-test, my change, before O2's new cases | build/cerastes-vir-selftest | 6245 lowering, 2018 rejection, 0 problems |
| control rc case with the admitted shape (temporary, removed) | same | failed as it must: 0 diagnostics |
| self-test, tree of 00:35 | same | 6251 lowering, 2018 rejection, 1 problem: `lown_taken_double_free` (selftest_cases123.inc:472, il-analyst-O2's: 4 `invalid-free` checks, 5 expected) |
| p4 p5 p6 p9 p12 p13 | cerastes verify | exit 2, the present text |
| p1 (the admitted shape) | check_program under gdb | 0 problems |

Not run: C++ mode; a mutation of each condition of the disjunct. Refusal programs: S/il-analyst-V/refusals.md.

## Update: question 2307 settled, narrow.diff applied
check.cpp is now +35 lines in two hunks (the disjunct in the atom arm, the sibling rule in `loop_atom_sites`); this replaces
"+13 lines" and the "Open" section above. selftest_cases124.inc gained `ownsite_closure_of_owns_of_the_pointee`,
`ownsite_closure_of_owns_of_the_member` (rc) and `ownsite_beside_an_unrelated_owns` (lc).
Text of the refusal (q1, q3: byte for byte the base's): `an `owns_block` atom of something other than a pointer parameter,
a pointer reached from a parameter or a global through loads and members or, in an `ensures`, the result (decisions 0047
item 4, 0054 item 2) is not supported by "cerastes verify" (decision 0012)`, `unsupported_expression`, at line 15, clause start.
It names the right line but speaks of an `owns_block` atom the user did not write and does not say what to write.
| check | result |
|---|---|
| self-test, final tree of 00:42 | 6252 lowering, 2020 rejection, 0 problems (`lown_taken_double_free` no longer fails) |
| the two new rc cases against the checker without the narrowing | both FAIL, as they must |
| Silicon on `ownsite_beside_an_unrelated_owns.vpr`; lint_viper on it | verified; 1 file clean |
| q1, q3 `cerastes verify`, against frozen base | exit 2 both, output identical |
| q6 | exit 2; one diagnostic (base two), at the clause, line 16 |
| format.sh --check | 192 files conform |
Not run: C++ mode; check.sh; the corpus.
