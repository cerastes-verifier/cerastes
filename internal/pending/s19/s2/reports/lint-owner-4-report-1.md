# lint-owner-4, report 1: the lint reads record 0086's quantifier positions

**Outcome:** done, uncommitted. Both lint suites pass on the final code; the lint is clean over the corpus and over the new tests' Viper.

## Runs (`. $W/build/env.sh`, `CERASTES_JOBS=1`)
- `bash $S/lint-owner-4/psuite.sh` (both suites, 24 shards in 6 processes; 3,695 + 242 tests): 23 shards rc=0; viper shard 10 had one error (a test wraps `app_guard_quantifier_problem`, to which I had added a parameter); I removed the parameter and reran it: ran 205, failures 0, errors 0 (`shard-test_lint_viper-10.log`).
- `lint_viper.py -j 8 $S1/a2/vpr`: 19893 files clean. It ran just before that last edit (same behaviour).
- New `tests/memory` `forall_*`, `do_while_pure_read*`, `call_lend_*literal*`, regenerated with `$S/frozen/b3` into `$S/lint-owner-4/vpr`: 618 files clean (after the last edit). Session 1's lint had 38 problems in 14 of them.
- The self-test's 37 new files (`$S/q5/st4` against `$S1/a2/st`): clean.
- Not run: check.sh; the lint over all of st4; Part C's Viper (`frozen/c1`); a whole-tree regeneration with b3.

## A question (plan §2): edits outside S19's column
- **In S20's column:** `_leaf_quants` (now line 22134), `LeafRows` (22266, 4 hunks), `lint_quantified_rows` (24289, 3 lines).
- **In no row's column:** `quantifier_literal_problem`, `wildcard_row_problem`, `_guard_problem`, `loop_prior_verdict`, `loop_framing_runs`, `loop_checked_conjuncts`, `app_guard_quantifier_problem`, `without_prior_clauses`, `call_row_site_counts`, `classify_quantified_lines`, `_leaf_row_is_call_or_return`, `lint_pf_quantified_framing`.
- New code: after `_guard_problem` (19475 to 19690: `quantifier_chain` and its readers), before `app_guard_quantifier_problem` (`_inbounds_reads`), `_has_marked_row_beside`, `claim_verdict`, `pf_unguarded_prior`. `contract_line_verdict` is S19's.

## What is accepted now that was not (for Audit QL)
1. A claim of an `invariant` or `assert` under guards and arms (`quantifier_chain`, record 0086 items 8 and 11), and the obligation lines that name it in their prior.
2. In `assert` and `invariant`, a guard printed bare (a name, an application, a field read); `true`/`false` stay refused. `requires`/`ensures` keep the one parenthesis.
3. A claim under an application guard: in an `assert` only in a loop's run or beside a quantified `wildcard` row. Its preconditions are left to Silicon.
4. A marked row that the claim's verdict marks (a memory-free `pf_` in the reach).
5. A `pure` `__wf` framing row without the `(!g)` guard, for a positive clause only, when every conjunct of its prior is stated by `requires` or an earlier `ensures`. In C++ the `ensures` of `forall || r` and `r || forall` print the same, so the text cannot tell them apart; a row without the guard asks more, never less.
6. In an `invariant` line, an application's quantified clause whose element and constant-offset reads use the in-block test (or a site atom's interval).
7. A call's member-element row with local assignments and the expression's other calls between it and its call.
- Tightened: the bare body of a guarded clause can no longer be named in a prior.

6 and 7 are not Part B forms in the narrow sense: 6 is a gap the base has (base Viper, base lint: refused), met because `forall_pure_first_loop*` now holds it (record item 7); 7 is needed by `forall_call_member_argument*` (item 6).

## Tests added
- `lint_mutate.py`: 7 classes `fq-pos-{not,implies,condition,eq,ne,iff,sibling}` (72 classes; `test_lint_mutate.py`'s list and a position test).
- `test_lint_viper.py`: `QuantifierPositionTests`, 12 tests; `testdata/quant_positions/`, 12 files with a README (untracked: add it).

## Open
1. **Encoder against record 0086 item 8.** With a `pure` function that reads memory in a `check`'s guard, the two marked `wildcard` rows carry its application in the reach; the record says the reach keeps only what reads no memory. The lint refuses it (fail closed). No test of the repository has the shape, so nothing fails today. Probes: `$S/lint-owner-4/probes/` (`chk_rdp`, `chk_rdp_arm`, `chk_pfq`; 18 problems). Either the encoder drops it from the reach, or the record and the lint change.
2. `CERASTES_ENSURES(r, r ? cerastes_forall(..) : true)` of a `pure` function (`$S/q5/forms/ens_arm.c`): refused (1 problem); the base lint refuses the same base Viper, and no test holds it. Record item 8 says those forms "stay as they are".

Counsel calls: none.
