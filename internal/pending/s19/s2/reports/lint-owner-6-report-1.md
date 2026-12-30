# lint-owner-6, report 1: Commit 3L (the lint reads the local that a call passes) and the Audit QL2 findings

**Outcome:** both parts are built, uncommitted. Both lint suites pass on the final code (3,728 + 244 tests; the 5 non-zero entries of `logs/rc.txt` are helper classes with no tests: Check, Row, FnCheck, Base, KeptSweep). The corpus run gives 26,528 files and 16 problems, none about a file's text: 15 are C++20 files that `S/w3/vpr/MANIFEST` lists and that are not there (the early test drafts of w3's regen, rc=1), 1 is that `S/w3/st` has no MANIFEST. No Silicon run, no check.sh, no counsel call.

## Commands (`. $W/build/env.sh`, `CERASTES_JOBS=1`)
- Suites: `bash S/lint-owner-6/psuite.sh` (one class a process, 3 at once; logs in `S/lint-owner-6/logs`).
- Corpus: `python3 $W/scripts/lint_viper.py -j 3 S/w3/vpr S/w3/st S/orch/lintc/vpr S/orch/lintc/vpr5` -> `S/lint-owner-6/corpus.log`.

## For the commit
`scripts/lint_viper.py`, `lint_mutate.py`, `test_lint_viper.py`, `test_lint_mutate.py`, and the untracked `scripts/testdata/bound_args/`, `quant_audit/` (and lint-owner-5's `quant_positions/`).

## Part 1: the binding rule (`lint_bound_arguments`, lint_viper.py 4382, dispatched after `lint_perm_locals`)
It covers a temporary `t__`/`b__`/`bl__` whose value holds a conditional and that a call takes as an argument, or that an amount row reads: assigned once; read by no line above the assignment; nothing between the assignment and the call changes the value (as briefed; also no block of the assignment closes); and no written-out conditional in a call where such a local could have been passed. The fallback passes because something between changes the value. Messages name the local and the line.

- **Wider than the briefing:** `Int` and `Bool` temporaries too, not `Ref` alone (a range's count: Audit C's p9/t4 reads it above its assignment). No false refusal in the corpus.
- **The range's and quantifier's locals:** they follow the same rules where their value holds a conditional. A quantifier base without one is left to the older rules: `p6/q1` and `p7/q1` of audit-c read it above its assignment on c2 (Audit C's N3, on a2 too), and this rule does not see it.
- **Checked on real faults:** over audit-c's probes emitted with frozen/c2 it flags every file `order.py` flags but those two; over the Part C tests emitted with frozen/b5 (before E6's repair) it refuses 44 calls; with frozen/d1 none.
- **Tests:** `testdata/bound_args` (6 texts); `BoundArgumentTests` (11); five mutant classes `ba-doubled`, `-after-row`, `-operand-assigned`, `-memory-written`, `-written-out` with `BoundClassTests`. 11 rule parts taken out one at a time: each fails a test.

## Part 2: Audit QL2
| Finding | Place (lint_viper.py) | Test (`QuantifierAuditTests`, `testdata/quant_audit`) |
|---|---|---|
| Blocking 1, spare framing row | `lint_pf_quantified_framing` 25973 | `test_a_spare_framing_row_...` (e9) |
| Blocking 2, guard stated by an earlier clause | `guarded_claim_problems` 26146 | `test_a_claim_whose_guard_an_earlier_clause_states_...` (g1x, g3 swapped and dropped) |
| Blocking 3, member claim without a guard | same | `test_a_member_claim_without_a_guard_is_asked` (k5b, n1x) |
| Should-fix 1, guard of a read with no binder | same, with `_outer_priors` 26108 | `test_the_guard_of_a_read_that_names_no_binder_...` (k4t, k8l) |
| Should-fix 2, marked rows in `if (S)` | `_rows_run_before` 26118 | the clean `n6r`; `test_the_marked_rows_inside_the_if_of_another_condition_...` |
| Should-fix 3, two wrappers read as one | `pf_unguarded_prior` 25819 | `test_a_clause_of_two_wrappers_...` |

Each fix taken out alone fails its test. The ten dangerous texts of the report that I ran (e7_drop60_61, e9_drop60, g1x/g3x/g3_swapped, g3_dropped, n1x/k5b_unguarded, k4t/k8l_b0swapped) are refused, and `n6r` is accepted.

- **Should-fix 1 costs no right text** of the corpus, so it is built. Its reach: it compares flag rows only, asks for one of them under conditions among the claim's, and only where the location has a flag row at all (a missing one stays `lint_loop_scalar_reads`').
- The auditor's notes for `s9.md` are not taken.

## Open
- **For the orchestrator, not lint:** the fallback of item 10 (b) is reached by a right-looking program, `int r = one() + gw(&a[h->v != 0 ? 1 : 0], 1);` (a value that reads memory, a sibling call between; `S/lint-owner-6/fb/fallback.c`). With frozen/d1 the call is written out. Silicon not run: by Audit C's account that form ends in exit 3. The record's sentence "no program of the tree or of S/tests-c reaches that path" stays true.
- The scoped audit of Commit 3L.
