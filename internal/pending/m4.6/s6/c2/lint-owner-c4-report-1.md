# lint-owner-c4 report 1 (M4.6 session 6, Phase 1): Audit CL3's items B1, S1, S2, S3, S5, N1

[R] = read in code or output I produced this session; [I] = inferred. Every lint and test ran with `CERASTES_JOBS=1`, one at a time; no process of mine is left (`ps` checked). I changed only `scripts/lint_viper.py`, `scripts/test_lint_viper.py`, `scripts/lint_mutate.py`, `scripts/test_lint_mutate.py`. Nothing committed, no phase-2 work started. Scratch/logs: `build/m4.6/s6/lint-owner-c4/`; state: `build/m4.6/s6/lint-owner-c4-state.md`.

## 0. Outcome: Phase 1 done; every exhibit of CL3's blocking list and S1 to S3 is refused, each with a twin

| check | result [R] |
|---|---|
| CL3's 78 exhibit files (`atk/`, CLI incl. token stage) | B1 R1, X14, X15 refused ("a holder's body ends in exactly one `label l_end`"); S1 W1, W1c, W1d, W1e refused; S2 X8, X9, X9b refused; S3 P7a, P7b, P7e, P7f refused (P7c, P7d, Y1, Y2 still refused). Unchanged and clean as before: R4b (see 3.1), the U*, G4 to G8, G12, Y3, C1-unchanged files (not in the list). `lint-owner-c4/atk1.out` |
| the 248 tagged files of `c2/st` + `c2/vpr` | 248 clean (first edit of S3 had refused 6 `__wf` guard rows; fixed, see 2) |
| `lint_viper.py build/m4.6/s6/c2/st/*.vpr` | `4588 files clean` (`st.out`) |
| `lint_viper.py build/m4.6/s6/c2/vpr` (regeneration, MANIFEST) | `11848 files clean (run 20261218T162133Z-5438ec54)` (`vpr.out`, 37 min) |
| `test_lint_viper.py` | `Ran 2460 tests ... OK` (1296 s; was 2455: +5 `ReadOnlyBlockTests`) (`tlv.log`) |
| `test_lint_mutate.py` | `Ran 75 tests ... OK` (was 74: +1) |
| `test_viper_tokens.py`, `CERASTES_TOKEN_CORPUS=c2/vpr:c2/st` | `Ran 121 tests ... OK`, no skip (`tvt.log`) |
| `lintcmp.py --base <HEAD lint> --new . scripts/testdata` | 447 files, newly refused files 0, new-not-in-base lines 0; gone 216, all in `part_c2` files (checked: 0 gone lines elsewhere) (`lintcmp.out`, `lintcmp.0.*`). The file count is 447 where my predecessor saw 446: one more file under `scripts/testdata`, not mine [I] |
| the lint's own twin: `lint-owner-c4/mutcheck.py` (11 weakenings of the new conditions, one at a time, in a private copy, running `ReadOnlyBlockTests`) | all 11 KILLED (`mutcheck.out`, case 0 run separately) |
| `lint_mutate.py` over `scripts/testdata/part_c2`, the 6 new classes, `--scope contracts --expect-refused` | 0 clean mutants (`mut-new1.out`: 22 + 12 + 12 + 12 + 6 + 26 mutants); `ro-group-moved` under `--scope trusted` too: 6 mutants, 0 clean |
| `test_run_tests.py`, `--check-headers` | not run: no harness change |

## 1. What changed in `scripts/lint_viper.py` (section "Read-only blocks")

- **B1** (`ro_body`): `if len(labels) != 1` adds "a holder's body ends in exactly one `label l_end`" at the method's line (C1's rule, `_lit_return_rows`); the end-of-body rows check stays as `elif labels[0] not in exits`.
- **S1** (`ro_body`, RO5): the store's root is identified positively. Every store the lowering writes is `<local>.<field> := ...`: in the 4,588-file self-test all 11,254 stores and in the regeneration all 55,952 have exactly that shape (`lint-owner-c4/shapes`-style grep, [R]: the sed-normalised LHS is `I.I` for all). Now: a lhs that names a block's word or any local of `tainted` anywhere (including inside `loc(block_of(t), ...)`, `member(t, 0)`, `(t)`) is "a store through a read-only block's address"; any other lhs that is not `<ident>.<field>` is refused as "not a local". Applies to every body in a tagged file.
- **S2**: (a) a holder's `requires`: the global facts row stands before the groups; (b) `program_start`: each global's rows are together and in the declaration order of the blocks (the owner of a row is the first `GB_` word; the facts row is skipped; a global's rows may not return after another's, nor stand before an earlier-declared global's). The order of rows inside a holder's `ensures` is not pinned (the encoder puts the result's range rows first and the groups before the user's rows; no row's meaning depends on it) [I].
- **S3**: `ro_scan_rows` (requires, ensures, loop invariants of every non-`program_start` method) now also refuses any row that names a tagged block and is none of: its group, the global facts row, a clause whose name stands only in the contract's framed read of an element (`ro_strip_reads`, the chain code factored out of `ro_body_line_problem`, same text rules), or the one row a `__wf` method writes for a read (`ro_guard_row`: `(G) ==> (v_post == v_pre)` with `G` the framed read's bounds over `loc(GB_K(), 0 + <index>)`, byte for byte, the index naming no block). The bodyless-`ensures` rule stays.
- **N1**: see 2.

## 2. Tests (`scripts/test_lint_viper.py`, `ReadOnlyBlockTests`, +5 tests) and classes

- `tokens_problems(texts)`: `lint_vpr` plus the token stage the CLI runs (`token_check_files` with `TOKEN_CHECK` patched on), one JVM for all texts.
- `test_a_holder_ends_in_exactly_one_label_l_end_so_its_return_rows_cannot_be_dropped_whole` (B1; 12 twins through both stages): direct holder `f_g__0` and edge holder `f_f__1` of `ro_chain`; label and goto renamed with the run dropped and kept; no label/goto/`assert false` and run dropped (X15); no label and run dropped; no label only; a second `label l_end`. Control: the unedited program is clean through both stages.
- `test_the_return_rule_holds_through_the_token_stage_for_the_one_thing_per_line_forms` (N1): the run dropped with `goto l_end;`, `if (true) { goto l_end }`, `res := res; goto l_end`: refused by lint or token stage, the control clean in both (proves the stage ran). The existing return-rule tests still call `lint_vpr` in process only; the new tests are the ones that fix the dependency on the token stage.
- `test_a_store_names_its_receiver_as_one_local` (S1; 7 twins + a control that a local tied to nothing is clean).
- `test_a_group_stands_where_the_encoder_writes_it` (S2; X8 and 4 reorderings of `ro_mix_mutable`'s `program_start`, incl. X9, X9b; the emitted order clean).
- `test_a_clause_row_that_names_a_block_is_its_group_the_facts_row_or_the_framed_read` (S3; 5 extra rows x `requires`/`ensures`, a loop invariant, the entry's `requires`, 6 edits of the `__wf` guard row, the emitted guard row clean).
- `lint_mutate.py`: 6 new classes `ro-store-expression` (S1), `ro-label-renamed`, `ro-label-removed` (B1), `ro-facts-moved`, `ro-group-moved` (S2), `ro-clause-value-added` (S3); `RO_CLASSES` is 26; `test_lint_mutate.py`: counts for `ro_two_blocks` in both scopes, one test that each class changes what it says and applies cleanly (map kept aligned: group and facts moves permute the texts of their own lines). The existing real-vs-blind test runs all 26 classes (the blind lint fails them).
- The mutcheck list (all killed): B1 count, B1 end-rows, S1 non-local, S1 tainted word, S2 facts, S2 rows-return, S2 order, S3 clause rows, S3 guard exact, S3 guard index, S3 guard accepted at all.

## 3. For the orchestrator

1. **R4b stays lint-clean** (a `goto l_ret` before `assert false; label l_end`): its only path reaches `assert false`, Silicon refuses it (CL3). With exactly one `label l_end` that is the last label and preceded by the rows or by `assert false`, I find no verifying variant [I]. I did not add a rule for goto targets. Say if you want gotos in a holder pinned to `l_end` / `l_brk__N` / `lh_N` (the only targets in the 248 tagged files: `goto l_end`, `goto l_brk__N`).
2. **S3's `__wf` row**: the only shape the encoder writes for a read in a contract's definedness method is `requires (G) ==> (hv_post == hv_pre)` (26 of the 248 tagged files carry such a row; seen in `ro_contract_read`, `const_array_contract*`). I accept exactly it. A probe of a constant-index read on `frozen/c2` (`build/m4.6/s6/lint-owner-c4/probe/k.c`) writes the guard only in `assert` rows of the `__wf` body, no `requires` row, so no constant form is accepted (fail-closed).
3. **Not done (not in my list)**: CL3's S4 (a pointer global initialised with a tagged block's address, not reproduced) and N2 (the base's blindness to a dropped bounds/permission/flag row in a mutable array, old behaviour).
4. The S2 rule for `program_start` assumes the encoder writes a global's rows together in declaration order. All 248 tagged files agree [R]; a later encoder change to that order (for example Part H's rows) would be refused and needs the rule's text read, not just the corpus.
5. `lint_mutate.py`'s "12 ROWS NOT READ" message is old behaviour (the `function str_fz_schar(B: Block, ...)` rows in `ro_lend_conflict` and `ro_strlen_array`, which `methods_of` does not attribute), not caused by the new classes [R: `row_coverage` over the 12 files].
6. Run times (share 1): `test_lint_viper.py` 22 min, the regeneration lint 37 min, token test 5 min, `st` 6 min.

## 4. Files
Changed: `scripts/lint_viper.py`, `scripts/test_lint_viper.py`, `scripts/lint_mutate.py`, `scripts/test_lint_mutate.py`. Scratch: `build/m4.6/s6/lint-owner-c4/` (`mutcheck.py/.out`, `tagged.txt`, `*.out`, `*.log`, `lintcmp.*`, `probe/`). State: `build/m4.6/s6/lint-owner-c4-state.md`. Ready for the orchestrator's snapshot of the lint; phase 2 not started.
