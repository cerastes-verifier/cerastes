# mutator-main report 1: the two pairs of Audit B, and the carriers under the final lint

## CLOSED since (lint sha256 7d5da089 takes all four new files):  the final lint refuses the Viper of the unheld GUARDED read (check.sh would be red)
`tests/memory/negative/forall_struct_loop_global_unheld.c`, function `guarded` (auditor-b's z8 form: `!p[k].used || p[k].v <= ...` over a global array nothing holds): `scripts/lint_viper.py`
(sha256 9e27e9cae88a) reports 4 problems per mode, on W/build's text and on `S/frozen/b2`'s (Commit 3's): three "a literal `false` in the condition of a `?:` under a user quantifier" (the framing rows of
`p[k].v` before the loop and at the body's end, and its flag line: the unframed guard read is `ite(in && false, cell, false)`), and one "no framing row before the loop is its read's" (most likely
following from the first: the row it wants is the refused one; not determined). `fact` in the same file (one leaf, no guard) is lint clean, as are the three other new files. A false refusal of
the lint as far as I read the text (the rows are there and Silicon reports `permission` from them); it needs lint-owner (rule, plus a fixture of this form). I did not weaken the test.
Reproduce: `S/mutator-main/b2lint/unheld.vpr`, `S/mutator-main/newtests.lint`.

No must-fail verified. No existing test, expect line or golden touched. No counsel call. No file outside tests/, S/carriers-1.md and my own directory edited.

## 1. `main`'s global array of structures (auditor-report-1, should-fix 2)
- `tests/memory/forall_struct_loop_main_global.c` (verified, native-ok; c23, c++20): a fill loop with an invariant over the elements written so far, a loop that calls a `reads(ga)`
  function under an invariant over both elements, then a `check`.
- `tests/memory/negative/forall_struct_loop_main_global_wrong.c`: `invariant-preserved @ L32` (3 written into ga[1].x), `invariant-preserved @ L42` (a callee that owns ga writes it). Exactly these two.
- Run on `S/frozen/b1` (`cerastes verify`, both modes): exit 0 and exit 1 as above. Then in the harness on W/build (sha256 60aaf5a29dde).
- Corrected after its first run (noted in the file's header): my two header lines were one off the lines marked `// <- here`.

## 2. A global array of structures the function does not hold (should-fix 1)
- `tests/memory/negative/forall_struct_loop_global_unheld.c`: `permission @ L37` (`fact`, z5's form), `permission @ L49` (`guarded`, z8's guard form). One row each, exit 1, no internal message.
- `tests/memory/forall_struct_loop_global_held.c`: the same two functions with `reads(ga)` / `reads(gu)` and a `main`: verified, native-ok.
- Binary `S/il-analyst-l2/bin/cerastes` (same sha256 as W/build/cerastes: 60aaf5a29dde), both modes. On `S/frozen/b1` the negative file gives exit 3 with three internal messages beside the two
  rows: the file pins the repair.

Harness: the four files, `run_tests.py -j 2`: 20 passed, 0 failed, 0 skipped (native-ok runs: clang 4, GCC 4). `--check-headers`: 15173 of 15173 ok.
All four are `git add -N`.

## 3. Carriers under the final lint
`S/carriers-1.md` has the new last column. All three plants lint clean (exit 0) on `scripts/lint_viper.py` sha256 9e27e9cae88a (W's file after lint-owner's 16:55 entry; its suites were still
running): **none is refused; all three rows stay in the table.** Planted again on `S/frozen/b2`'s text (no line moved; `const_local_wrong`'s lines 249-251 carry the new framing test).
Silicon on the replanted files: `check @ L25` lost, `invariant-entry @ L34` lost, `permission @ L26` lost (the file verifies). The unplanted originals are lint clean.

## Not run
- The 4 new files were not run through V-0 or the mutation lane (no `viper_mutate` over them).
- The positive of pair 1 was not shown red with the array place removed (the lowering is not mine); by reading the emitted text, its framing `assert`s are that place's rows.

## Addendum (Commit 3, counsel report 2 points 4 and 5)
All three plants re-linted with `lint_viper.py` sha256 7d5da089 (W's, identical to `S/l1-wt`'s; l1-wt has no `viper-tokens.jar`, so it was run from W): lint clean, all three rows stay. The converse
limit has a carrier: `forall_struct_loop_global_unheld.c` `guarded`, `permission @ L49` lost with `q0 < 0` planted in eight row lines; lint clean; one Silicon run. `S/carriers-1.md` updated.
The four new files' Viper is lint clean on 7d5da089.

## Addendum 2 (Audit BL tests)
- `tests/memory/negative/forall_struct_check_second_read.c`: `uninitialized @ L25` (check), `@ L36` (loop invariant). `.../forall_struct_loop_binder_free_unwritten.c`: `uninitialized @ L28`. Pre-registered, as written
  before the first run; `S/frozen/b2`, c23 and c++20, 11 to 15 s each. Controls with the elements written verify (c23). Harness (W/build) 4 passed; `--check-headers` 15175 of 15175. Both `git add -N`.
- A separate file for the binder-free case: a new function in `forall_struct_loop_binder_free.c` would have moved its `expect:` line and the lines of carrier row (4).
- Carriers: two new rows in `S/carriers-1.md`; every row linted on 9a04bba8 (FINAL 2), all clean.

## Addendum 3 (re-read of Audit BL, blocking 2)
`tests/memory/negative/forall_struct_reads_apart.c` (`git add -N`): `uninitialized @ L26` (two `check`s), `@ L38` (two invariants); `S/frozen/b2`, both modes, 7 to 8 s; harness (W/build) 2 passed; `--check-headers`
15176 of 15176. Plants in the form of `two_m1` / `twoloop_m1` on this file's text (`plant_copy.py`): each loses its own line. Every carrier text is lint clean on FINAL 3 (280bde25d872).
