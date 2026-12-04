# il-analyst report 20 (M4.5e2 session 3): two self-test cases removed

Snapshot refs/tmp/e2-il79 = 559bd69b7610c14c113845e81ae8a4759cc3727d (made with `scripts/box_lane.sh snap e2-il79 HEAD -- src/vir src/viper`; e2-il78 was not touched). Nothing committed, no ref re-pointed.

`git diff --stat refs/tmp/e2-il78 refs/tmp/e2-il79`:
 src/viper/selftest_cases43.inc | 11 -----------
 1 file changed, 11 deletions(-)
(selftest.cpp needed no change: the two cases were registered by lc() in selftest_cases43.inc only.)

Steps (all local):
1. Removed `e2c4b_unnamed_row_invariant_ok` and `e2c4b_unnamed_row_invariant_wrong_fail`. `e2c4b_unnamed_row_check_ok` / `_check_wrong_fail` stay (grep: lines 6336 and 6342). The `mu_row` lambda keeps its `in_invariant == true` branch, now never called (dead code in the self-test; I left it, as the briefing said to remove the cases only).
2. Format: pinned clang-format 23.1.3 `--style=file:src/.clang-format --dry-run` over selftest_cases43.inc: no output (clean).
3. Build: `flock build/m4.5e2/build.lock cmake --build build/cmake --target cerastes-vir-selftest -j 8` (target only). build/cerastes was NOT relinked (mtime stays 2026-12-04 07:07:13). During the mutation step libcerastes_vir.a was relinked twice from the mutated and then the restored vir.cpp; build/cerastes was not rebuilt either time.
4. Self-test, locked run (`flock build/m4.5e2/local-run.lock build/cerastes-vir-selftest build/e2s20-a/vir`, uptime load 7.1 at start): "4079 lowering cases written to build/e2s20-a/vir, 726 rejection cases checked, 0 problems" (build/e2s20-a.log). Counts as expected.
5. Condition (d), against the local baseline /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local/build/e2s3-base/vir: 0 differ, 0 only in the baseline (682 only in the new output: the session's new cases).
   Against build/e2s19-g/vir (instance 19's output): exactly four files, all "Only in build/e2s19-g/vir": e2c4b_unnamed_row_invariant_ok.vpr(.map), e2c4b_unnamed_row_invariant_wrong_fail.vpr(.map). Nothing differs.
6. Mutation R0 (S1-R0, `matrix_row_decay` in src/vir/vir.cpp: `... row_base(a->a).kind != RowBase::Kind::None && false;`), applied with a one-off python edit to the file (the old text had changed layout: the runner c8/mut.py's needle no longer matches; a first attempt asserted and changed nothing), built with the self-test target alone, run locked: rc 1, "2 problems": FAIL (lowering) e2c4b_unnamed_row_check_ok and e2c4b_unnamed_row_check_wrong_fail ("check_program rejected the program: the application of 'mu' passes a pointer at an offset ..."); build/e2s20-r0.log. Restored from build/e2s20-vir.cpp.orig: `cmp src/vir/vir.cpp build/m4.5e2/il/c8/final/vir.cpp` identical; target rebuilt; self-test again 4079/726/0 and `diff -rq build/e2s20-a/vir build/e2s20-a2/vir` empty.
7. build/m4.5e2/il/c3-mutations.md row S1-R0 updated (two cases, not four, with this run's log).
8. Final cmp of the worktree against e2-il79: check.cpp, lower.cpp, vir.cpp, vir.h, selftest.cpp, selftest_cases43.inc all identical (so src/vir equals e2-il78's too, which the snapshot diff shows).

Was build/cerastes relinked: no. Its sources (src/vir, src/backend) are unchanged and so is the binary.
Lint gap for S9 (as the briefing says): the lint's application-guard rule refuses a quantified callee applied in a loop invariant over a local array; the form is older than Part C. Not tested here.
State file updated (Instance 20 FINAL). No background job left. Next free ref name e2-il80.
