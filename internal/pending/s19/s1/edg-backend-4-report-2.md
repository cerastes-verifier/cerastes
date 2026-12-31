edg-backend-4, S19 session 1: point 2, the whole-tree proof of a2 (the second and last), and the final lint. S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1. I changed nothing in src/, tests/ or scripts/. No counsel call.

**The proof stands and the lint has no finding. No unexplained difference.**

proof.sh a2 S/a2-wt a2 8: st, regen, rejtexts, rejections all rc=0, ALL (S/a2/steps.txt). Comparisons: bash S/eb4/compare.sh, results in S/eb4/cmp.

Differences from a1 (normalizing only the checkout path)
- Regeneration with maps: 39,786 files in both; 32 differ: exactly the 16 .vpr of S/c5-changed.txt and their 16 maps (the eight heldgroup_{alias,pred}_reads* programs, C23 and C++20). Nothing only in one tree.
- Self-test: 16 files differ (8 .vpr + 8 maps: s16c_alias_if, _keep, _vacuity; s16c_pred_after_holder, _keep; s16c_t_do_once, _return_in_loop, _return_then_call) and 9 cases are new (lend_held_cap_param{,_kept}, lend_held_result_guarded{,_used}, lend_no_cap_const_array{,_kept}, lend_no_cap_literal{,_kept}, lend_no_cap_result_kept). This is question 2234's repair.

Against the base
- unname.py on the regeneration: 19,893 programs: identical 15,106, restored byte for byte 4,787, failed 0; none only in one tree.
- Counts by item (c4-classify.py): item 1: 4,075; 2: 354; 3: 1,497; 4: 48; 5: 98; unexplained 0. On a1 item 3 was 1,513: the 16 files of c5-changed.txt lose their cap (they still differ by item 1), and no file gains one.
- Self-test files: 6,216 in both: identical 5,237, restored 979, failed 0; only new 23, only base 0.
- Self-test: 6,239 cases, 2,012 rejections, 0 problems.
- Refusals (cmprefusals.py base a2): 7,516 against 7,516 runs, record changed 0 (rejections.txt byte-identical, 11,141 lines), raw texts differ 0; mismatches with the headers 0.
- between.py on a2/vpr and a2/st: 26,132 files, 19,632 names, 0 problems.

Final lint (S/eb4/lint.sh, log S/eb4/lint.log, exit file S/eb4/lint.exit)
- lint_viper.py -j 6 over S/a2/vpr (19,893) and S/eb4/st (6,239; byte-identical to the proof's S/a2/st): exit 1, 584 s, "1 problems in 26132 files", and that one line is: "S/eb4/st: .vpr files but no MANIFEST: they cannot be tied to the current run". 0 findings.
- lint_viper.py sha 7c45ecebcbd98c729e83a5a5a4ef29ee644706a10682911eab53ca2b512d582e before and after, equal to S/lint-final.sha.

Not covered by this proof
- The 31 untracked tests of Part A are not in a2-wt; point 3 of report 1 covers them (a1 = a2 = c5).
