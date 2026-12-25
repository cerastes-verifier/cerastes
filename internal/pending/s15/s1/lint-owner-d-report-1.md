# lint-owner-d, report 1 (S15 session 1, 2026-12-25): S1, S2, S3 of audit-ro closed

## Outcome
The three tightenings are built, on lint-owner-c's RO5 change, not committed, not reviewed. Both lint suites pass whole; the 387 texts are clean; no difference from `383163a5db` on `merged/{vpr,st}`. One mutant class outside this change (`freeze-moved-down`) has 2 survivors, which I read as equivalent mutants (below). [R]

- `scripts/lint_viper.py` sha256 **2bfd8e8863cb14d050ac98da75e04f345f15b5af513d802b273279d976343485**
- `lint_mutate.py` f7dbc348..., `test_lint_viper.py` a385c6b3..., `test_lint_mutate.py` 935898c4...; `git diff HEAD` of the four: 4add16f8...
- New, untracked: `scripts/testdata/ro_cast/frozen.vpr{,.map}` (f43c2a73 / 4fa97e74), beside lint-owner-c's `temporary` and `local`. All three must be added with the commit.

## Rules as built [R: `ro_body`, `ro_store_behind_its_row`, `ro_one_expression`]
- S1: an `inhale` or `assume` ANYWHERE on a line that names a tagged block or a local tied to one is refused. **`exhale` of a tied local is left**: a correct emission has it. `lint-owner-d/probe/p/cmp.c` (a `const char` local whose address is compared with a pointer that is assigned `K` in a branch) ties the local, and its freeze and scope exit are `exhale`s naming it; that text is lint-clean. The corpora (22,856 files, 523 tagged, 1,729 method bodies with tied names) hold no `inhale`, `exhale` or `assume` line naming one. `src/` writes no `inhale` or `assume`.
- S2: RO5 reads the row and the store in the file as written (`lint_read_only`'s new argument `written`, given `unviewed`), so a line that any view blanked (a freeze, a kept walk) stands between.
- S3: the `v_T` line is `L.v_T := <one expression>` (a small recogniser: numbers, names, calls, fields, parentheses, `!`, `-`, binary operators, `?:`; two operands side by side, `:=`, braces, `;`, `old[..]`, `unfolding` are refused); the `d_T` line is `L.d_T := true`. Over all 91,236 field stores of the three corpora the recogniser refuses none.

## Tests and mutants
- `ReadOnlyCastStoreTests`: four new tests (permission given to a tied local; no blanked line between; the lines read whole; `ro_one_expression` accepts and refuses); the `frozen` fixture is a third case of the old five. `frozen.c` is `lint-owner-d/probe/fz/frozen.c`; its real run gives `permission` at the store (L10).
- Three new classes: `ro-cast-given`, `ro-cast-freeze-between`, `ro-cast-two-statements` (ten `ro-cast-*` now).
- Removal (`lint-owner-d/removed.py`), each makes a test fail: the S1 branch, its `hits or` (a mid-line `inhale` of the block), `written` in the call of the store rule, `unviewed` at the caller, the value recogniser, the flag's `true`, the operand-after-operand refusal, the `?`/`:` count.

## Evidence on the final file
- 387 files (regenerated with the current `build/cerastes`): `lint_viper: 387 files clean`. Against `383163a5db`: 28 lines gone (the intended RO5 lines, 14 files now clean), 0 new.
- `lintcmp --strict-lines` against `383163a5db`: `merged/vpr` 16,972 and `merged/st` 5,497: 0 new, 0 gone.
- Mutants over the 387 texts (10 `ro-cast`, 26 `ro-*`, 44 `freeze-*` classes; `mut387.log`): every `ro-cast` class present 238 mutants, 0 clean; `ro-cast-freeze-between` has NONE there (no tied store follows a freeze in those texts), only the fixture's one; every `ro-*` class 0 clean; `freeze-*` 0 clean but `freeze-moved-down` 2 (the run exits 1).
- `run_selftests` cut to the two suites, 16 jobs, 486 s: `test_lint_viper` 3154/3154, `test_lint_mutate` 180/180, 0 failures (`suites.log`).
- Not run: `test_run_tests.py`, `--check-headers` (no harness change of mine).

## The 2 survivors (not from this change) [R]
`const_conv_write_frozen_nested.c` (c23, c++20), "the freeze of the declaration at 64 moved behind line 67": line 67 is `t__3 := loc(..)`, an address assignment, so the mutant moves the freeze past nothing that holds permission; the store and its row are still behind it. The committed lint accepts it too. Silicon on the c23 mutant gives the base text's one error (the row of the `t__3` store). The freeze moved behind that store, or between its row and it, is refused by the lint (`probe/moved2.py`). So the row is redundant for this mutant; the class's generator could skip a move past a plain address assignment (M8 or the next lint session, not done here).
Also seen in that log and not looked into: `lint_mutate: rows present 9218, attributed to a method 9122 ** 96 ROWS NOT READ **`.

## Owed, not my files
Record 0078 item 13 (with lint-owner-c's sentence): "RO5 lets one store through a read-only block's address pass: `L.v_T := <one expression>` and `L.d_T := true` through a local tied to it, directly behind that store's own full-permission row in the file as written, mapped `permission`; RO4 refuses an `inhale` or `assume` that names such a local."

## For the orchestrator
- `frz.vpr` and `frz.vpr.map` stand untracked in the worktree ROOT (written 16:27 local from `audit-ro/p/frz.c`, not by me); left as found, keep them out of the commit. (A `cmp.vpr` of mine landed there by `--keep-vpr`; I moved it into my directory.)

## counsel calls
None. Verifier runs: 3 real Silicon runs, one at a time, through memrun; the rest through the regeneration hook. No process of mine left running.
