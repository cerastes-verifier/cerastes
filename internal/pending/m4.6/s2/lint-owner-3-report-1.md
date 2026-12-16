# lint-owner-3 report 1 (M4.6 session 2, Part B): Audit BL's fixes to the lint's string rules

Every lint ran with `CERASTES_JOBS=1`, one at a time. Nothing under `src/`, `include/`, `tests/` touched; nothing committed.
[R] = produced this session (command or file named), [I] = inferred.

## 0. Outcome

All four items fixed as positive identification, each with refusing twins; the proof over the FINAL regeneration `b3f` holds: 0 problems (selftest 4474 files, vpr 11073 files), token corpus test OK.

| item | fix | result [R] |
|---|---|---|
| 1 (blocking) regrouped nonzero row | `str_row_norm`: a `forall` row counts as a string row only if it is exactly one top-level implication, unwrapped (`one_top_implication`); else it equals no row (marker `STR_REGROUPED`), is counted nowhere, consumed nowhere, not skipped from `lint_quantified_rows`, and is refused with its own message | `neg_regrouped`, `r1`, `t1`, `t3`, `i15`, `b1_bodied_owned_ensures_regrouped`, `r2` refused (`probes-after1.txt`); `lint_mutate --classes clause-regrouped --scope contracts` over the four emitter fixtures + `neg_faithful`: 140 mutants, **0 clean**, 122 refused at the line, 18 refused elsewhere (before: 6 clean) (`lm-show.log`) |
| 2 (blocking) B6 ghost | `_string_ghost_bound` replaced by `_string_call_problem`: from the call upward the lines are the call's row list (an `assert`, an assignment to another temporary, a comment/blank line) until the binding of the ghost; no `if`/`}`/label/`goto`/call/heap write/`var`/inhale/write of the ghost or of the pointer in between; the search stops at the method's body; pointer and ghost are temporaries; case (ii): `(o.sl, o.p)` is a ghost/pointer pair of the caller (same stem) and NEW-Q is right above; case (iii): NEW-P right above, same temporary and the callee's cell. An assignment to an `sl_*` formal is refused anywhere (note 6) | `g1`, `g1b`, `g2`, `g3`, `g4`, `g5`, `s1`, `s2`, `s3` refused |
| 3 (blocking) call rows | the same function requires NEW-B, NEW-T, NEW-N for every string argument, NEW-Q (case ii), NEW-P (case iii, range and array), each between the binding and the call as the il-analyst's text; a missing one is refused at the call line | `i9`, `i10`, `i11`, `past_QBTN_dropped`, `stale_ghost5_rows_dropped` refused |
| 4 (false refusal) | only a row that names a ghost length (`sl_*`, or a temporary some binding line of the method writes) is held to B5's string-row rules, in an `assert` and in a clause; a cell compared with 0 that names none is a user's check and is not skipped from the quantifier rules | `fp.vpr` clean (both lines); a user `requires` of a cell at an integer formal in a trusted method clean |

`probes.sh` (`lint-owner-3/probes.sh`) lints each of the auditor's 81 programs: before 32 clean, after **16 clean = fp + the faithful/sanity programs (neg_faithful, sanity_owned, stale_sanity, t0, t2, two_sanity), the four user-check programs u2/u3/u4/u8 (plain asserts/invariants of the user's own), r3 (the plain spelling of the bound row, same meaning), e8 (an unused `str_fz_uchar` block, harmless) and the three "wrong but pure end" programs m5/m6c/m6e that Silicon checks (auditor: B3 none)** (`probes-before.txt`, `probes-after2.txt`).

## 1. Rule changes, each with its reason (all in `scripts/lint_viper.py`, `lint_string_atoms`)

1. `str_row_norm(raw)` (new) used for every clause and every body `assert` the string rules read, and the callee's terminator row. Reason: item 1. The bound and terminator rows have no implication: every other grouping of their tokens is ill-typed, so no marker is needed (I first wrote a bound-row branch, found it untriggerable by a typed program, and removed it).
2. Clause loop: the "row of no string parameter" refusal now applies only when the row's ghost is an `sl_*` name; its message says "regrouped" when the marker was set. Reason: item 4 for clauses (a user `requires s[i] == 0` was refused by name).
3. Body asserts: `ghosts` = temporaries written by a binding line (`STR_FZ_BIND_RE` / `STR_OWN_GHOST_RE`) in the method. A terminator/nonzero-shaped assert whose ghost is neither `sl_*` nor in `ghosts` is skipped (user check). A regrouped one that names a ghost is refused. The old branches (return rows of an owned atom, `_string_call_follows`, the C++ `v_` terminator check of lint-owner-2) are unchanged.
4. Assignment to `sl_*`: any statement whose left side holds an `sl_*` word is refused (note 6).
5. `_string_call_problem` replaces `_string_ghost_bound` (items 2 and 3). A comment or blank line (empty code view) between is tolerated: it says nothing. `_string_call_follows` stays (the converse: a T/N row over call temporaries is followed by its call).
6. Note 7: a bound row in an `ensures` was already refused (`want == 0`); the existing twin replaced the `requires` row, so it also failed for the absence. New isolating twin adds the `ensures` row beside the `requires` one.
7. I had dropped the `if not d.has_body: continue` line before the body rules in my first edit; the b3 corpus found it (4 false refusals in `negative/str_call_owned_handed_away`: the bodyless `f_eat__2` scanned the file with the wrong caller). Restored; twin: the base programs include `bodyless_copy(OFFSET)` and `bodyless_copy(OFFSET, "f_tail__2")` (own-string calls in a file with a bodyless method). A private mutant without the line fails that test.

NEW-P "before every binding line, with no call" is NOT a separate rule (it would force every B1-B4 test program to carry a perm row); a binding is a binding of a call, and a call's check requires NEW-P right above it. A binding with no call after it is still B3's (as before).

## 2. Twins (`scripts/test_lint_viper.py` `StringAtomTests`, new tests) [R: `StringAtomTests`, 33 + more, OK]

`test_a_regrouped_row_of_a_string_atom_is_refused_wherever_it_stands` (nonzero and value-permission rows in a bodied read method, bodyless copy, owned `ensures`, bodyless owned; NEW-N of a call; NEW-RN of an owned return), `test_a_regrouped_row_is_no_string_row_and_the_plain_one_is_counted`, `test_each_row_a_string_call_carries_is_required` (NEW-P array and range, NEW-Q, NEW-B, NEW-T, NEW-N in case ii and iii, dropped and replaced by a comment), `test_each_row_of_a_call_is_the_rows_of_its_own_temporaries`, `test_a_ghost_length_a_binding_line_did_not_write_for_this_call_is_refused` (11 cases: if/else, branch, goto, label, pointer rewritten, ghost rewritten, incremented, heap write, call, inhale, earlier binding), `test_a_binding_in_another_method_or_above_the_body_binds_nothing_here`, `test_an_own_string_ghost_is_the_end_of_the_callers_own_string_for_the_same_parameter`, `test_the_row_new_q_stands_right_above_the_own_binding_and_is_the_bound_it_names`, `test_an_assignment_to_a_ghost_length_formal_is_refused`, `test_a_bound_row_in_an_ensures_is_refused_beside_the_requires_row`, `test_a_plain_assert_of_a_cell_against_zero_that_names_no_ghost_length_is_a_users_check` (item 4, clean; and what names a ghost stays refused). Changed: `test_the_terminator_and_nonzero_rows_of_a_call_are_followed_by_the_call` asserted that dropping the T or N row of a call is NOT a lint rule ("G1 of part-b-vir.md"); item 3 reverses it, so the assertion now requires "NEW-T is missing" / "NEW-N is missing". This is a lint-test expectation, not a `tests/` `expect:` line. `test_the_base_programs_are_clean` has two more programs.
`scripts/test_lint_mutate.py` `StringClassTests.test_every_regrouped_row_of_the_string_fixtures_is_refused`: `lint_mutate` `clause-regrouped` over the four emitter fixtures, `--expect-refused clause-regrouped`: the real lint refuses all (0), a blind lint does not (1). (The harness is `lint_mutate`, not `run_tests.py`; no `--check-headers` change.)

**Twin of the lint itself** (`lint-owner-3/mutcheck.py`, private copy, `StringAtomTests` failfast): 24 weakened conditions, **24 killed** (`mutcheck.log`): marker off, wrapped forall allowed, regrouped message branch, clause `sl_` condition, body ghost-name condition (twice), regrouped body refusal, `sl_` assignment, temporaries check, write of pointer, calls between, other lines between, binding's pointer, NEW-P row, cell field, own pointer, own pair, NEW-Q, NEW-B, NEW-T, NEW-N, no binding, callee cell none. The has_body mutant is killed by the new base-program twin. Not covered by a weakening run: the "ghost temporaries" derivation is covered by the item 4 refusal twin (`body ghost temps not names`).

## 3. Proof [R]

| command (`CERASTES_JOBS=1`) | result |
|---|---|
| `python3 scripts/test_lint_viper.py` (whole, final code) | `Ran 2339 tests ... OK` (`lint-owner-3/test-lint-viper.log`) |
| `python3 scripts/test_lint_mutate.py` | 64 tests OK (`test-lint-mutate.log`) |
| `python3 scripts/test_viper_tokens.py` | 121 OK, 1 skipped (the corpus test) (`test-viper-tokens.log`) |
| lint of every string file (`sl_` or `str_fz_`) of `b3f/vpr` | 216 files clean (`files-b3f.txt`); of `b3/vpr` 208 clean, of `b1/vpr` 178, of `b1/selftest` 19 |
| `lint_viper.py b3f/selftest/*.vpr` | `4474 files clean`, exit 0 (`lint-b3f-selftest.log`) |
| `lint_viper.py b3f/vpr` | `11073 files clean`, exit 0 (`lint-b3f-vpr.log`, ~20 min) |
| `CERASTES_TOKEN_CORPUS=b3f/vpr:b3f/selftest test_viper_tokens.py AllowListTests.test_the_corpus_of_the_table` | OK, 214 s (`corpus.log`) |
| `lint_mutate --classes ensures-false,row-dropped,row-doubled --scope contracts` over the string fixtures | 576 clean mutants, **none on a bound, terminator, nonzero row or the value-permission row of a `requires`**; 16 clean on read atoms' `ensures acc(... v_schar, amt_0)` and the `ensures`-restated rows of bodied methods (Silicon checks a bodied method's ensures; dropping the give-back only weakens). Same family as the auditor's item 11 on range rows of user-declared trusted methods: I did not change it. On a bodyless trusted string method `ensures false` of any row, the user's own ones included, lints clean: a trusted contract is the user's claim, pre-existing, listed [R: ad hoc run, not kept as a test] |

Not run: `scripts/check.sh`, `run_tests.py --check-headers` (no harness change), `scripts/format.sh` (Python), Silicon on any program.

## 4. For the orchestrator

- The lint now refuses a call whose rows differ from `part-b-vir.md` 3.3 in order or content (a comment/blank line is the only tolerated extra line). If the lowering's order changes (rows between binding and call other than `assert` and `t__k :=` assignments; e.g. a loop or if), the lint refuses the encoder's own output: the corpus (b3f, 216 files) is the evidence it does not today.
- Item 11 of the audit (`lint_mutate` clean mutants on range rows of trusted methods) is not in my scope and unchanged.
- Files changed: `scripts/lint_viper.py`, `scripts/test_lint_viper.py`, `scripts/test_lint_mutate.py`. New: scratch under `build/m4.6/s2/lint-owner-3/`.

Note: after the proof I added one docstring paragraph to the module's "Strings" section (no code); `StringAtomTests.test_the_base_programs_are_clean` and `StringFzTests` re-run OK afterwards. Processes: none left running. State: `build/m4.6/s2/lint-owner-3-state.md`.
