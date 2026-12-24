# test-mutator report 7 (S12 session 1): the mutation lane
**No finding: no survivor is shown to let a wrong program verify with nothing noticing. No twin proposed.** `test-mutator/lane/` (results.jsonl, idx.json, owed.md, lint-mut.log).
[R] `viper_mutate.py`, 29 tests, c23 only (the tool takes each test's first mode), all classes, rows at the expected lines; Viper regenerated with `frozen/new2`; 14 min at `--jobs 3`. Not run: c++20, `--rows all`.
[R] 471 mutants: 394 survive, 73 killed (11 of them VERIFY), 4 invalid (`forperm` leak row, first conjunct dropped: unmapped). 296 survivors stand in a landing, 98 outside. A survivor still reports the twin's errors.
[R] Survivors by cover: the same (class, row shape) killed by another test of the lane 58; else refused by `lint_viper.py` 66; neither 270 (215 in landings, 55 outside).
The 215 in landings: [R] 201 are rows of the returned-to contract (`ensures` expansions); [I] redundant with the method's own `ensures` (the header restates the contract). [R] no `ensures` row that was a twin's error verified when dropped.
  [R] 12 are scope-exit `assert`s, each with the `exhale` of the same cells behind it (redundant). 2 are one-field `exhale`s of the scalar array's exit (`const_array_post`, lines 178/179).
  For the array: [R] `array_loop_return_keep.c` (old test) VERIFIES with its landing's six exit rows dropped on new2, so a lowering that drops a scalar array's exit at a `return` in a loop is caught (the whole exit, not one field).
[R] The only landing rows that verify when dropped are the scope-exit `exhale`s of the three `*_local_returned` twins: each is killed by its twin (no lint rule reads them, report 2's row 4).
[R] `--new-vs base/vpr`: 5 new unkilled (class, shape) groups, all the result's `ensures` row of a landing with a new constant/nesting; stated reason (0067 item 10): redundant with the method's `ensures`. The other 89 groups are old shapes.
The 55 outside landings: [R] 20 `ensures` rows, 10 `alloc` liveness `assert`s, 9 single `exhale`s, 1 `assert` with its `exhale`; 15 are ordinary read/call checks (null, permission, init) of old shapes, not S12's: not tried one by one [I].

**Orchestrator's note (2026-12-23):** the sentence "no lint rule reads them" about the scope-exit `exhale`s of the three `*_local_returned` twins repeats a finding from before Commit 1. The lint of Commit 1 (question 1116's rule) refuses each of the three texts with that line dropped, and the unmodified ones are clean; run by the orchestrator on the committed lint.
