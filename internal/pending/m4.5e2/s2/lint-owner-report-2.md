# lint-owner report 2 (M4.5e2 session 2, Task 2: Part X's row on real text), FINAL, 2026-12-03

**Result: the BASE lint (Part W's, unchanged) is CLEAN over the proved snapshot e2-il25's whole self-test output: 0 problem lines over 3,751 files. No lint change is needed for Part X.
My earlier edit of `scripts/lint_viper.py` is reverted completely; `scripts/testdata/part_x/` is removed.** The lint is byte for byte Part W's again
(`md5sum scripts/lint_viper.py` = aa1469078ea236105ae3cf3144f5f195; `git status --short scripts/` is empty; `lintcmp.py` and `test_lint_viper.py` untouched).

## 1. Ran: the base lint over e2-il25's output
- Read `build/m4.5e2/il-analyst-report-1b.md` first. Copied `~/cerastes-e1e2/il/build/e2il/x3` (3,738 cases) and `x3c` (the 13 e2x_* alone) inside the box into lane lint
  (`build/e2s2-lintref/x3`, `x3c`); nothing was run in lane il. I removed my earlier copies of the il21 output (x1, x1c) from the lane.
- `python3 scripts/lintcmp.py --base build/lint-base-ac8e9027 --jobs 6 --out build/e2s2-lintref/x3 build/e2s2-lintref/x3 build/e2s2-lintref/x3c` (22 s; base lint alone
  judges, no `--new`; the frozen lint's md5 is aa1469078ea236105ae3cf3144f5f195):
  x3: 3,738 files, 0 problem lines; x3c: 13 files, 0 problem lines; **TOTAL 3,751 files, 0 problem lines.** (The reference over the baseline is 0 over 11,533 files, report 1.)
- So the 10 lines of report 2's first version (the five `e1e2f_wmat_*` cases, an inline element address as the subject of a quantified row) are gone with the il-analyst's
  binding; the subject of every quantified row is now a variable (`b__<n>`), which `struct_wf_member_array_row` already admits.

## 2. Which rule admits the row, and what it does NOT check (ran, 3,875 mutants of the il21 text; 15 bindings x 9 classes of the il25 text)
- **The 288 plain rows (no quantifier): no rule reads a body's plain `assert`.** The lint checks that the line has a position-map entry whose id its kind can produce
  and nothing more (the map's category is not read). Every mutant is clean: the row dropped (its line and map entry removed), replaced by `assert true`, moved one line, a
  weaker or wrong formula (`== null` flipped, lower bound `true`, bound strict, `==> true ||`, guard `false`), the map category changed. One exception: a changed
  `len(...) == N` count is refused in 42 of the rows (the unit's counts are checked). This is the same standing admission as Part A's rows (pinned in
  `PartAPointerArithmeticTests`), so **a dropped Part X row, a row of `true` or a row before the wrong call is not noticed by the lint**: the must-fail tests (the `e2x_*` twins,
  the five `range_struct_past_end_*` tests of the test-mutator) and Flips X's inverse-rule proof are what stand there.
- **The quantified rows (143, subject a variable): admitted by `struct_wf_member_array_row`** (the Part C2 rule for the row of a pointer to a structure with an array member of
  structures, through the branch for a `requires`, `ensures` or body `assert`). The formula is pinned exactly (`_view_wf` text, the guard, the length facts and the quantifier under
  `struct_lens_conjuncts_problem`): of 133 variable-subject rows every formula mutant is refused (`==> true ||`, strict bound, flipped null test, dropped lower bound, a wrong length
  fact, a false guard). **It does not check** that the row exists, where it stands, or that its subject is the call's argument or the function's result.
- The element-address subject with a quantifier is the one text the lint could not read; it exists no longer (the binding fixes the subject to a variable).
  Subjects `loc(block_of(X), offset_of(X) + K)` and `loc(member(..), j)` with NO quantifier remain admitted as plain rows.

## 3. What admits the binding lines, and what the lint does not notice about them
The 15 bindings (9 files: the five `e1e2f_wmat_*`, the three `e1e2e_gumatrix_call_owns_*`, `e2x_pass_matrix_member_ok`; texts `b__N := loc(block_of(V), offset_of(V) + 0|1)` x12 and
`b__N := loc(GB_gu__0(), 0)` x3, each with `var b__N: Ref`) are ordinary body statements: the lint judges an assignment to a `Ref` local only for the rules about heap writes,
`inhale`/`assume` and tagged text, and no rule reads a plain Ref temporary's declaration or right-hand side. Measured with `build/m4.5e2/lint/xmut2.py` (lane copy, base lint, 15 bindings,
9 mutation classes, each result compared with the file's own problem lines): **every class is NOT refused**:
| class | not refused |
|---|---|
| the assignment dropped (the row is over an unassigned local) | 15 of 15 |
| the declaration `var b__N: Ref` dropped | 15 of 15 |
| the declaration changed to `Int` | 15 of 15 |
| the right-hand side replaced by `null` | 15 of 15 |
| the right-hand side's offset changed (+5) | 12 of 12 (the other 3 have no offset) |
| the binding re-assigned `b__N := null` between the binding and the row | 15 of 15 |
| a second assignment of another value before the binding | 15 of 15 |
| the binding moved after the row | 15 of 15 |
| the row over a different local (the first `v_...` of the binding) | 12 of 12 |
So the lint notices none of: a binding that is missing, undeclared, mistyped, re-assigned, moved after its row, or assigned another expression than the argument; nor a row over a different local than the
binding. (A missing or mistyped declaration and a type mismatch are caught by Silicon itself as a parse or type error, which the driver reports as an internal error: fail closed.) Read, not
proved by me: such a row only asserts the callee's own `WF_S` that Silicon's own check of the call's precondition asserts again, so a wrong or absent row can add or remove a message but cannot make a
false program verify (record 0065 item 11, il-analyst report 1b section 1); the audit round X reads that.

## 4. Testdata
`scripts/testdata/part_x/` held the nine real files my killed `scp` left (listed before removal: `e1e2b_pairing_distinct_elements`, `e1e2c2_member_alias_fail`,
`e1e2e_mmember_contract_read_result`, `e1e2f_wmat_owns_owns_call_two_elements`, `e1e2f_wmat_reads_reads_call_wrong_fail`, `e2x_pass_first_element_ok`, `e2x_pass_past_range_fail`,
`e2x_return_cond_past_range_fail`, `e2x_return_first_element_ok`, each with its `.map`; il21 text). No rule is proved, so they are **removed** (`rm -r`, allowed). No test, no testdata, no lint
change of mine is in the tree. If you want the named admissions pinned like Part A's (a row and a binding that are not noticed, as tests on il25's real files), say so and I add a
class `PartXRowTests` with `scripts/testdata/part_x/` (about 10 files) and run the self-tests; I have not, because no rule is new.

## Not run
`test_lint_viper.py`, `test_lint_mutate.py`, `test_lintcmp.py` (nothing changed). `lint_mutate.py` (no rule to prove). Plain `lint_viper.py` over the 3,738 cases (a directory with no MANIFEST is refused; lintcmp judged each file).
Lane lint: at ac8e9027, `git status --short` empty; untracked under `build/e2s2-lintref/`: base, ref.*, x3, x3c, xb (the 9 binding files), xmut*.py, rowshapes.py, rowheads.py.
Waits for: the lint over the flipped regeneration of all 7,808 programs (edg-backend's `build/e2s2-x25/regen` in lane work); I will copy it inside the box when the path is sent.
Tokens: about 190,000 (estimate).
