# test-mutator-2: what Commit 1 still needs in tests and scripts

Read first `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/briefings/common.md` (`W`, `S`, `F`), then your predecessor's `$S/test-mutator-report-2.md` and `$S/test-mutator-state.md` (its context is full), and `$S/edg-backend-h-report-1.md` with both addenda. Role `test-mutator-2`; scratch `$S/test-mutator-2/`. Your files: `$W/tests/`, the doc examples, `$W/scripts/run_tests.py`'s tables, `$W/scripts/test_run_tests.py`, `$W/scripts/testdata/`.
The binary is `$W/build/` (at the new pin) once edg-backend-E2's state file (`$S/edg-backend-e2-state.md`) says that it is built.
1. `ChecksSelftestTests.SOURCE`: the third function on line 15, the count of `annotation_substitution_error` 2 to 3 (lines 4, 4, 15), 10 errors in all; the comment above it; `tests/README.md` about 564 to 577 (H's report 1 has the exact text).
2. A self-test of the hook `listing_failure` (H's addendum 2: program, exit 3, the exact line), beside `EventsReaderTests`.
3. One line for the tag F1: `[[gnu::constructor]] static_assert(1);` in C23 is `unsupported_attribute`, where a test of that rule stands already.
4. The new text of a diagnostic pragma in a system header (H's addendum 2): one test pins the words, if the harness can (`message` checks: `tests/README.md`); else say so.
5. Audit G's program 1 has no test on purpose (a file that changes during a run); check that nothing in `tests/` or `doc/` relies on a pragma in a file with blanks after a splice.
Run each touched test and class once (Silicon share 4; `flock $S/tools/runner.lock`). Do **not** run all of `run_selftests.py`: that is one run, mine, after the last edit. `counsel`: at most 2 calls. Report `$S/test-mutator-2-report-1.md`; then wait for the tests that Audit V asks for.
