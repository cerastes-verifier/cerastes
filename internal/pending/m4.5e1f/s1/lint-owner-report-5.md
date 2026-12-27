# lint-owner report 5 (M4.5e1f s1, 4th instance): Audit DL's F1/F2 in W, and the copy form in cp-wt

S = build/m4.5e1f/s1 under W. Work files: S/lint-owner/e/ (before/ = copies before my edits). Times are UTC, 2026-12-27. No prover ran but emissions of small programs through memrun. Counsel calls: 0.

## RED ON W: the F2 hunk contradicts an existing test
`PartCCallTests.test_listed_admission_the_count_local_that_is_the_calls_own_actual_is_not_checked_for_a_second_assignment` (W/scripts/test_lint_viper.py 21370; in HEAD, older than this
session) pins the text F2 refuses as CLEAN ("listed admission", S9). With F2 it fails. The orchestrator's three suites on W run the text that has F2.

Two ways; neither applied:
1. Revert F2, keep F1: `git -C W apply S/lint-owner/e/f1/revert-f2.patch` (lint_viper.py: the hunk, the docstring's sentence; test_lint_viper.py: my F2 test and `PASSED`). `apply --check` passes on W;
   on a scratch copy with it, OrderDCallTests and both listed admissions: 14 OK. The same must then go into cp-wt. This is my recommendation: the audit calls F2 a NOTE, older than Part D, and Silicon's
   call check sees the changed value.
2. Keep F2 and rewrite the existing test to expect the refusal: a change of a self-test expectation, so your or the owner's word.

## F1 and F2 as built (W and cp-wt)
`lint_offset_calls`: any line from behind the last call before the shape row up to the group's first line (run's first row, or the shape row) that names `block_of(A)` or `offset_of(A)` is refused
(lines already reported are not reported twice); a count or offset local that the call passes itself is not assigned between the shape row and the call (F2). No legal emitted line was found:
371 files of S/d2/vpr and S/d2/st with a range at an offset lint clean. Two ranges of one parameter are rejected by the front end, so each range has its own base.
Tests: OrderDCallTests + 3 (13 OK; on the old lint the three new ones fail). Mutate OrderDClassTests, CallClassTests: 8 OK. Order D battery (109 files): 97 controls clean, 2458 mutants, 0 clean.
Offset-related test_lint_viper classes on W: stopped by my 900 s timeout after 1562 of 1813, the one failure above, no errors; 251 not run.
F3 (base of a range of cells assigned between shape row and call) not touched; it is also pinned as a listed admission.

## Copy form (record 0081 item 7 (5)), cp-wt/scripts
- lint_viper.py: the copy branch in `_least_statement` (receiver exactly `loc(block_of(B), k)`, one witness, range `((0 <= k) && (k < N))`, N a positive literal, the whole line written again and
  compared); `_least_copy_group` (two statements, `v_<t>` then `d_<t>`, one B and N, binding exactly `(lm_v < lm_d) ? lm_v : lm_d`); in `_least_rows` the call is the PINNED
  `copy_arr_<t>(D, B, N, rd)`, B not assigned since; the view puts back `perm(B.f)`, so `array_copy_call_problem` is unchanged. The call form's path is untouched but for
  `why.setdefault(binding, ..)` (a message only). A call's range rewritten to `[0, N)` is read as a copy's and refused by the group check (test).
- testdata/least/copy.{c,vpr,vpr.map,base.vpr} (p1 and d2 emissions; `git add -N`), in SHAPES: view == base, lints clean. p1 verifies copy.c; d2 reports `permission` at both copies.
- test_lint_viper.py: 9 new methods in LeastStatementTests. test_lint_mutate.py: 1 new method. lint_mutate.py: `least-witness-range` and `least-binding-first-slot` also read a copy's text.
- S/tools/lint_battery.py: `copy_rows` (about 60 rows per copy group).

| check | result |
|---|---|
| LeastStatementTests | 42 OK; the 2 methods added afterwards (two flags, one witness) run alone: OK. The class was not rerun whole after them |
| LeastClassTests (all least-* classes on copy.vpr: all refused by record 0081, `least-inner-bound` has no site) | 3 OK |
| test_viper_tokens.py | 126 OK, 1 skipped |
| lint of the 70 files with a least statement (self-test, il-analyst emissions, testdata) | clean |
| lint of S/test-mutator-e/vpr (32 files, 156 statements in 30) | clean |
| view == base over S/il-analyst/tc (3 spikes) and copy.vpr | equal |
| 17 weakenings of the copy checks (S/lint-owner/e/weaken.py) | 14 killed in the run; "any binder count" killed by the test added after it (rerun alone); 2 equivalent (count 0 is already refused by LEAST_LINE_RE; a group of one or three fails the field test) |
| the battery over copy files with `copy_rows` | NOT FINISHED (590 s timeout; a second try on copy.vpr alone, 110 s timeout). Run: `CERASTES_JOBS=1 LINT_TREE=S/cp-wt S/tools/memrun python3 S/tools/lint_battery.py S/lint-owner/e/bat` in the background |
| test_lint_viper.py, test_lint_mutate.py whole on cp-wt | not run (final tree) |

So the copy rows of the battery have no verdict: whether one of them lints clean is unknown. Nothing of mine is running.
