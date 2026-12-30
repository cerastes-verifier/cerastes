# test-mutator-H, instance 2, report 2 (M4.8 session 1)

**Verdict: done, no soundness finding. Harness for record 0088 item 2c built and self-tested; Part N's 9 pairs and Part P's tests placed. The tests have not run on `p1` or `n1` (waiting for your word); the harness reads `n1`'s own note.**

S = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s1`

## Harness (scripts/run_tests.py, scripts/test_run_tests.py, tests/README.md)
- `// expect: internal-note <message> @ L<n>` (whole message, exact; no `<file>:` form, as the record writes it), with every failing case of 2c.
- `INTERNAL_NOTE_FILES`: 9 files, each with its entry; run and `--check-headers` fail on an unlisted carrier and on a listed file without a line. Pinned in the self-test.
- Self-tests: 5 `InternalNote*` classes (24 tests) plus the real-driver line test. 19 mutants of the new rules: all killed.
- `DRIVER_SELFTEST_MIN` 94 -> 2319 (edg-backend's count with Part N; a build without Part N now fails that test).
- For test-mutator-M (already uses them): `Expectation.internal_notes` (`.message`, `.line`), `parse_verify_output(...).internal_notes` (`.file`, `.line`, `.message`, `.raw`).

## Tests (all pre-registered before any run)
- Part N, `tests/memory/` + `negative/`: E10, E11, E12, E13 (two forms: `return &p[3].x;`, `sinki(&p[n].x)`), E14 second form, E23 (both), E24, each with its repaired twin. E10's `invariant` and `while` are on one line.
- Part P: the 48 drafts; 15 CH2O programs plus 7 positive twins and wrong variants (`ch2o_*`; pointer locals where C++ rejects an array comparison); `str_result_reject_double_negated_order.c`; `ptr_order_member_trusted.c` + edge twin.
- Flips of 2201: `negative/ptr_spec_order_members_wrong.c` deleted, same program now `ptr_spec_order_members.c` (verified), new twin `_reversed_wrong.c`; `ptr_arith_order_two_objects.c` lost L28's line, replaced by a comment so L22 and L33 keep their numbers.

## Ran
- `--check-headers`: 16756 of 16756. Front end only (no Silicon), base binary, 188 runs: as expected. Native-ok, 32 tests, clang and GCC: clean.
- The 160 harness self-test classes not behind `e2e_gate` (1377 tests): 3 failures, all from `doc/modules/ROOT/pages/memory.adoc` L1724 and L1843 including examples that do not exist yet (`memory/pointer_order_members.c`, `_error.c`). Not mine; owed.
- Base run on clang4 of the Part N, CH2O, flip, trusted tests (my lane runs removed afterwards). Part N negatives: status 3, with the pre-registered errors and internal rows (line and message); CH2O and positives as predicted, the Part P ones reported.
- `drivernote.py`: base FAILS the driver-line test (no note), `n1` passes both (2 runs through memrun).

## Corrected after the first base run (invariant 1: all new files)
1. `fnptr_result_after_fill_untied_wrong.c`: `lifetime` moved from the `if (*c == NULL)` line to its `return 0;` (now L47).
2. `ch2o_eq_two_objects.c`: `compare`'s `requires` `cerastes_live` -> `cerastes_reads` (with `live` the comparison is rightly reported in the callee).
3. `reads_beside_range_loop_write.c` (`(void)` casts) and `ch2o_end_of_array_loop*.c` (`return i - 4;`): native warnings.
Before any Silicon run: CH2O c16, c18, c19, c20 restated with pointer locals; c14, c23 written without an unused local.

## Commands for the frozen builds (at most 2 jobs; each more than 4 minutes, start in background)
    W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8; S=$W/build/m4.8/s1
    # Part P on p1: 76 files, 152 runs, about 12 min (my estimate from ~8 s a run)
    MEM_ONE=16G $S/tools/memrun python3 $S/tools/rt.py $S/env-p1.sh --vpr-dir build/m4.8/s1/tmh-p1/vpr -j 2 $(python3 -I $S/mine.py partp)
    # Part N on n1: 18 files, 36 runs, about 4 min
    MEM_ONE=16G $S/tools/memrun python3 $S/tools/rt.py $S/env-n1.sh --vpr-dir build/m4.8/s1/tmh-n1/vpr -j 2 $(python3 -I $S/mine.py note)
    MEM_ONE=9G $S/tools/memrun python3 $S/drivernote.py $S/env-n1.sh     # passed already
Expected: all PASS. On a build with both parts, run both lists.

## Not covered / not run
- No test yet for an ordering of pointers in a lemma body, in a function-pointer type's contract, in a loop's `keeps`, or in a `do … while (0)` invariant (record 0088 items 1c and 1d name each; an unclassified one is status 3). Worth four small pairs if il-analyst-P's final code treats them apart.
- Not run: the 44 `e2e_gate` classes (other than the two above), `viper_mutate.py`, `lint_viper.py` on the new tests' Viper, check.sh.
- Part N negatives fail on any build without Part N (status 3), and Part P's positives on any build without Part P: each part's tests go with its commit.
- No counsel call.
