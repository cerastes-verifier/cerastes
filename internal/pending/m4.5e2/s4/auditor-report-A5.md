# Audit A5 (M4.5e2 session 4): the freeze of the Viper lint (record 0067 items 3 and 12), snapshot b53b648b
(Saved by the orchestrator from the hand-back; the auditor's probes copied to build/m4.5e2/s4/audit-A5/.)
VERDICT: NOT CLEAN; the freeze should not be committed as it is. One hole demonstrated end to end (issue 1); two more
need a ruling (2, 3). The position test, the exit status and A3's mutants hold. 23 of 45 minutes.
1. BLOCKING: an inhale-exhale assertion `[A, B]` in a quantified `ensures` or `invariant` row of a bodied method is now a
   warning, and Silicon assumes A without checking it. lint_viper.py:12829-12834 (_row_position_ok treats every ensures and
   invariant of a bodied method as checked) and :10918 (the allow-list refusal carries the helper's mark); no rule reads `[`.
   Repro: tests/memory/array_literal_decay.c.c23.vpr:56 (ensures forall k ... of bodied f_first__0) + ` && [false, true]`:
   frozen lint "1 files clean, 1 warnings", exit 0; Silicon with `assert false` after the call at :154: base fails, mutant
   verifies. Miniatures (e2e/, sil/ie_ensures.vpr, ie_invariant.vpr): a bodied callee's ensures forall ... [false, true], and
   `invariant [false, true]`, let the client prove false. Over 150 files: ensures forall: 31 warning-only, 1 refused, 3 never
   caught; invariant forall 1/9/0; assert forall 17/66/0 (harmless); exhale forall 1/44/0; ensures plain 1/1/267; invariant
   plain 0/0/32. THE "NEVER CAUGHT" COLUMN PREDATES THE FREEZE: the lint has no rule on `[A, B]` at all (invariant 4 by
   another spelling). Fix: one inline G rule in _lint_vpr_once, never marked, refusing any `[` in code that is not
   `old[<label>]` or a forperm's `[r.f]` (no code line of the 8,098 kept files has such a bracket); a must-fail test.
   Related, not a hole: perm(...) in a quantified ensures became warning-only (16 of 19) but Silicon rejects perm/forperm
   in pre/postconditions and invariants outside an inhale-exhale.
2. BLOCKING as defined (ruling): a narrowed scope-exit `exhale` row is now a warning (:12811, _FROZEN_BODY_RE includes
   exhale); repro matrix_depth3_member_through_pointer.c.c23.vpr:188 `(k < 2)` -> `(k < 1)`: one finding (index_row_problem),
   a warning, exit 0. 24 of 604 sampled narrowed exhales warning-only; 210 refused; 366 never caught before the freeze.
   Conflict with item 11 (exhale dropped survived 572/572: no replacement). Fail-closed fix: remove exhale from
   _FROZEN_BODY_RE (1,089 of the 4,784 baseline warnings sit on exhale lines: those splits change).
3. BLOCKING by the letter of item 12 (c): G-classified helpers' texts carry the R mark through an R caller:
   wea_tie_problem via carrier_row_problem (:10290, marked :10869; repro struct_array_loop_owner_global_reassigned_check
   .c.c23.vpr:218 invariant, guard renamed wea_9_9__9: a warning; at the ending row :338 via the dispatcher's own call
   :10834 a refusal); struct_wf_member_array_row via wf_store_assert_problem (:7782, marked :10840; repro
   struct_pointer_array_member_wrong.c.c23.vpr:196 guard `<` -> `<=`: a warning). Same pattern: _offset_range_bounds_problem
   via range_atom_row_problem (:8376); struct_wf_lens_problem via struct_lens_conjuncts_problem and range_lens_members;
   quantifier_tie_problem and computed_loc_problem via quantifier_problem(q, None). Either rule them R through those callers
   and say so, or return their text unmarked.
4. Should fix: a G check after an R helper on the same line never runs once the R helper has a finding (:10824-10834:
   range_atom_row_problem, offset_row_problem, wea_tie_problem); repro: :338 bad wea_ guard + k <= offset+4: one finding,
   a warning, exit 0; marked_lines bookkeeping skipped too. Fix: add wea_tie_problem's text as its own plain finding.
5. Should fix: A3's note U4 not applied: lint_contract_length_counts and struct_lens_conjuncts_problem are R in the table
   (A3 said G); lint_contract_length_counts in ROW_RULES (:277), marked :12508, 44 baseline warnings.
6. Should fix (tests): the R-set pin test skips when internal/pending/.../lint-classes.md is absent (keep the list under
   scripts/testdata/freeze/, fail when absent); the baseline pins counts only (a swap with equal counts invisible; tests that
   did not run not checked); no test covers issues 1-4; the weakening twins live in a scratch script.
7. Note: _row_position_ok reads only the first keyword of a line (`ensures E requires R`, `assert A inhale H // tag`);
   refused by other rules in 61/61 real cases; hardening: refuse a line with a second clause/statement keyword.
8. Note: record 0067 item 12's sentence "question 532's three pairs sit in G rules" is false for the third pair (the
   application guard's method-clause call :10150-10151 is marked: 31 baseline warnings).
9. Note (outside the diff): the scope-exit gate covers less than item 11 suggests: lint_scope_exits reads only
   allocations whose alloc method holds `member(` (:5496); dropping/narrowing/widening the exhale of a plain `long` array
   local (array_type_long_post.c.c++20.vpr:69-71) gives no finding before or after the freeze.
Checks: position test holds apart from 7; R marking mechanically sound apart from 3, 4; table vs A3: findings 4, 5, 8, 9,
10, U3 G and unmarked, finding 6 G on the direct path only, U4 not applied; exit status correct; baseline: all 250
entries checked: 4,784 warnings all at bodied-untagged ensures/body statements, every rule in ROW_RULES. Sweep at assumed
positions: 8,536 mutants over 164 files: every one the unfrozen lint caught keeps a refusal after the freeze.
