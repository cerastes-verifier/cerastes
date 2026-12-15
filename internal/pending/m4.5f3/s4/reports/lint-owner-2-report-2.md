# lint-owner-2 report 2 (M4.5f3 session 4, Audit LL fixes): blocking 1, should-fix 2 and 3 and note 5 fixed, each with twins and mutants; both full lints clean

Outcome: DONE. Tags: [R] read in code or output of this session (file named), [I] inferred. Nothing committed; no process of mine is running.

## 1. Fixes (`scripts/lint_viper.py`)
- **Blocking 1** (every lemma call is G5's): `lint_ghost_locals` dispatches G5 on `CallStatement().match(code)` with the callee in `lemmas` (was `LEMMA_CALL_RE`, `^\s+`); G5's own "is exactly `f_<name>(<arguments>)` on its line" (`LEMMA_CALL_RE`, indented, no space before the parenthesis, no target) then refuses the unindented call, the spaced form, a tab, a call with targets.
- **Should-fix 2** (the temporary pointer argument): `lemma_temp_assigned_above(src, d, n, temp)`: the temporary has exactly ONE assignment in the whole method body (any statement whose target list names it), `temp := null` or `temp := v_<name>__<k>`, on a line above the call and in the call's own block (block instances counted by `{`/`}`, so a dead `if (false) {` branch or a `} else {` is another block). Replaces "any earlier line reads `t__k := null|v_...`".
- **Should-fix 3**: L3 refuses `exhale` (word match) in a lemma's body.
- **Note 5**: the marker comment must start at column 0 (`src.code[i] != ""` refuses an indented marker with the marker's own message).
- Header docstring updated for all four.

## 2. Tests and mutants [R]
- `LemmaTests` (4 new tests): the temporary (6 refused shapes: a second assignment from a cell, from the same local, below the call, a multi-target statement, assignment below only, dead branch (two spellings); a clean control with another temporary assigned twice), the call spelling (clean indented control; refused: no indentation, space, tab, unindented+space, target, unindented target, unindented `old` argument, unindented cell read), exhale (3 refused forms; an ordinary method's `exhale` is not this rule's), marker (2 spaces, tab, 1 space). The older "a statement after the call" is refused by the older "not alone on its line" rule, so I did not make it a twin.
- Mutation battery `lint-owner-2/mutate_ll.py` (`mut5.out`): 16 mutants (old dispatch regex, callee-in-lemmas check off, indented-only, no-spaced, marker `.strip()`, exhale off and exhale regex narrowed, temp tie back to "any earlier line", exactly-once off (two variants), above-the-call off, block check off, RHS check off, block stack push/pop off, target regex loosened): all KILLED; the one survivor of the first run (target regex loosened) closed by the multi-target twin.
- `scripts/test_lint_viper.py`: 2253 tests OK (`full2.out`); `test_lint_mutate.py` 59 OK; `test_viper_tokens.py` 118 OK with `CERASTES_TOKEN_CORPUS=l2b-full2/vpr:l2/selftest:part_l` (`tvt3.out`).

## 3. Corpora
- `python3 scripts/lint_viper.py build/m4.5f3/s4/l2b-full2/vpr`: `lint_viper: 10527 files clean (run 20261214T171232Z-bd0ef6f9)` (`l2bfull2-1.out`; token check on). The 138 emitted lemma calls are all indented, and the temporary assignments of the emitted files (`ctest_unfold_steps` and the others) pass the new tie.
- `l2/selftest` (4435 files, the 25 lemma cases): `1500 + 1500 + 1435 files clean` (`l2selftest-2.out`).
- Audit LL's four probe sets (112 + 32 + 10 + 4 files, `audit-ll/att`, `att2`, `att3`, `att4`) rerun on the new lint (`probe-run1..4.out`, summarized with the auditor's `summ.py`, `probe-sum*.new` against the same tool over the auditor's own `run*.out`): no file the auditor's run refused is admitted now (diff of the ADMITTED/refused lines: only flips from ADMITTED to refused and changed problem counts). Flipped to refused: A10d, A15c, A20c, D05r, D05s, A22, the four B12 exhale files (cell, lv, local_shape; tok and inst were refused already), D11x/u/v/y/z, G3. Still admitted (and listed by the auditor as notes or controls): the controls, `A05*` measures, `A10c` (a temporary assigned twice in a lemma body: L3 allows reassigning temporaries by design), `A11`, `B10`, `B13*` (exhale in an ordinary method), `C03`/`C04` (guard copy after `!`/`||`), `C06`, `A16d`, `D12`, `D01b`, `D05t`, `D11w`, `G2`, `F00`.

## 4. Not done / limits
- Audit notes 4, 6, 7, 9, 10 (forged marker, measures no encoder writes, the guard copy excused whatever stands before `sq_in(`, the `__wf` vacuous row, a temporary as an integer argument) are NOT changed: they are the auditor's notes (nothing assumed); say if any should become a rule.
- Files changed in this round: `scripts/lint_viper.py`, `scripts/test_lint_viper.py` (LemmaTests, +4 tests). Scratch: `build/m4.5f3/s4/lint-owner-2/` (`mutate_ll.py`, `mut5.out`, `probe-*`, `full2.out`, `tvt3.out`, `l2bfull2-1.out`, `l2selftest-2.out`).
