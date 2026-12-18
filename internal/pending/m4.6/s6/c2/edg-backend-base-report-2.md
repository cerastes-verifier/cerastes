# edg-backend-base report 2: the proofs of Commit 6 (step 3), against $S/c2 at ALL_DONE (12:19 NYC)

Outcome: **the C2 set is exactly as pre-registered; no STOP.** Beside it, the c2 outputs hold only three non-C2 entries (the Part P ports, class (a) below); the (b) moved tests regenerate byte-identical.
S=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s6. Base = frozen/base (cfe85aa1; the branch is now 0190b331, harness-only, so the base stays valid). All claims [R] from the commands named; files in /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s6/edg-backend-base (proof-*.txt, cmprej.py, step3.sh, new-programs.txt, moved/).

## 1. VIR self-test [R: diff -rq base/st c2/st, proof-st-diff.txt]
Base 4536 cases (1228 rejection cases, 0 problems); c2 4588 cases (1276 rejection cases, 0 problems, c2/st.log). 104 lines, **all** "Only in c2/st: ro_*" (.vpr and .vpr.map) = 52 cases = the 47 cases of
src/viper/selftest_cases69.inc + 5 generated "_vacuity" twins (ro_char_high, ro_lit_mix, ro_lit_mix2, ro_table, ro_zero_rest). No base case differs; no file only in the base. Matches.

## 2. Regeneration [R: scripts/vprdiff.py --strict-new base/vpr c2/vpr, proof-vprdiff.txt]
11848 entries, 11624 in both and **byte-identical** (Viper and map), 224 only in new, 0 only in base, 0 differing. The 224 entries = 115 programs (new-programs.txt):
- **C2, pre-registered: 218 entries.** 111 tests of tests/memory/**/const_array_* (tests/memory/const_array_*.c|cpp and tests/memory/negative/const_array_*_wrong|vacuity|... ones) and
  tests/memory/negative/lit_recursion_own_literal_keeps_alarm.c: **present** in c2/vpr, both modes (c++20 and c23; mtime Dec 17 23:34, i.e. a C2 test).
- **(a) not C2, 6 entries: tests/memory/verifast/{memcmp,memcpy,strlen}.c** (Part P's ports, both modes). Note: their files have mtime 11:57:48, **after** c2's regeneration (11:21-11:28, entries written 11:28:10), so c2/vpr holds an
  earlier draft's Viper for them; they are stale against the files now. I did not use them for anything.
- Not in c2/vpr at all (created 11:54 or later, after the regeneration): tests/memory/lit_offset_one_past.c, lit_reads_elem_{deref_offset,range,subscript,terminator}.c, lit_reads_star_param_pointer_local.c;
  negative/: forall_not_memcmp_like_caller_wrong, lit_offset_one_past_wrong, lit_owns_elem_literal, lit_owns_star_pointer_local, lit_reads_elem_{deref_offset_wrong,empty_past,past_extent,range_past,range_wrong,subscript_wrong,terminator_wrong},
  lit_reads_star_param_pointer_local_wrong, lit_reject_owns_star_literal_arg, memcmp_{ensures_not_one,equal_no_compare,invariant_no_result,vacuity}, memcpy1_body_wrong_value, memcpy_{body_wrong_value,ensures_no_forall,test_short_dest,test_vacuity,test_wrong_value},
  strlen_{bound_dropped,ensures_off_by_one,invariant_strict,main_no_terminator,main_vacuity,main_wrong_length}. **No run of base or c2 covers these**; they need a later regeneration (the full check's).
- **(b) the two moved tests** (tests/long/memory/negative/forall_not_memcmp_like_inverted.c, forall_not_or_chain_wrong.c; moved 11:58, after the regeneration): c2/vpr still has them at the old path, byte-identical to the base (so no "only in base" entry). I regenerated the new
  paths (regen_vpr.py --only, frozen/c2/cerastes, both modes, no Silicon; edg-backend-base/moved/): the **.vpr is byte-identical** to the base's old-path .vpr in all four (2 tests x 2 modes); the .vpr.map differs **only by the path** (identical after replacing tests/long/memory/negative/ by tests/memory/negative/).
  The two sources differ from cfe85aa1's only in the header (an added `// timeout: 900` line, the header comment's "Moved to tests/long/ ..." text, one blank line removed), so the code lines did not move.

## 3. Rejections [R: proof-rejections.txt; c2/rejections.out; diff of the two records, I did not re-run rejections.py]
c2's run: 4503 runs, 6637 lines, **0 MISMATCH** (base: 4425 runs, 6558 lines, 0). Record diff: removed lines only tests/memory/negative/array_reject_const_array.c (both modes, L10) and tests/memory/negative/global_array_reject_qualifiers.c c23 L11
(its L12 and L13 kept: not in the diff); 82 lines added = 44 tests x modes, **all tests/memory/negative/const_array_reject_*** (C2's new rejection pins; 44 untracked tests of that name exist). Nothing else. Matches.
The moved tests are not in either record (tests/long is not a rejection directory; they were not there before either).

## 4. Raw texts [R: cmprej.py, proof-rejtexts.txt; both worktree roots normalized to <ROOT>, the header line naming the binary dropped]
4425 base files, 4503 new, 4423 common. Only in base: array_reject_const_array.c x2 modes. Only in new: 80 files, all const_array_reject_*. By (file,line,tag): the single difference is global_array_reject_qualifiers.c [c23] L11 gone.
Text-only: array_rows_reject_const, reject_struct_static_const_local, static_local_const (both modes each, 6 files) = exactly the allowed list apart from global_array_reject_qualifiers (above). **Zero other differences** (the vlibc-path files show no difference once both roots are normalized: the first
comparison, with only the base-wt root normalized, showed 11 spurious ones because both trees resolve vlibc through the $W symlink).

## Not run / caveats
- rejections.py --base was not re-run (c2's record was diffed against the base's; same information, no verifier run). - The (a)/(b) classification of non-C2 tests rests on mtimes against c2/regen.start (11:21:10) and c2's file times.
- base-wt still exists (include/ path compiled into the frozen binaries); remove with `git -C $W worktree remove --force /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s6/base-wt` when the orchestrator says. No process of mine is running.
