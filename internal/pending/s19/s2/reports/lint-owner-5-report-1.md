# lint-owner-5, report 1: the lint after Audit QL

**Outcome:** B1 and B2 are fixed, should-fix 1 to 4 are done, note 5 is not taken. Uncommitted. Both lint suites pass on the final code (3,710 + 242 tests, 24 shards, all rc=0). The corpus lint gives 26,991 files and 1 problem, which is not about any file's text: `S/w2/st` has no MANIFEST. Counsel calls: none. check.sh: not run.

## Commands (`. $W/build/env.sh`, `CERASTES_JOBS=1`)
- Suites: scratchpad `psuite.sh $W/scripts S/lint-owner-5-final` (6 processes; logs there).
- Corpus: `python3 $W/scripts/lint_viper.py -j 4 S/w2/vpr S/w2/st S/lint-owner-4/vpr` -> `S/lint-owner-5-corpus.log`.
- Position tests: `python3 $W/scripts/test_lint_viper.py QuantifierPositionTests` (27 tests).
- Audit texts: `m1_swapped`, `m2_swapped`, `m3_swapped`, `m3_dropped`, `e3_old_two_drop61` are refused; so are `s1_false` and `s2_dropped`. `e4_left_only`, q1 to q9 and lint-owner-4's `chk_*` probes are clean.

## Built (`scripts/lint_viper.py`, line numbers)
- **B1**: `lint_pf_quantified_framing` (25850): each framing row serves one class of one `ensures` (`used`, 25883), clauses in order.
- **B2**: a new rule, not edits inside `LeafRows`: `guarded_claim_problems` (26002) with `lint_guarded_claim_rows`, `_element_rows`, `_rows_run_before`; `quantifier_chain` now records each leaf's own conditions (`QuantChain.under`). For each element that a claim under a guard reads, member or plain: a flag row; a bound row for a named array; in a `check` the two marked rows; in a loop a framing row in each run. All stand under conditions among the claim's and the loop's other clauses. It covers loop invariants, `check` claims and the asserts of a `do ... while (0)` clause. Ghost values were not tried.
- **Should-fix 1**: `_permission_rows_before` and `_guard_reads_covered`: a value read in a guard has its flag row.
- **Should-fix 2**: `_constant_value` (19511), used by `_chain_condition_ok` and `_guard_problem`.
- **Should-fix 3**: `pf_unguarded_prior` takes a wrapped conjunction apart; `memory_free_pfs` is now `reach_free_pfs` (every `pf_`).
- **Outside my predecessor's functions:** the call site in `lint_vpr` (37599). It passes the check facts plus the `invariant-entry` lines.
- **Tests**: `QuantifierPositionTests` 12 -> 27; `testdata/quant_positions/` 12 -> 20 files (untracked: add them; README updated). The unbalanced framing edit is balanced. `test_the_reach_of_a_marked_row` changed with should-fix 3.

## Should-fix 4: the rules nothing noticed
- All nine out at once, whole suite: only two older tests failed. `LeafLoopRealTests...asked_over_what_their_read_is` holds flag row against marked row; `PureFunctionTests...application_in_a_guard_of_an_assert_is_refused` holds `_has_marked_row_beside`.
- New tests hold the other seven (earlier `ensures` only, `(!` guards only, membership counts, a call that writes a root, `wildcard` in a leaf, the chain's leaves in `_leaf_quants`, the bare body in a prior). Each fails with its rule out.
- The `<==>` rule is redundant; no test.
- Of the new rules, on the final code, 17 removals taken one at a time against `QuantifierPositionTests` were all noticed.

## For `internal/notes/s9.md`
1. "The lint asks no rows of a plain element that a claim without a guard reads (dropping the flag row of `forall_check_local` is accepted): asking for them refused 27 older unit tests that build claims with no rows, so the rule stands for claims under a guard only."
2. "The rows asked of a claim under a guard are one of each kind per element: a row dropped from two that stand for one read under different paths of the body is not noticed, and a framing row is matched by its trigger term, not by its places."
3. "A guard that is false only across nested arms (`g ? (g ? true : forall) : true`) is accepted, as before record 0086."
4. "The mutant classes `fq-pos-not`, `-implies`, `-condition`, `-iff` and `-sibling` are refused by older rules, so they do not test the marking; `QuantifierPositionTests` does."

## Open
- Audit note 1 (a flag row compared with and without its guard) is unchanged for claims without a guard. Under a guard, the new rule refuses a member's flag row whose guard is not among the claim's.
- The scoped re-read. It might look at which lines count as a claim: a line that is a chain of guards as a whole, so an obligation line with a quantifier in its prior is none.
