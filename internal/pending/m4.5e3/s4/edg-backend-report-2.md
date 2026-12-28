# edg-backend report 2 (M4.5e3 session 4)
1. F3 (in Commit 5) and F2's encoder (S/f2-wt, in m1) written. f3's V-0, my run: Viper and maps 18,856 base, 0 differ, 28 new; self-test 11,938, 0 differ, 72 new; rejections compared by you (2 differ: F-2's file, both modes).
2. F2 TEXTS DONE after m1 (S/f2-wt/src/backend/encode.cpp: the member refusal split by reason); builds; X's rejected tests of quantifiers, globals and members keep their tag@line (S/edg-backend/rejchk.py; its other differences are its own: EDG tag names, verify-options).
3. W: check.sh floors 6005 / 1929 (Commit 6: 6048 / 1946); internal/encoding.md: `p->m` of a whole global array is refused. S/edg-backend/encoding-f2.patch: `git apply --check` passes on W.
4. Trial merges of m1: main 9a8af61c23 clean; m5b-keep-written dbd0516db0 clean; s15-part-p 16955b6216 conflicts in internal/notes/m8.md, scripts/test_lint_viper.py, src/viper/selftest.cpp, all at append points.
5. Folded `gs.t.a`: the byte offset is the sum of the members' offsets (20), so record 0082's "offset 0, ending at the whole array" is built as that sum plus a path of field entries equal to the written chain.
6. Baseline: stlint rc 0; the corpus lint and base/rejections.txt stopped on your word (not run). s3's kept directories: not removed (owner's script).
7. Left running: only S/tools/watchdog.sh (pid 3872733, 14 h). No counsel call. I am past 350k tokens: handing back.
