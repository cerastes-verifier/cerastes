# il-analyst report 2 (M4.5e2 session 3): C0a proved as refs/tmp/e2-il42; C0b not started

Instance 2. Tree: worktree m4.5e2-s3, branch tip a451ef9f. Files changed (mine only): src/vir/vir.h, src/vir/vir.cpp, src/vir/check.cpp, src/viper/selftest.cpp, NEW src/viper/selftest_cases43.inc. lower.cpp: NOT touched. Not committed. Hand-back after C0a as the briefing allowed (C0b is the larger half; my context is spent).

## 1. Snapshots
| ref | status | what |
|---|---|---|
| refs/tmp/e2-il40 | TRIAL, not a result | shipped before the five conditions; self-test 1 problem (e2c0_offset_in_invariant_refused: `expr` refuses a range atom outside a requires/ensures before range_atom_operands, so my rule was dead) |
| refs/tmp/e2-il41 | TRIAL (superseded) | the fix; (b) 3740/678/0 and (d) ran on it; then the orchestrator's addition 1 (zero offset dropped) changed the Builder |
| **refs/tmp/e2-il42** = 039edc2c | **C0a PROOF** (parent: the branch tip; only src/vir and src/viper paths) | all of C0a with the orchestrator's three additions |
Names used: e2-il40, il41, il42. Next free: e2-il43 (C0b: "il41" of the briefing is taken).

## 2. The five conditions on e2-il42
(a) ran: `flock build/m4.5e2/build.lock cmake --build build/cmake` (no errors), `scripts/format.sh --check`: "99 files conform" (selftest_cases43.inc formatted by hand with the pinned clang-format since format.sh reads tracked files only; encode.cpp md5 unchanged by format.sh).
(b) ran in lane il (build via box_lane.sh build il --fast): "cerastes-vir-selftest: 3742 lowering cases written to build/e2s3-c0a/vir, 678 rejection cases checked, 0 problems" (3738+4 lc; 641+37 rc).
(c) ran: the 4 new lowering cases only (dir build/e2s3-c0a-new of lane il): `run_tests.py --expect-passed 4`: "4 passed, 0 failed, 0 skipped". The 37 rejection cases and check_range_offsets are in the self-test's own count. Not timed separately (box_lane: run 24 s in all).
(d) ran (host `diff -rq base/build/e2s3-base/vir il/build/e2s3-c0a/vir`, same snapshot): the baseline has 7476 files; the only differences are 8 "Only in il" files (the 4 new cases x .vpr/.map): all 7476 older files byte-identical. (Also the same on e2-il41.) Re-ship of e2-il42 after the mutation: output byte-identical (diff -rq 0).
(e) ran: in lane il, `atom_partners`'s `&& same_range_offset(a, b)` removed, rebuilt: 8 FAIL: e2c0_partner_offset_differs, _differs_reversed, _differs_two_constants, _differs_symbolic, e2c0_partner_reads_offset_differs, and three lines of check_range_offsets (atom_partners p/p+1 either order, p+1 with p+1 not p+2, p+1 and p+n). Lane restored by `ship il refs/tmp/e2-il42` + build; `git status --short` empty, self-test 0 problems, output identical.

## 3. What was built (by function)
vir.h / vir.cpp: `Expr::c` of a range Atom = offset (null = absent = zero; comment at Kind::Atom); `Builder::range_atom(..., SrcLoc, const Expr* offset = nullptr)`: **a constant-0 integer offset is dropped to c == nullptr** (orchestrator's addition 1), `c_text` built only when c is null; `range_offset()` (inline), `range_offset_is_zero()`, `same_range_offset()` (absent == constant 0; two present by same_pure_expr); `atom_partners` also needs same_range_offset.
check.cpp: `new_pointer_form` / `mentions_new_pointer_form` (static) and `new_form_rules` called at the top of `expr` (PtrDiff, ElemAddr with elem_form != Subscript, Lt/Le/Gt/Ge with a pointer operand): refuses with a text of its own, and the old refusal still follows (no break), so nothing new is accepted, in (1) a measure (`in_measure_`, set in `measure()`, both callers: function `decreases`, loop measure; `p[e]`/`*p` unchanged: positive case), (2) a `pure` function's body, requires, ensures (`fn_->pure` in Requires/Ensures ctx; M4.5f1), (3) a contract's count, offset operand, element-read index and a quantifier's non-pointer argument (`in_count_`; set only when ctx is Requires/Ensures; a check's and an invariant's index untouched: Q3/515); ElemAddr case: a value-use (not in `contract_elem_ok_`) in a contract over a non-Formal base gets the M8 text, over a row pointer type the row text; `range_atom_operands`: the offset visited, refused on an implicit atom / a global-array, row or non-Formal base / a non-integer, bool or enum type / a heap read, `result` or `old` / a negative constant; a range atom outside requires/ensures is refused earlier by `expr` (so no ctx rule inside); `init_markers`: a marker beside a range atom at a non-zero offset refused; `pure_contract_rules`: an offset in the pure function's own range atom refused; `Old` over a new form refused; the `atoms` partner test gives a text of its own when kind matches and only the offset differs.
selftest.cpp: includes selftest_cases43.inc, calls `define_e2c0_check_cases()` and `check_range_offsets()`.

## 4. Cases (selftest_cases43.inc), all e2c0_*
Measure (rc): measure_function_decreases_ptr_diff, measure_function_decreases_ptr_add, measure_loop_ptr_add, measure_loop_ordering; positive lc measure_subscript_still_built.
Value form in a contract (rc): value_form_result_base, value_form_global_base, value_form_global_base_subscript, value_form_member_base, value_form_formal_base_still_refused (old text), row_pointer_value_form, row_pointer_value_form_add.
Count/offset/index/trailing (rc): count_ptr_diff, count_ordering, count_ptr_add, offset_operand_ptr_add, offset_operand_ptr_diff, index_ptr_diff, forall_trailing_ptr_diff.
Offset rules (rc): offset_in_invariant_refused (expects the existing refusal text: the rule behind it is `expr`'s), offset_negative_constant, offset_bool_type, offset_reads_memory, offset_names_result, offset_on_row_base, offset_on_global_array.
Partners (rc): partner_offset_differs, _differs_reversed, _differs_two_constants, _differs_symbolic, partner_reads_offset_differs; lc partner_offset_zero_equals_absent, zero_offset_plain, zero_offset_both_clauses (the three zero-spelling programs are byte-identical after the first doc line: ran `diff` of tail -n +2 in lane il).
Marker: marker_offset_refused. Pure: pure_own_contract_offset, pure_own_requires_ptr_add, pure_own_ensures_ordering, pure_own_requires_ptr_diff, pure_body_ptr_add. Old: old_ptr_add.
check_range_offsets(): owning(n)'s product has no offset (c == nullptr, c_text "owns_range(p, n)"), zero dropped, the same_range_offset / atom_partners truth table.
Not made: "never on an implicit atom" has no case (the Builder cannot build an implicit range atom with an offset); the `check`'s ordering case of report 1 item 11 (C1's; belongs with `annot_`).
Q8 answered: `rh` (Where::Hook) is the form: check_program accepts, lowering must report an internal error; it needs no hook set. No new form was added.

## 5. Things the plan did not expect
- A range atom outside a requires/ensures never reaches range_atom_operands (expr refuses first, check.cpp "Record 0060 item 3" site), so "Requires or Ensures only" for the offset is already the existing refusal.
- Existing refusals were kept after each new rule (no `break`): a Check expectation matches ANY diagnostic, so every older case keeps its text; a new case names its own text so removing its rule fails it.
- encode.cpp was never in my snapshots; the lane builds with the branch tip's encode.cpp.

## 6. C0b: the plan for the next instance (nothing written)
Add one helper in lower.cpp beside internal_error (2789): `const Expr& range_count(const Expr& atom, const char* site)` that calls internal_error(atom.loc, "a range permission atom at an offset reached <site> (record 0065 item 8: Part C3 builds it)") when `!range_offset_is_zero(atom)` and returns `*atom.b`. Replace each count read by it so no helper can see an offset: `range_atom_value` (10379 `*e.b`), 12178, 14747/14758, 16061, 19062, 19201, 19215, 19379, 19411, 19459, 20597, 28737, 28913, 28953, 29287, 29443, 29821, 29839, 30455, 30494, 30506, 30701 (the lines of report 1 table; all `lower(*X.atom->b, ...)`; I grepped `atom->b`, `atom.b`, `a.b` and found no other read). 29342/29344/29446 read only b's type (leave). Lines 9891/9936 are message text (L18). Each case is an `rh` (Where::Hook) naming the site string in must_contain; the mutation (e) = one site's call put back to `*X.atom->b`. Then the NOT READ functions (report 1 L20/L26), the stale comment at struct_pointer_rows (15631-15636), and the unread bit `annot_`. No lower.cpp line was changed by me.
