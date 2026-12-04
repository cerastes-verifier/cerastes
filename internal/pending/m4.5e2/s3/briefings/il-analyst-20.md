[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md.]

Your role is il-analyst, instance 20. Yours: src/viper/selftest_cases43.inc (and selftest.cpp only if a call
must go). NOTHING ELSE changes: not src/vir, not src/backend, not tests/, not scripts/.

You continue from build/m4.5e2/il-analyst-state.md (last PROVED snapshot refs/tmp/e2-il78; the worktree's
src/vir and src/viper equal it; next free name e2-il79) and build/m4.5e2/il-analyst-report-19.md.

ONE SMALL TASK: REMOVE BY NAME the two self-test cases `e2c4b_unnamed_row_invariant_ok` and
`e2c4b_unnamed_row_invariant_wrong_fail` (instance 19's: a quantified callee applied IN A LOOP INVARIANT over a
local array, with a matrix row for the unnamed parameter). Reason: the Viper lint's application-guard rule
(an OLDER rule; the frozen base lint refuses the same lines) refuses a quantified callee applied in a loop
invariant over a LOCAL array, and check.sh lints the self-test's output; the form is the base's, not Part
C's, and its lint gap goes to S9's list. The two CHECK-position cases `e2c4b_unnamed_row_check_ok` and
`_check_wrong_fail` STAY and keep pinning the row's exemption.
Then: the pinned clang-format over the file (by hand, as before); the build under build/m4.5e2/build.lock;
the self-test: 0 problems, and the counts (4,079 lowering cases expected; 726 rejection cases); condition
(d): `diff -rq` against the local baseline (/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/
m4.5e2-s3-local/build/e2s3-base/vir, read-only): 0 differ, 0 only in the baseline; `diff -rq` against instance
19's output build/e2s19-g/vir: ONLY the four files of the two removed cases missing, nothing differs; the
mutation R0 of instance 19 (the row exemption removed) again: the two remaining row cases fail (run it with
build/m4.5e2/il/c8/mut.py or by hand; restore; cmp). Snapshot refs/tmp/e2-il79 (a temporary index; never
re-point). The mutation table's row for R0 updated (two cases, not four).
Report 20 (build/m4.5e2/il-analyst-report-20.md): the outputs of each step; `git diff --stat refs/tmp/e2-il78
refs/tmp/e2-il79` (it must show selftest_cases43.inc only). No commit; no background job left.
